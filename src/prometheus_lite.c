#define _POSIX_C_SOURCE 199309L
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#include "prometheus_lite.h"
#include "io.h"

uint8_t general_purpose[4];  // A, B, C, D
uint8_t instruction, operand_1, operand_2;
unsigned _BitInt(12) stack_pointer = 0xBFF;
unsigned _BitInt(12) program_counter;
bool zero_flag;
static uint8_t gpio_latch;
static uint8_t gpio_dir;

uint8_t memory[3072];

_BitInt(3) state = 0;

void execute(void) {
    unsigned _BitInt(12) address = ((operand_1 & 0x0F) << 8) | operand_2;
    const unsigned dst = operand_1 & 3;
    const unsigned src = operand_2 & 3;
    unsigned pair;

	// TECHNICALLY it's not accurate to do EVERYTHING in execute, but it's alright, it shouldn't introduce like a major incosistency
	// Since we're gonna use the states we need to use 
    switch (instruction) {
        // Register manipulation
        case MOVI:  general_purpose[dst] = operand_2; break;
        case MOVR:  general_purpose[dst] = general_purpose[src]; break;
        case MOVA:  general_purpose[0] = memory[address]; break;
        case MOVB:  general_purpose[1] = memory[address]; break;
        case MOVC:  general_purpose[2] = memory[address]; break;
        case MOVD:  general_purpose[3] = memory[address]; break;
        case MOVFA: memory[address] = general_purpose[0]; break;
        case MOVFB: memory[address] = general_purpose[1]; break;
        case MOVFC: memory[address] = general_purpose[2]; break;
        case MOVFD: memory[address] = general_purpose[3]; break;

        case MOVP:
            pair = operand_2 != 0 ? 2 : 0;
            address = ((general_purpose[pair] & 0x0F) << 8)
                    | general_purpose[pair + 1];
            general_purpose[dst] = memory[address];
            break;

        case MOVFP:
            pair = operand_1 != 0 ? 2 : 0;
            address = ((general_purpose[pair] & 0x0F) << 8)
                    | general_purpose[pair + 1];
            memory[address] = general_purpose[src];
            break;

        // Math
        case ADD:  zero_flag = (general_purpose[dst] += general_purpose[src]) == 0; break;
        case SUB:  zero_flag = (general_purpose[dst] -= general_purpose[src]) == 0; break;
        case CMP:  zero_flag = general_purpose[dst] == general_purpose[src]; break;
        case ADDI: zero_flag = (general_purpose[dst] += operand_2) == 0; break;
        case SUBI: zero_flag = (general_purpose[dst] -= operand_2) == 0; break;
        case MUL:  zero_flag = (general_purpose[dst] *= general_purpose[src]) == 0; break;

        // Bitwise
        case AND: zero_flag = (general_purpose[dst] &= general_purpose[src]) == 0; break;
        case OR:  zero_flag = (general_purpose[dst] |= general_purpose[src]) == 0; break;
        case XOR: zero_flag = (general_purpose[dst] ^= general_purpose[src]) == 0; break;
        case NOT: zero_flag = (general_purpose[dst] ^= 0xFF) == 0; break;
        case SHL: zero_flag = (general_purpose[dst] <<= 1) == 0; break;
        case SHR: zero_flag = (general_purpose[dst] >>= 1) == 0; break;

		// Branching
		case JMP: program_counter = address; return;
		case JZ:  if (zero_flag)  { program_counter = address; return; } break;
		case JNZ: if (!zero_flag) { program_counter = address; return; } break;

		case JMPP:
		case JZP:
		case JNZP:
			if (instruction == JMPP ||
				(instruction == JZP  && zero_flag) ||
				(instruction == JNZP && !zero_flag)) {
				pair = operand_1 == 0 ? 0 : 2;
				program_counter = ((general_purpose[pair] & 0x0F) << 8)
								| general_purpose[pair + 1];
				return;
			}
		break;

		// Stack
		case PUSH:
			if (stack_pointer != 0x000) {
				memory[stack_pointer] = general_purpose[dst];
				stack_pointer--;
			}
			state = MEMORY;
			break;

		case POP:
			if (stack_pointer != 0xBFF) {
				stack_pointer++;
				general_purpose[dst] = memory[stack_pointer];
			}
			state = MEMORY;
			break;

        // entire i/o map :sob:
		case IN: {
			uint8_t port = operand_2;
			unsigned pin = port & 7;
			uint8_t value = 0;

			if (port == 0x00 || port == 0x01) {
				for (unsigned i = 0; i < 8; ++i)
					value |= (port == 0x00 ? input[i] : output[i]) << i;
			} else if (port == 0x02 || (port >= 0x32 && port <= 0x37)) {
				uint8_t gpio = gpio_latch & gpio_dir;
				for (unsigned i = 2; i < 8; ++i)
					if (!(gpio_dir & (1u << i)))
						gpio |= bidirectional[i] << i;
				value = port == 0x02 ? gpio : (gpio >> pin) & 1u;
			} else if (port == 0x03) {
				value = gpio_dir;
			} else if (port >= 0x10 && port <= 0x17) {
				value = input[pin];
			} else if (port >= 0x20 && port <= 0x27) {
				value = output[pin];
			}

			general_purpose[dst] = value;
			break;
		}

		case OUT: {
			uint8_t port = operand_2;
			uint8_t value = general_purpose[dst];
			unsigned pin = port & 7;

			if (port == 0x01) {
				for (unsigned i = 0; i < 8; ++i)
					output[i] = (value >> i) & 1u;
			} else if (port == 0x02) {
				gpio_latch = value & 0xFC;
			} else if (port == 0x03) {
				gpio_dir = value & 0xFC;
			} else if (port >= 0x20 && port <= 0x27) {
				output[pin] = value & 1u;
			} else if (port >= 0x32 && port <= 0x37) {
				gpio_latch = (gpio_latch & ~(1u << pin)) | ((value & 1u) << pin);
			}
			break;
		}

        // Misc.
        case NOP:   break;
        case HLT:  state = HALT; break;

        default:    break;
    }
    if (state == EXECUTE)
        state = REGISTER_WRITEBACK;
}

void handle_states(void) {
	switch (state) {
		case FETCH:
			state = DECODE;
			break;
		case DECODE:
			state = EXECUTE;
			break;
		case EXECUTE:
			state = MEMORY;
			execute();
			break;
		case MEMORY:
			state = REGISTER_WRITEBACK;
			break;
		case REGISTER_WRITEBACK:
			state = FETCH;
			break;
		case HALT:
			state = HALT;
			break;
	}
}

int main(void) {
    while (true) {
		handle_states();
		nanosleep(&(struct timespec){ .tv_sec = 0, .tv_nsec = 66 }, NULL);
	}
}

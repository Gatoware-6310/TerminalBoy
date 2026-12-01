#include <stdio.h>
#include <stdint.h>

#include "prometheus_lite.h"

typedef struct registers {
	uint8_t general_purpose[4]; // a, b, c, d
	uint8_t instruction, operand_1, operand_2;
	unsigned _BitInt(12) stack_pointer, program_counter; 
} Registers;

uint8_t memory[3072] = {0};

void execute(Registers *regs) {
	unsigned _BitInt(12) address = ((regs->operand_1 & 0x0F) << 8) | regs->operand_2; // we can use this where relevant, wasting a few cycles calculating this EVERY time but it doesn't really matter
	
	switch (regs->instruction) {
		// Data movement
		case MOVI:  regs->general_purpose[regs->operand_1] = regs->operand_2; break;
		case MOVR:  regs->general_purpose[regs->operand_1] = regs->general_purpose[regs->operand_2]; break;
		case MOVA:  regs->general_purpose[0] = memory[address]; break;
		case MOVB:  break;
		case MOVC:  break;
		case MOVD:  break;
		case MOVFA: break;
		case MOVFB: break;
		case MOVFC: break;
		case MOVFD: break;
		case MOVP:  break;
		case MOVFP: break;

		// Math
		case ADD:   break;
		case SUB:   break;
		case CMP:   break;
		case ADDI:  break;
		case SUBI:  break;
		case MUL:   break;

		// Bitwise
		case AND:   break;
		case OR:    break;
		case XOR:   break;
		case NOT:   break;
		case SHL:   break;
		case SHR:   break;

		// Branching
		case JMP:   break;
		case JZ:    break;
		case JNZ:   break;
		case JMPP:  break;
		case JZP:   break;
		case JNZP:  break;

		// Stack
		case PUSH:  break;
		case POP:   break;

		// IO
		case IN:    break;
		case OUT:   break;

		// Misc.
		case NOP:   break;
		case HLT:   break;

		default:    break;
	}
}

int main(void) {
	Registers regs = {0};
	return 0;
}

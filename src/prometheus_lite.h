#pragma once

extern uint8_t memory[3072];

enum States {
    FETCH = 0x00,
    DECONDE = 0X01,
    EXECUTE = 0X02,
    MEMORY = 0X03,
    REGISTER_WRITEBACK = 0X04,
    HALT = 0X05
};

enum Instructions {
    // Data movement
    MOVI  = 0x00,
    MOVR  = 0x01,
    MOVA  = 0x02,
    MOVB  = 0x03,
    MOVC  = 0x04,
    MOVD  = 0x05,
    MOVFA = 0x06,
    MOVFB = 0x07,
    MOVFC = 0x08,
    MOVFD = 0x09,
    MOVP  = 0x0A,
    MOVFP = 0x0B,

    // Math
    ADD   = 0x10,
    SUB   = 0x12,
    CMP   = 0x16,
    ADDI  = 0x17,
    SUBI  = 0x18,
    MUL   = 0x19,

    // Bitwise
    AND   = 0x20,
    OR    = 0x21,
    XOR   = 0x22,
    NOT   = 0x23,
    SHL   = 0x24,
    SHR   = 0x25,

    // Branching
    JMP   = 0x30,
    JZ    = 0x31,
    JNZ   = 0x32,
    JMPP  = 0x35,
    JZP   = 0x36,
    JNZP  = 0x37,

    // Stack
    PUSH  = 0x40,
    POP   = 0x41,

    // IO
    IN    = 0x50,
    OUT   = 0x51,

    // Misc.
    NOP   = 0x52,
    HLT   = 0x53
};
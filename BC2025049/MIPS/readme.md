Authors:
    Rushil Parikh - IC2025025
    Kshitij Pachpande - BC2025049
    Lakshya Raval - BC2025054

MIPS Simulator:
A basic single-cycle MIPS simulator written in Python.
It reads 32-bit binary instructions from a file and executes them.

Supported Instructions
R-type: add, addu, slt
I-type: addi, lw, sw, beq, bne, ori, lui
J-type: j

Memory Layout
Text Start: 0x00400000
Data Start: 0x10010000
Final result is stored at: 0x10010004

Project Structure:
    assembly.asm
    binary.txt
    processor.py
    readme.md
    sample_report_mips

How It Works
Loads binary instructions from binary.txt

Starts execution from TEXT_START

Decodes instruction fields:
    opcode
    rs, rt, rd
    immediate
    function code

Executes:
    ALU operations
    Memory read/write
    Branch / jump

Updates Program Counter
Stops when PC exits instruction range

How to run:
Make sure the binary.txt contains instructions in binary form with 32 bits on one line.

run: python3 processor.py


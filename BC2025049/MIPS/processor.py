MEM_START = 0x10010000
regs = [0] * 32
mem = [0] * 1024
pc = 0
def control_unit(opcode):
    signals = {
        "RegDst": 0, "ALUSrc": 0, "MemtoReg": 0, "RegWrite": 0,
        "MemRead": 0, "MemWrite": 0, "Branch": 0, "Jump": 0, "ALUOp": 0
    }
    if opcode == 0:
        signals.update({"RegDst": 1, "RegWrite": 1, "ALUOp": 2})
    elif opcode == 0x02:
        signals.update({"Jump": 1})
    elif opcode == 0x23:
        signals.update({"ALUSrc": 1, "MemtoReg": 1, "RegWrite": 1, "MemRead": 1})
    elif opcode == 0x2B:
        signals.update({"ALUSrc": 1, "MemWrite": 1})
    elif opcode in (0x04, 0x05):
        signals.update({"Branch": 1, "ALUOp": 1})
    elif opcode in (0x08, 0x09, 0x0D, 0x0F):
        signals.update({"ALUSrc": 1, "RegWrite": 1, "ALUOp": 0})
    return signals

def register_file(rs, rt, rd, write_data, reg_write, reg_dst):
    read_data1 = regs[rs]
    read_data2 = regs[rt]
    if reg_write:
        dest = rd if reg_dst else rt
        if dest != 0:
            regs[dest] = write_data & 0xFFFFFFFF
            print(f"[RegFile] Writing {hex(write_data & 0xFFFFFFFF)} to R{dest}")
    return read_data1, read_data2

def alu(data1, data2, alu_op, fn, opcode):
    res = 0
    if alu_op == 0:
        if opcode == 0x0D: res = data1 | data2
        elif opcode == 0x0F: res = data2 
        else: res = data1 + data2
    elif alu_op == 1:
        res = data1 - data2
    elif alu_op == 2: #
        if fn in (0x20, 0x21): res = data1 + data2
        elif fn == 0x2A: res = 1 if data1 < data2 else 0
    print(f"[ALU] Inputs:{hex(data1)},{hex(data2)} -> Result:{hex(res & 0xFFFFFFFF)}")
    return res

def data_memory(address, write_data, mem_read, mem_write):
    index = address - MEM_START
    if mem_write:
        for i in range(4):
            mem[index + i] = (write_data >> (24 - 8*i)) & 0xFF
        print(f"[Memory] Stored {hex(write_data)} at {hex(address)}")
    val = 0
    if mem_read:
        for i in range(4):
            val = (val << 8) | mem[index + i]
        print(f"[Memory] Loaded {hex(val)} from {hex(address)}")
    return val

def execute(instr):
    global pc
    print(f"\nPC: {hex(pc)} | Instruction:{format(instr, '032b')}")
    op, rs, rt, rd, imm, fn = (instr >> 26) & 0x3F, (instr >> 21) & 0x1F, (instr >> 16) & 0x1F, (instr >> 11) & 0x1F, instr & 0xFFFF, instr & 0x3F
    ctrl = control_unit(op)
    print(f"[Control] Signals: {ctrl}")
    r_data1, r_data2 = register_file(rs, rt, rd, 0, 0, 0)
    imm_val = (imm << 16) if op == 0x0F else (zero_ext(imm) if op == 0x0D else sign_ext(imm))
    alu_in2 = imm_val if ctrl["ALUSrc"] else r_data2
    alu_res = alu(r_data1, alu_in2, ctrl["ALUOp"], fn, op)
    mem_res = data_memory(alu_res, r_data2, ctrl["MemRead"], ctrl["MemWrite"])
    wb_data = mem_res if ctrl["MemtoReg"] else alu_res
    if ctrl["RegWrite"]:
        register_file(rs, rt, rd, wb_data, 1, ctrl["RegDst"])
    old_pc = pc
    if ctrl["Jump"]:
        pc = ((instr & 0x03FFFFFF) << 2) - 0x00400000
    elif ctrl["Branch"] and ((op == 0x04 and r_data1 == r_data2) or (op == 0x05 and r_data1 != r_data2)):
        pc = pc + 4 + (sign_ext(imm) << 2)
    else:
        pc += 4
    print(f"[Next PC] {hex(old_pc)} -> {hex(pc)}")
def sign_ext(x): return x | 0xFFFF0000 if x & 0x8000 else x
def zero_ext(x): return x & 0xFFFF
instructions = []
with open("binary.txt") as f:
    instructions = [int(line.strip(), 2) for line in f if line.strip()]
addr = 0x10010000 - MEM_START
mem[addr+0] = 0
mem[addr+1] = 0
mem[addr+2] = 0
mem[addr+3] = 7

addr = 0x10010004 - MEM_START
mem[addr+0] = 0
mem[addr+1] = 0
mem[addr+2] = 0
mem[addr+3] = 0

while pc // 4 < len(instructions):
    execute(instructions[pc // 4])

addr = 0x10010004 - MEM_START
result = 0
for i in range(4):
    result = (result << 8) | mem[addr+i]

print(f"\nFinal Result (ans) = {result}")
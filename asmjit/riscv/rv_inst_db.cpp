// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#include <asmjit/core/api_build_p.h>
#if !defined(ASMJIT_NO_RISCV)

#include <asmjit/riscv/rv_inst_db.h>
#include <asmjit/riscv/rv_inst_db_p.h>
#include <asmjit/riscv/rv_operand.h>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

namespace InstDB {

// rv::InstDB - InstInfoTable
// ===========================

// Defines an RISC-V instruction.
#define INST(id, encoding, opcode, funct3, funct7, flags) \
  {uint32_t((opcode) | ((funct3) << 12) | ((funct7) << 25)), uint8_t(kEncoding##encoding), uint8_t(flags)}

#define F(flag) kInstFlag##flag

// clang-format off
const InstInfo _inst_info_table[] = {

  // +------------------+---------------------+--------------+---------------+--------------+--------------------+
  // | Instruction Id   | Encoding            | Opcode       | Funct3        | Funct7       | Instruction Flags  |
  // +------------------+---------------------+--------------+---------------+--------------+--------------------+
  // ${InstInfo:Begin}

  INST(None             , None               , 0             , 0             , 0            , 0                 ), // #0
  INST(Addi             , I                  , 0x13          , 0x0           , 0x00         , 0                 ), // #1
  INST(Slti             , I                  , 0x13          , 0x2           , 0x00         , 0                 ), // #2
  INST(Sltiu            , I                  , 0x13          , 0x3           , 0x00         , 0                 ), // #3
  INST(Xori             , I                  , 0x13          , 0x4           , 0x00         , 0                 ), // #4
  INST(Ori              , I                  , 0x13          , 0x6           , 0x00         , 0                 ), // #5
  INST(Andi             , I                  , 0x13          , 0x7           , 0x00         , 0                 ), // #6
  INST(Slli             , ShiftImm           , 0x13          , 0x1           , 0x00         , 0                 ), // #7
  INST(Srli             , ShiftImm           , 0x13          , 0x5           , 0x00         , 0                 ), // #8
  INST(Srai             , ShiftImm           , 0x13          , 0x5           , 0x20         , 0                 ), // #9
  INST(Add              , R                  , 0x33          , 0x0           , 0x00         , 0                 ), // #10
  INST(Sub              , R                  , 0x33          , 0x0           , 0x20         , 0                 ), // #11
  INST(Sll              , R                  , 0x33          , 0x1           , 0x00         , 0                 ), // #12
  INST(Slt              , R                  , 0x33          , 0x2           , 0x00         , 0                 ), // #13
  INST(Sltu             , R                  , 0x33          , 0x3           , 0x00         , 0                 ), // #14
  INST(Xor              , R                  , 0x33          , 0x4           , 0x00         , 0                 ), // #15
  INST(Srl              , R                  , 0x33          , 0x5           , 0x00         , 0                 ), // #16
  INST(Sra              , R                  , 0x33          , 0x5           , 0x20         , 0                 ), // #17
  INST(Or               , R                  , 0x33          , 0x6           , 0x00         , 0                 ), // #18
  INST(And              , R                  , 0x33          , 0x7           , 0x00         , 0                 ), // #19
  INST(Lui              , U                  , 0x37          , 0x0           , 0x00         , 0                 ), // #20
  INST(Auipc            , U                  , 0x17          , 0x0           , 0x00         , 0                 ), // #21
  INST(Jal              , J                  , 0x6F          , 0x0           , 0x00         , 0                 ), // #22
  INST(Jalr             , I                  , 0x67          , 0x0           , 0x00         , 0                 ), // #23
  INST(Beq              , B                  , 0x63          , 0x0           , 0x00         , 0                 ), // #24
  INST(Bne              , B                  , 0x63          , 0x1           , 0x00         , 0                 ), // #25
  INST(Blt              , B                  , 0x63          , 0x4           , 0x00         , 0                 ), // #26
  INST(Bge              , B                  , 0x63          , 0x5           , 0x00         , 0                 ), // #27
  INST(Bltu             , B                  , 0x63          , 0x6           , 0x00         , 0                 ), // #28
  INST(Bgeu             , B                  , 0x63          , 0x7           , 0x00         , 0                 ), // #29
  INST(Lb               , I                  , 0x03          , 0x0           , 0x00         , 0                 ), // #30
  INST(Lh               , I                  , 0x03          , 0x1           , 0x00         , 0                 ), // #31
  INST(Lw               , I                  , 0x03          , 0x2           , 0x00         , 0                 ), // #32
  INST(Lbu              , I                  , 0x03          , 0x4           , 0x00         , 0                 ), // #33
  INST(Lhu              , I                  , 0x03          , 0x5           , 0x00         , 0                 ), // #34
  INST(Sb               , S                  , 0x23          , 0x0           , 0x00         , 0                 ), // #35
  INST(Sh               , S                  , 0x23          , 0x1           , 0x00         , 0                 ), // #36
  INST(Sw               , S                  , 0x23          , 0x2           , 0x00         , 0                 ), // #37
  INST(Fence            , Fence              , 0x0F          , 0x0           , 0x00         , 0                 ), // #38
  INST(Ecall            , System             , 0x73          , 0x0           , 0x00         , 0                 ), // #39
  INST(Ebreak           , System             , 0x73          , 0x0           , 0x00         , 0                 ), // #40
  INST(Lwu              , I                  , 0x03          , 0x6           , 0x00         , F(RV64)           ), // #41
  INST(Ld               , I                  , 0x03          , 0x3           , 0x00         , F(RV64)           ), // #42
  INST(Sd               , S                  , 0x23          , 0x3           , 0x00         , F(RV64)           ), // #43
  INST(Addiw            , I                  , 0x1B          , 0x0           , 0x00         , F(RV64)           ), // #44
  INST(Slliw            , ShiftImm           , 0x1B          , 0x1           , 0x00         , F(RV64)           ), // #45
  INST(Srliw            , ShiftImm           , 0x1B          , 0x5           , 0x00         , F(RV64)           ), // #46
  INST(Sraiw            , ShiftImm           , 0x1B          , 0x5           , 0x20         , F(RV64)           ), // #47
  INST(Addw             , R                  , 0x3B          , 0x0           , 0x00         , F(RV64)           ), // #48
  INST(Subw             , R                  , 0x3B          , 0x0           , 0x20         , F(RV64)           ), // #49
  INST(Sllw             , R                  , 0x3B          , 0x1           , 0x00         , F(RV64)           ), // #50
  INST(Srlw             , R                  , 0x3B          , 0x5           , 0x00         , F(RV64)           ), // #51
  INST(Sraw             , R                  , 0x3B          , 0x5           , 0x20         , F(RV64)           )  // #52

  // ${InstInfo:End}
};
// clang-format on

#undef F
#undef INST

} // {InstDB}

ASMJIT_END_SUB_NAMESPACE

#endif  // !ASMJIT_NO_RISCV

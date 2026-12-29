// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#ifndef ASMJIT_RV_GLOBALS_H_INCLUDED
#define ASMJIT_RV_GLOBALS_H_INCLUDED

#include <asmjit/core/arch_commons.h>
#include <asmjit/core/inst.h>

#include <cstdint>

//! \namespace asmjit::rv
//! \ingroup asmjit_rv
//!
//! RISC-V backend.

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

//! \addtogroup asmjit_rv
//! \{

//! RISC-V instruction.
//!
//! \note Only used to hold RV-specific enumerations and static functions.
namespace Inst {

//! Instruction id.
enum Id : uint32_t {

  // ${InstId:Begin}

  kIdNone = 0,  //!< Instruction ''.
  kIdAddi,      //!< Instruction 'addi' {RV32I}.
  kIdSlti,      //!< Instruction 'slti' {RV32I}.
  kIdSltiu,     //!< Instruction 'sltiu' {RV32I}.
  kIdXori,      //!< Instruction 'xori' {RV32I}.
  kIdOri,       //!< Instruction 'ori' {RV32I}.
  kIdAndi,      //!< Instruction 'andi' {RV32I}.
  kIdSlli,      //!< Instruction 'slli' {RV32I}.
  kIdSrli,      //!< Instruction 'srli' {RV32I}.
  kIdSrai,      //!< Instruction 'srai' {RV32I}.
  kIdAdd,       //!< Instruction 'add' {RV32I}.
  kIdSub,       //!< Instruction 'sub' {RV32I}.
  kIdSll,       //!< Instruction 'sll' {RV32I}.
  kIdSlt,       //!< Instruction 'slt' {RV32I}.
  kIdSltu,      //!< Instruction 'sltu' {RV32I}.
  kIdXor,       //!< Instruction 'xor' {RV32I}.
  kIdSrl,       //!< Instruction 'srl' {RV32I}.
  kIdSra,       //!< Instruction 'sra' {RV32I}.
  kIdOr,        //!< Instruction 'or' {RV32I}.
  kIdAnd,       //!< Instruction 'and' {RV32I}.
  kIdLui,       //!< Instruction 'lui' {RV32I}.
  kIdAuipc,     //!< Instruction 'auipc' {RV32I}.
  kIdJal,       //!< Instruction 'jal' {RV32I}.
  kIdJalr,      //!< Instruction 'jalr' {RV32I}.
  kIdBeq,       //!< Instruction 'beq' {RV32I}.
  kIdBne,       //!< Instruction 'bne' {RV32I}.
  kIdBlt,       //!< Instruction 'blt' {RV32I}.
  kIdBge,       //!< Instruction 'bge' {RV32I}.
  kIdBltu,      //!< Instruction 'bltu' {RV32I}.
  kIdBgeu,      //!< Instruction 'bgeu' {RV32I}.
  kIdLb,        //!< Instruction 'lb' {RV32I}.
  kIdLh,        //!< Instruction 'lh' {RV32I}.
  kIdLw,        //!< Instruction 'lw' {RV32I}.
  kIdLbu,       //!< Instruction 'lbu' {RV32I}.
  kIdLhu,       //!< Instruction 'lhu' {RV32I}.
  kIdSb,        //!< Instruction 'sb' {RV32I}.
  kIdSh,        //!< Instruction 'sh' {RV32I}.
  kIdSw,        //!< Instruction 'sw' {RV32I}.
  kIdFence,     //!< Instruction 'fence' {RV32I}.
  kIdEcall,     //!< Instruction 'ecall' {RV32I}.
  kIdEbreak,    //!< Instruction 'ebreak' {RV32I}.
  kIdLwu,       //!< Instruction 'lwu' {RV64I}.
  kIdLd,        //!< Instruction 'ld' {RV64I}.
  kIdSd,        //!< Instruction 'sd' {RV64I}.
  kIdAddiw,     //!< Instruction 'addiw' {RV64I}.
  kIdSlliw,     //!< Instruction 'slliw' {RV64I}.
  kIdSrliw,     //!< Instruction 'srliw' {RV64I}.
  kIdSraiw,     //!< Instruction 'sraiw' {RV64I}.
  kIdAddw,      //!< Instruction 'addw' {RV64I}.
  kIdSubw,      //!< Instruction 'subw' {RV64I}.
  kIdSllw,      //!< Instruction 'sllw' {RV64I}.
  kIdSrlw,      //!< Instruction 'srlw' {RV64I}.
  kIdSraw,      //!< Instruction 'sraw' {RV64I}.

  _kIdCount
  // ${InstId:End}
};

//! Tests whether the `inst_id` is defined (counts also Inst::kIdNone, which must be zero).
static ASMJIT_INLINE_NODEBUG bool is_defined_id(InstId inst_id) noexcept {
  return (inst_id & uint32_t(InstIdParts::kRealId)) < _kIdCount;
}

}  // {Inst}

namespace Predicate {

namespace FENCE {

//! Access types
enum Value : uint32_t {
  kW = 1u << 0,  //!< Memory writes (store).
  kR = 1u << 1,  //!< Memory reads (load).
  kO = 1u << 2,  //!< Device output (MMIO write).
  kI = 1u << 3,  //!< Device input (MMIO read).

  // Common combinations
  kRW = kW | kR,  //!< Memory reads & writes.
  kIO = kI | kO,  //!< Device input & output.
  kIORW = kW | kR | kO | kI
};
}  // {FENCE}

}  // {Predicate}

//! \}

ASMJIT_END_SUB_NAMESPACE

#endif

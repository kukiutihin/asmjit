// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#ifndef ASMJIT_RV_INST_DB_H_INCLUDED
#define ASMJIT_RV_INST_DB_H_INCLUDED

#include <asmjit/riscv/rv_globals.h>

#include <cstdint>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

//! \addtogroup asmjit_rv
//! \{

//! Instruction database (RISC-V).
namespace InstDB {

//! Instruction flags.
enum InstFlags : uint8_t {
  //! The instruction is only valid on RV64
  kInstFlagRV64 = 1u,
};

//! Instruction information (RISC-V).
struct InstInfo {
  uint32_t _opcode;
  uint8_t _encoding;
  uint8_t _flags;

  //! \name Accessors
  //! \{

  [[nodiscard]]
  ASMJIT_INLINE_NODEBUG uint8_t flags() const noexcept {
    return _flags;
  }

  [[nodiscard]]
  ASMJIT_INLINE_NODEBUG uint8_t encoding_variant() const noexcept {
    return _encoding;
  }

  [[nodiscard]]
  ASMJIT_INLINE_NODEBUG uint32_t opcode() const noexcept {
    return _opcode;
  }

  [[nodiscard]]
  ASMJIT_INLINE_NODEBUG bool has_flag(uint8_t flag) const noexcept {
    return (_flags & flag) != 0;
  }

  //! \}
};

ASMJIT_VARAPI const InstInfo _inst_info_table[];

[[nodiscard]]
static ASMJIT_INLINE const InstInfo& inst_info_by_id(InstId inst_id) noexcept {
  inst_id &= uint32_t(InstIdParts::kRealId);
  ASMJIT_ASSERT(Inst::is_defined_id(inst_id));
  return _inst_info_table[inst_id];
}

}  // {InstDB}

//! \}

ASMJIT_END_SUB_NAMESPACE

#endif  // ASMJIT_RV_INST_DB_H_INCLUDED

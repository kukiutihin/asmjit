// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#ifndef ASMJIT_ARM_A64_EMITTER_H_INCLUDED
#define ASMJIT_ARM_A64_EMITTER_H_INCLUDED

#include <asmjit/core/emitter.h>
#include <asmjit/core/globals.h>
// #include <asmjit/riscv/rv_inst_db.h>
#include <asmjit/riscv/rv_operand.h>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

#define ASMJIT_INST_0x(NAME, ID) \
  inline Error NAME() { return _emitter()->_emitI(Inst::kId##ID); }

#define ASMJIT_INST_1x(NAME, ID, T0) \
  inline Error NAME(const T0& o0) { return _emitter()->_emitI(Inst::kId##ID, o0); }

#define ASMJIT_INST_2x(NAME, ID, T0, T1) \
  inline Error NAME(const T0& o0, const T1& o1) { return _emitter()->_emitI(Inst::kId##ID, o0, o1); }

#define ASMJIT_INST_3x(NAME, ID, T0, T1, T2) \
  inline Error NAME(const T0& o0, const T1& o1, const T2& o2) { return _emitter()->_emitI(Inst::kId##ID, o0, o1, o2); }

//! \addtogroup asmjit_rv
//! \{

//! RISC-V emitter.
//!
//! NOTE: This class cannot be instantiated, you can only cast to it and use it as emitter that emits to either
//! \ref Assembler, \ref Builder, or \ref Compiler (use with caution with \ref Compiler as it expects virtual
//! registers to be used).
template <typename This>
struct EmitterExplicitT {
  //! \cond

  ASMJIT_ATTRIBUTE_NO_SANITIZE_UNDEF ASMJIT_INLINE_NODEBUG This* _emitter() noexcept {
    return static_cast<This*>(this);
  }
  ASMJIT_ATTRIBUTE_NO_SANITIZE_UNDEF ASMJIT_INLINE_NODEBUG const This* _emitter() const noexcept {
    return static_cast<const This*>(this);
  }

  //! \endcond

  //! \name RV32I - Integer Register-Immediate Instructions
  //! \{

  ASMJIT_INST_3x(addi, Addi, Gp, Gp, Imm)
  ASMJIT_INST_3x(slti, Slti, Gp, Gp, Imm)
  ASMJIT_INST_3x(sltiu, Sltiu, Gp, Gp, Imm)
  ASMJIT_INST_3x(xori, Xori, Gp, Gp, Imm)
  ASMJIT_INST_3x(ori, Ori, Gp, Gp, Imm)
  ASMJIT_INST_3x(andi, Andi, Gp, Gp, Imm)
  ASMJIT_INST_3x(slli, Slli, Gp, Gp, Imm)
  ASMJIT_INST_3x(srli, Srli, Gp, Gp, Imm)
  ASMJIT_INST_3x(srai, Srai, Gp, Gp, Imm)

  //! \}

  //! \name RV32I - Integer Register-Register Instructions
  //! \{

  ASMJIT_INST_3x(add, Add, Gp, Gp, Gp)
  ASMJIT_INST_3x(sub, Sub, Gp, Gp, Gp)
  ASMJIT_INST_3x(sll, Sll, Gp, Gp, Gp)
  ASMJIT_INST_3x(slt, Slt, Gp, Gp, Gp)
  ASMJIT_INST_3x(sltu, Sltu, Gp, Gp, Gp)
  ASMJIT_INST_3x(xor_, Xor, Gp, Gp, Gp)
  ASMJIT_INST_3x(srl, Srl, Gp, Gp, Gp)
  ASMJIT_INST_3x(sra, Sra, Gp, Gp, Gp)
  ASMJIT_INST_3x(or_, Or, Gp, Gp, Gp)
  ASMJIT_INST_3x(and_, And, Gp, Gp, Gp)

  //! \}

  //! \name RV32I - Upper Immediate Instructions
  //! \{

  ASMJIT_INST_2x(lui, Lui, Gp, Imm)
  ASMJIT_INST_2x(auipc, Auipc, Gp, Imm)

  //! \}

  //! \name RV32I - Unconditional Jump Instructions
  //! \{

  ASMJIT_INST_2x(jal, Jal, Gp, Label)
  ASMJIT_INST_2x(jal, Jal, Gp, Imm)
  ASMJIT_INST_3x(jalr, Jalr, Gp, Gp, Imm)
  ASMJIT_INST_2x(jalr, Jalr, Gp, Mem)

  //! \}

  //! \name RV32I - Conditional Branch Instructions
  //! \{

  ASMJIT_INST_3x(beq, Beq, Gp, Gp, Label)
  ASMJIT_INST_3x(beq, Beq, Gp, Gp, Imm)
  ASMJIT_INST_3x(bne, Bne, Gp, Gp, Label)
  ASMJIT_INST_3x(bne, Bne, Gp, Gp, Imm)
  ASMJIT_INST_3x(blt, Blt, Gp, Gp, Label)
  ASMJIT_INST_3x(blt, Blt, Gp, Gp, Imm)
  ASMJIT_INST_3x(bge, Bge, Gp, Gp, Label)
  ASMJIT_INST_3x(bge, Bge, Gp, Gp, Imm)
  ASMJIT_INST_3x(bltu, Bltu, Gp, Gp, Label)
  ASMJIT_INST_3x(bltu, Bltu, Gp, Gp, Imm)
  ASMJIT_INST_3x(bgeu, Bgeu, Gp, Gp, Label)
  ASMJIT_INST_3x(bgeu, Bgeu, Gp, Gp, Imm)

  //! \}

  //! \name RV32I - Load & Store Instructions
  //! \{

  ASMJIT_INST_2x(lb, Lb, Gp, Mem)
  ASMJIT_INST_2x(lh, Lh, Gp, Mem)
  ASMJIT_INST_2x(lw, Lw, Gp, Mem)
  ASMJIT_INST_2x(lbu, Lbu, Gp, Mem)
  ASMJIT_INST_2x(lhu, Lhu, Gp, Mem)
  ASMJIT_INST_2x(sb, Sb, Gp, Mem)
  ASMJIT_INST_2x(sh, Sh, Gp, Mem)
  ASMJIT_INST_2x(sw, Sw, Gp, Mem)

  //! \}

  //! \name RV32I - Memory Ordering & System Instructions
  //! \{

  ASMJIT_INST_0x(fence, Fence)
  ASMJIT_INST_2x(fence, Fence, Imm, Imm)
  ASMJIT_INST_0x(ecall, Ecall)
  ASMJIT_INST_0x(ebreak, Ebreak)

  //! \}

  //! \name RV64I - Load & Store Instructions
  //! \{

  ASMJIT_INST_2x(lwu, Lwu, Gp, Mem)
  ASMJIT_INST_2x(ld, Ld, Gp, Mem)
  ASMJIT_INST_2x(sd, Sd, Gp, Mem)

  //! \}

  //! \name RV64I - Word Register-Immediate Instructions
  //! \{

  ASMJIT_INST_3x(addiw, Addiw, Gp, Gp, Imm)
  ASMJIT_INST_3x(slliw, Slliw, Gp, Gp, Imm)
  ASMJIT_INST_3x(srliw, Srliw, Gp, Gp, Imm)
  ASMJIT_INST_3x(sraiw, Sraiw, Gp, Gp, Imm)

  //! \}

  //! \name RV64I - Word Register-Register Instructions
  //! \{

  ASMJIT_INST_3x(addw, Addw, Gp, Gp, Gp)
  ASMJIT_INST_3x(subw, Subw, Gp, Gp, Gp)
  ASMJIT_INST_3x(sllw, Sllw, Gp, Gp, Gp)
  ASMJIT_INST_3x(srlw, Srlw, Gp, Gp, Gp)
  ASMJIT_INST_3x(sraw, Sraw, Gp, Gp, Gp)

  //! \}
};
#undef ASMJIT_INST_0x
#undef ASMJIT_INST_1x
#undef ASMJIT_INST_2x
#undef ASMJIT_INST_3x
#undef ASMJIT_INST_4x
#undef ASMJIT_INST_5x
#undef ASMJIT_INST_6x

ASMJIT_END_SUB_NAMESPACE

#endif  // ASMJIT_RV_EMITTER_H_INCLUDED

// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#ifndef ASMJIT_RV_ASSEMBLER_H_INCLUDED
#define ASMJIT_RV_ASSEMBLER_H_INCLUDED

#include <asmjit/core/assembler.h>
#include <asmjit/riscv/rv_emitter.h>
#include <asmjit/riscv/rv_operand.h>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

//! \addtogroup asmjit_rv
//! \{

//! RISC-V assembler implementation.
class ASMJIT_VIRTAPI Assembler final : public BaseAssembler, public EmitterExplicitT<Assembler> {
 public:
  using Base = BaseAssembler;

  //! \name Construction & Destruction
  //! \{

  ASMJIT_API Assembler(CodeHolder* code = nullptr) noexcept;
  ASMJIT_API ~Assembler() noexcept override;

  //! \}

  //! \name Emit
  //! \{

  ASMJIT_API Error _emit(InstId inst_id, const Operand_& o0, const Operand_& o1, const Operand_& o2,
                         const Operand_* op_ext) override;

  //! \}

  //! \name Align
  //! \{

  ASMJIT_API Error align(AlignMode align_mode, uint32_t alignment) override;

  //! \}

  //! \name Events
  //! \{

  ASMJIT_API Error on_attach(CodeHolder& code) noexcept override;
  ASMJIT_API Error on_detach(CodeHolder& code) noexcept override;

  //! \}
};

//! \}

ASMJIT_END_SUB_NAMESPACE

#endif  // ASMJIT_ARM_A64_ASSEMBLER_H_INCLUDED

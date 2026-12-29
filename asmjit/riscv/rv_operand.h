// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#ifndef ASMJIT_RV_OPERAND_H_INCLUDED
#define ASMJIT_RV_OPERAND_H_INCLUDED

#include <asmjit/core/operand.h>
#include <asmjit/riscv/rv_globals.h>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

//! \addtogroup asmjit_rv
//! \{

//! General purpose register.
class Gp : public UniGp {
 public:
  ASMJIT_DEFINE_ABSTRACT_REG(Gp, UniGp)

  //! \name Constants
  //! \{

  //! Special register id.
  enum Id : uint32_t {
    //! Zero register id.
    kIdZr = 0
  };

  //! \}

  //! \name Construction & Accessors
  //! \{

  //! Creates a new general purpose register having the given register id `reg_id`.
  //! `make_r64` is used for both RV32 and RV64; checks are performed in the encoder.
  [[nodiscard]]
  static ASMJIT_INLINE_CONSTEXPR Gp make_r64(uint32_t reg_id) noexcept {
    return Gp(signature_of_t<RegType::kGp64>(), reg_id);
  }

  //! Tests whether this register is the zero register (`x0`).
  [[nodiscard]]
  ASMJIT_INLINE_CONSTEXPR bool is_zr() const noexcept {
    return id() == kIdZr;
  }

  //! \}
};

//! Memory operand (RISC-V).
class Mem : public BaseMem {
 public:
  //! \name Construction & Destruction
  //! \{

  //! Construct a default `Mem` operand, that points to `0`.
  ASMJIT_INLINE_CONSTEXPR Mem() noexcept : BaseMem() {}

  ASMJIT_INLINE_CONSTEXPR Mem(const Mem& other) noexcept : BaseMem(other) {}

  ASMJIT_INLINE_NODEBUG explicit Mem(Globals::NoInit_) noexcept : BaseMem(Globals::NoInit) {}

  //! Construct a memory operand referencing a label (for PC-relative / pseudo-instructions like `auipc` + `lw`/`ld`).
  ASMJIT_INLINE_CONSTEXPR explicit Mem(const Label& base, int32_t off = 0, Signature signature = Signature{0}) noexcept
      : BaseMem(
            Signature::from_op_type(OperandType::kMem) | Signature::from_mem_base_type(RegType::kLabelTag) | signature,
            base.id(), 0, off) {}

  //! Construct a memory operand with a base register and an optional signed offset: `off(base)`.
  ASMJIT_INLINE_CONSTEXPR explicit Mem(const Reg& base, int32_t off = 0, Signature signature = Signature{0}) noexcept
      : BaseMem(Signature::from_op_type(OperandType::kMem) | Signature::from_mem_base_type(base.reg_type()) | signature,
                base.id(), 0, off) {}

  //! Construct a memory operand with an absolute 64-bit address (for RV32I the upper 32 bits are ignored/validated by
  //! encoder).
  ASMJIT_INLINE_CONSTEXPR explicit Mem(uint64_t base, Signature signature = Signature{0}) noexcept
      : BaseMem(Signature::from_op_type(OperandType::kMem) | signature, uint32_t(base >> 32), 0,
                int32_t(uint32_t(base & 0xFFFFFFFFu))) {}

  //! \}

  //! \name Overloaded Operators
  //! \{

  ASMJIT_INLINE_CONSTEXPR Mem& operator=(const Mem& other) noexcept {
    copy_from(other);
    return *this;
  }

  //! \}

  //! \name Clone
  //! \{

  //! Clones the memory operand.
  ASMJIT_INLINE_CONSTEXPR Mem clone() const noexcept { return Mem(*this); }

  //! Returns a new memory operand adjusted by `off`.
  ASMJIT_INLINE_CONSTEXPR Mem clone_adjusted(int64_t off) const noexcept {
    Mem result(*this);
    result.add_offset(off);
    return result;
  }

  //! \}
};

#ifndef _DOXYGEN
namespace regs {
#endif

static constexpr Gp x0 = Gp::make_r64(0);
static constexpr Gp x1 = Gp::make_r64(1);
static constexpr Gp x2 = Gp::make_r64(2);
static constexpr Gp x3 = Gp::make_r64(3);
static constexpr Gp x4 = Gp::make_r64(4);
static constexpr Gp x5 = Gp::make_r64(5);
static constexpr Gp x6 = Gp::make_r64(6);
static constexpr Gp x7 = Gp::make_r64(7);
static constexpr Gp x8 = Gp::make_r64(8);
static constexpr Gp x9 = Gp::make_r64(9);
static constexpr Gp x10 = Gp::make_r64(10);
static constexpr Gp x11 = Gp::make_r64(11);
static constexpr Gp x12 = Gp::make_r64(12);
static constexpr Gp x13 = Gp::make_r64(13);
static constexpr Gp x14 = Gp::make_r64(14);
static constexpr Gp x15 = Gp::make_r64(15);
static constexpr Gp x16 = Gp::make_r64(16);
static constexpr Gp x17 = Gp::make_r64(17);
static constexpr Gp x18 = Gp::make_r64(18);
static constexpr Gp x19 = Gp::make_r64(19);
static constexpr Gp x20 = Gp::make_r64(20);
static constexpr Gp x21 = Gp::make_r64(21);
static constexpr Gp x22 = Gp::make_r64(22);
static constexpr Gp x23 = Gp::make_r64(23);
static constexpr Gp x24 = Gp::make_r64(24);
static constexpr Gp x25 = Gp::make_r64(25);
static constexpr Gp x26 = Gp::make_r64(26);
static constexpr Gp x27 = Gp::make_r64(27);
static constexpr Gp x28 = Gp::make_r64(28);
static constexpr Gp x29 = Gp::make_r64(29);
static constexpr Gp x30 = Gp::make_r64(30);
static constexpr Gp x31 = Gp::make_r64(31);

static constexpr Gp zero = x0;
static constexpr Gp ra = x1;
static constexpr Gp sp = x2;
static constexpr Gp gp = x3;
static constexpr Gp tp = x4;
static constexpr Gp t0 = x5;
static constexpr Gp t1 = x6;
static constexpr Gp t2 = x7;
static constexpr Gp s0 = x8;
static constexpr Gp fp = x8;
static constexpr Gp s1 = x9;
static constexpr Gp a0 = x10;
static constexpr Gp a1 = x11;
static constexpr Gp a2 = x12;
static constexpr Gp a3 = x13;
static constexpr Gp a4 = x14;
static constexpr Gp a5 = x15;
static constexpr Gp a6 = x16;
static constexpr Gp a7 = x17;
static constexpr Gp s2 = x18;
static constexpr Gp s3 = x19;
static constexpr Gp s4 = x20;
static constexpr Gp s5 = x21;
static constexpr Gp s6 = x22;
static constexpr Gp s7 = x23;
static constexpr Gp s8 = x24;
static constexpr Gp s9 = x25;
static constexpr Gp s10 = x26;
static constexpr Gp s11 = x27;
static constexpr Gp t3 = x28;
static constexpr Gp t4 = x29;
static constexpr Gp t5 = x30;
static constexpr Gp t6 = x31;

#ifndef _DOXYGEN
}  // {regs}

using namespace regs;
#endif

//! \name Memory Operand Construction
//! \{

//! Creates `offset(base)` memory operand.
[[nodiscard]]
static ASMJIT_INLINE_CONSTEXPR Mem ptr(const Gp& base, int32_t offset = 0) noexcept {
  return Mem(base, offset);
}

//! Creates `offset(label)` memory operand.
[[nodiscard]]
static ASMJIT_INLINE_CONSTEXPR Mem ptr(const Label& base, int32_t offset = 0) noexcept {
  return Mem(base, offset);
}

//! \}

//! \}

ASMJIT_END_SUB_NAMESPACE

#endif  // ASMJIT_RV_OPERAND_H_INCLUDED

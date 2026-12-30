// This file is part of AsmJit project <https://asmjit.com>
//
// See <asmjit/core.h> or LICENSE.md for license and copyright information
// SPDX-License-Identifier: Zlib

#include <asmjit/core/api_build_p.h>

#include <cstdint>

#include "asmjit/core/arch_traits.h"
#include "asmjit/riscv/rv_globals.h"
#if !defined(ASMJIT_NO_RISCV)

#include <asmjit/core/code_writer_p.h>
#include <asmjit/core/emitter_utils_p.h>
#include <asmjit/core/error.h>
#include <asmjit/riscv/rv_assembler.h>
#include <asmjit/riscv/rv_inst_db.h>
#include <asmjit/riscv/rv_inst_db_p.h>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

//! Helper class to store and manipulate RISC-V opcode.
struct Opcode {
  uint32_t v;

  // --------------------------------------------------------------------------
  // [Opcode Builder]
  // --------------------------------------------------------------------------

  inline uint32_t get() const noexcept { return v; }
  inline void reset(uint32_t value) noexcept { v = value; }

  template <typename T>
  inline Opcode& add_imm(T value, uint32_t bit_index) noexcept {
    return operator|=(uint32_t(value) << bit_index);
  }

  template <typename T>
  inline Opcode& xor_imm(T value, uint32_t bit_index) noexcept {
    return operator^=(uint32_t(value) << bit_index);
  }

  inline Opcode& add_reg(uint32_t id, uint32_t bit_index) noexcept { return operator|=((id & 31u) << bit_index); }
  inline Opcode& add_reg(const Operand_& op, uint32_t bit_index) noexcept { return add_reg(op.id(), bit_index); }

  inline Opcode& add_rd(uint32_t id) noexcept { return add_reg(id, 7); }
  inline Opcode& add_rs1(uint32_t id) noexcept { return add_reg(id, 15); }
  inline Opcode& add_rs2(uint32_t id) noexcept { return add_reg(id, 20); }

  inline Opcode& operator=(uint32_t x) noexcept {
    v = x;
    return *this;
  }

  inline Opcode& operator&=(uint32_t x) noexcept {
    v &= x;
    return *this;
  }

  inline Opcode& operator|=(uint32_t x) noexcept {
    v |= x;
    return *this;
  }

  inline Opcode& operator^=(uint32_t x) noexcept {
    v ^= x;
    return *this;
  }

  inline uint32_t operator&(uint32_t x) const noexcept { return v & x; }
  inline uint32_t operator|(uint32_t x) const noexcept { return v | x; }
  inline uint32_t operator^(uint32_t x) const noexcept { return v ^ x; }
};

// rv::Assembler - Construction & Destruction
// ===========================================

Assembler::Assembler(CodeHolder* code) noexcept : BaseAssembler() {
  _arch_mask = uint64_t(1) << uint32_t(Arch::kRISCV32) | uint64_t(1) << uint32_t(Arch::kRISCV64);

  if (code) {
    code->attach(this);
  }
}

Assembler::~Assembler() noexcept {}

// rv::Assembler - Align
// =====================

Error Assembler::align(AlignMode align_mode, uint32_t alignment) {
  if (ASMJIT_UNLIKELY(!_code)) {
    return report_error(make_error(Error::kNotInitialized));
  }

  if (ASMJIT_UNLIKELY(alignment == 0 || (alignment & (alignment - 1)) != 0 || alignment > Globals::kMaxAlignment)) {
    return report_error(make_error(Error::kInvalidArgument));
  }

  size_t offset = this->offset();
  size_t diff = ((offset + alignment - 1) & ~size_t(alignment - 1)) - offset;
  if (diff == 0) {
    return Error::kOk;
  }

  CodeWriter writer(this);
  ASMJIT_PROPAGATE(writer.ensure_space(this, diff));

  if (align_mode == AlignMode::kCode) {
    // Emit RISC-V NOPs (addi x0, x0, 0 = 0x00000013) while 4-byte chunks remain.
    while (diff >= 4) {
      writer.emit32u_le(0x00000013u);
      diff -= 4;
    }
  }

  // Pad remaining bytes (or all bytes for kData / kZero) with zeros.
  if (diff > 0) {
    writer.emit_zeros(diff);
  }

  writer.done(this);
  return Error::kOk;
}

// rv::Assembler - Emit
// =====================

#define ENC_OPS1(OP0) (uint32_t(OperandType::k##OP0))

#define ENC_OPS2(OP0, OP1) (uint32_t(OperandType::k##OP0) + (uint32_t(OperandType::k##OP1) << 3))

#define ENC_OPS3(OP0, OP1, OP2) \
  (uint32_t(OperandType::k##OP0) + (uint32_t(OperandType::k##OP1) << 3) + (uint32_t(OperandType::k##OP2) << 6))

// Helper for checking bounds for immediates.
template <typename T, uint8_t bits>
bool fits_in_bits(T num) {
  return num < (1 << (bits - 1)) && num >= -(1 << (bits - 1));
}

Error Assembler::_emit(InstId inst_id, const Operand_& o0, const Operand_& o1, const Operand_& o2,
                       const Operand_* op_ext) {
  // Logging/Validation/Error.
  constexpr InstOptions kRequiresSpecialHandling = InstOptions::kReserved;

  Error err;
  CodeWriter writer(this);

  // Combine all instruction options and also check whether the instruction
  // is valid. All options that require special handling (including invalid
  // instruction) are handled by the next branch.
  InstOptions options = InstOptions(inst_id - 1 >= Inst::_kIdCount - 1) |
                        InstOptions((size_t)(_buffer_end - writer.cursor()) < 4) | inst_options() |
                        forced_inst_options();

  inst_id = inst_id & uint32_t(InstIdParts::kRealId);

  if (inst_id >= Inst::_kIdCount) {
    inst_id = 0;
  }

  const InstDB::InstInfo* inst_info = &InstDB::_inst_info_table[inst_id];

  Opcode opcode;
  uint32_t isign4;
  uint32_t inst_flags;

  const Operand_& o3 = op_ext[EmitterUtils::kOp3];
  // const Operand_* rm_rel = nullptr;

  // These are only used when instruction uses a relative displacement.
  // OffsetFormat offset_format;  // Offset format.
  // uint64_t offset_value;       // Offset value (if known).

  if (ASMJIT_UNLIKELY(axl::test(options, kRequiresSpecialHandling))) {
    if (ASMJIT_UNLIKELY(!_code)) {
      return report_error(make_error(Error::kNotInitialized));
    }

    // Unknown instruction.
    if (ASMJIT_UNLIKELY(inst_id == 0)) {
      goto InvalidInstruction;
    }

    // Grow request, happens rarely.
    err = writer.ensure_space(this, 4);
    if (ASMJIT_UNLIKELY(err != Error::kOk)) {
      goto Failed;
    }
  }

  // Signature of the first 4 operands.
  isign4 = (uint32_t(o0.op_type())) + (uint32_t(o1.op_type()) << 3) + (uint32_t(o2.op_type()) << 6) +
           (uint32_t(o3.op_type()) << 9);
  inst_flags = inst_info->flags();

  if (ASMJIT_UNLIKELY((inst_flags & InstDB::kInstFlagRV64) && !is_64bit())) {
    goto InvalidInstruction;
  }

  opcode.reset(inst_info->opcode());

  switch (inst_info->_encoding) {
    case InstDB::kEncodingR:
      if (ASMJIT_UNLIKELY(isign4 != ENC_OPS3(Reg, Reg, Reg))) {
        goto InvalidInstruction;
      }

      opcode.add_rd(o0.id());
      opcode.add_rs1(o1.id());
      opcode.add_rs2(o2.id());
      goto EmitOp;

    case InstDB::kEncodingI: {
      uint32_t rs1;
      int64_t immediate;

      if (isign4 == ENC_OPS3(Reg, Reg, Imm)) {
        rs1 = o1.id();
        immediate = o2.as<Imm>().value();

      } else if (isign4 == ENC_OPS2(Reg, Mem)) {
        const Mem& m = o1.as<Mem>();

        // RISC-V doesnt supports labels as base addresses and index registers.
        if (ASMJIT_UNLIKELY(!m.has_base_reg() || m.has_index())) {
          goto InvalidAddress;
        }

        rs1 = m.base_id();
        immediate = m.offset();

      } else {
        goto InvalidInstruction;
      }

      if (ASMJIT_UNLIKELY(!fits_in_bits<int64_t, 12>(immediate))) {
        goto InvalidImmediate;
      }

      opcode.add_rd(o0.id());
      opcode.add_rs1(rs1);
      opcode.add_imm(uint32_t(immediate) & 0xFFFu, 20);
      goto EmitOp;
    }

    case InstDB::kEncodingS: {
      uint32_t rs1;
      int64_t immediate;

      if (isign4 == ENC_OPS2(Reg, Mem)) {
        const Mem& m = o1.as<Mem>();
        if (ASMJIT_UNLIKELY(!m.has_base_reg() || m.has_index())) {
          goto InvalidAddress;
        }
        rs1 = m.base_id();
        immediate = m.offset();

      } else if (isign4 == ENC_OPS3(Reg, Reg, Imm)) {
        rs1 = o1.id();
        immediate = o2.as<Imm>().value();

      } else {
        goto InvalidInstruction;
      }

      if (ASMJIT_UNLIKELY(!fits_in_bits<int64_t, 12>(immediate))) {
        goto InvalidImmediate;
      }

      uint32_t imm = uint32_t(immediate);
      opcode.add_rs1(rs1);
      opcode.add_rs2(o0.id());
      opcode.add_imm(imm & 0x1Fu, 7);          // imm[4:0]  -> [11:7]
      opcode.add_imm((imm >> 5) & 0x7Fu, 25);  // imm[11:5] -> [31:25]
      goto EmitOp;
    }

      // TODO
    case InstDB::kEncodingB:
      goto InvalidInstruction;

    case InstDB::kEncodingU: {
      if (ASMJIT_UNLIKELY(isign4 != ENC_OPS2(Reg, Imm))) {
        goto InvalidInstruction;
      }

      uint64_t immediate = uint64_t(o1.as<Imm>().value());
      if (ASMJIT_UNLIKELY(immediate > 0xFFFFFu)) {
        goto InvalidImmediate;
      }

      opcode.add_rd(o0.id());
      opcode.add_imm(immediate & 0xFFFFFu, 12);
      goto EmitOp;
    }

      // TODO
    case InstDB::kEncodingJ:
      goto InvalidInstruction;

    case InstDB::kEncodingShiftImm: {
      if (ASMJIT_UNLIKELY(isign4 != ENC_OPS3(Reg, Reg, Imm))) {
        goto InvalidInstruction;
      }

      //! Shift amount value stored in [4:0] immediate bits for RV32 and [5:0] for RV64,
      //! but RV64 only instructions (*w) also store shamt in [4:0].
      uint32_t shamt_limit = is_64bit() && !(inst_flags & InstDB::kInstFlagRV64) ? 64 : 32;
      uint64_t shamt = o2.as<Imm>().value_as<uint64_t>();

      if (shamt >= shamt_limit) {
        goto InvalidImmediate;
      }

      opcode.add_reg(o0.id(), 7);           // rd
      opcode.add_reg(o1.id(), 15);          // rs1
      opcode.add_imm(uint32_t(shamt), 20);  // shamt[4:0] or shamt[5:0]
      goto EmitOp;
    }

    case InstDB::kEncodingFence: {
      uint32_t pred = 0xFu;
      uint32_t succ = 0xFu;

      if (isign4 == ENC_OPS2(Imm, Imm)) {
        uint64_t p = uint64_t(o0.as<Imm>().value());
        uint64_t s = uint64_t(o1.as<Imm>().value());

        if (ASMJIT_UNLIKELY(p > 0xFu || s > 0xFu)) {
          goto InvalidImmediate;
        }

        pred = uint32_t(p);
        succ = uint32_t(s);

      } else if (ASMJIT_UNLIKELY(isign4 != 0)) {
        goto InvalidInstruction;
      }

      opcode.add_imm(succ, 20);
      opcode.add_imm(pred, 24);
      goto EmitOp;
    }

    case InstDB::kEncodingSystem:
      if (ASMJIT_UNLIKELY(isign4 != 0)) {
        goto InvalidInstruction;
      }

      if (inst_id == Inst::kIdEbreak) {
        opcode.add_imm(0b1, 20);
      }

      goto EmitOp;
  }

EmitOp:
  writer.emit32u_le(opcode.get());
  writer.done(this);
  reset_inst_options();
  return Error::kOk;

InvalidInstruction:
  err = make_error(Error::kInvalidInstruction);
  goto Failed;

InvalidAddress:
  err = make_error(Error::kInvalidAddress);
  goto Failed;

InvalidImmediate:
  err = make_error(Error::kInvalidImmediate);
  goto Failed;

Failed:
  reset_inst_options();
  return report_error(err);
}

#undef ENC_OPS1
#undef ENC_OPS2
#undef ENC_OPS3
#undef ENC_OPS4

// rv::Assembler - Events
// =======================

Error Assembler::on_attach(CodeHolder& code) noexcept {
  ASMJIT_PROPAGATE(Base::on_attach(code));
  _instruction_alignment = uint8_t(4);
  return Error::kOk;
}

Error Assembler::on_detach(CodeHolder& code) noexcept { return Base::on_detach(code); }

ASMJIT_END_SUB_NAMESPACE

#endif  // !ASMJIT_NO_RISCV

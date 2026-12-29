#ifndef ASMJIT_RV_INST_DB_P_H_INCLUDED
#define ASMJIT_RV_INST_DB_P_H_INCLUDED

#include <asmjit/riscv/rv_inst_db.h>

ASMJIT_BEGIN_SUB_NAMESPACE(rv)

//! \cond INTERNAL
//! \addtogroup asmjit_rv
//! \{

namespace InstDB {

//! RISC-V instruction formats
enum EncodingId : uint8_t {
  kEncodingNone = 0,

  //! Default RISC-V encoding formats.
  kEncodingR,
  kEncodingI,
  kEncodingS,
  kEncodingB,
  kEncodingU,
  kEncodingJ,

  // The following formats are specializations of the I-type format.

  //! Shift amount is encoded in the lower 5 (6 for RV64) bits of the I-immediate field.
  //! Other bits filled by zeros, except SRAI.
  kEncodingShiftImm,

  //! In FENCE instruction, access flags are encoded in place of I-immediate field.
  kEncodingFence,

  //! SYSTEM instructions combine the `funct7` and `rs2` fields into a single large `func12` field.
  kEncodingSystem
};

}  // {InstDB}

//! \}
//! \endcond

ASMJIT_END_SUB_NAMESPACE

#endif  // ASMJIT_RV_INST_DB_P_H_INCLUDED

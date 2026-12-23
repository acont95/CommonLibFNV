#pragma once
#include <cstdint>
#include "Gamebryo/NiPoint3InterpController.hpp"

namespace CommonLib {

  class NiMaterialColorController : public NiPoint3InterpController
  {
    public:

      enum Field
      {
        AMB = 0x0,
        DIFF = 0x1,
        SPEC = 0x2,
        SELF_ILLUM = 0x3,
      };

      std::uint16_t m_uFlags;

      virtual ~NiMaterialColorController();
  };

  static_assert(sizeof(NiMaterialColorController) == 0x3C, "NiMaterialColorController has wrong size");
  
} // namespace CommonLib

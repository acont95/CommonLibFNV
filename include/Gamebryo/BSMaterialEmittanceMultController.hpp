#pragma once
#include <cstdint>
#include "Gamebryo/NiFloatInterpController.hpp"

namespace CommonLib {

  class BSMaterialEmittanceMultController : public NiFloatInterpController
  {
    public:
      virtual ~BSMaterialEmittanceMultController();
  };

  static_assert(sizeof(BSMaterialEmittanceMultController) == 0x38, "BSMaterialEmittanceMultController has wrong size");
  
} // namespace CommonLib

#pragma once
#include "Gamebryo/NiSingleInterpController.hpp"

namespace CommonLib {

  class NiFloatInterpController : public NiSingleInterpController
  {
    public:
      virtual ~NiFloatInterpController();

      virtual void GetTargetFloatValue(float& fValue);
  };

  static_assert(sizeof(NiFloatInterpController) == 0x38, "NiFloatInterpController has wrong size");
  
} // namespace CommonLib

#pragma once
#include "Gamebryo/NiInterpController.hpp"

namespace CommonLib {

  class NiInterpolator;

  class NiSingleInterpController : public NiInterpController
  {
    public:
      NiPointer<NiInterpolator> m_spInterpolator;

      virtual ~NiSingleInterpController();

      virtual bool InterpTargetIsCorrectType(NiObjectNET * pkTarget) const;
  };

  static_assert(sizeof(NiSingleInterpController) == 0x38, "NiSingleInterpController has wrong size");
  
} // namespace CommonLib

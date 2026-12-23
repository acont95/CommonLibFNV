#pragma once
#include "Gamebryo/NiSingleInterpController.hpp"

namespace CommonLib {

  class NiPoint3;

  class NiPoint3InterpController : public NiSingleInterpController
  {
    public:

      virtual ~NiPoint3InterpController();

      virtual void GetTargetPoint3Value(NiPoint3& kValue);
  };

  static_assert(sizeof(NiPoint3InterpController) == 0x38, "NiPoint3InterpController has wrong size");
  
} // namespace CommonLib

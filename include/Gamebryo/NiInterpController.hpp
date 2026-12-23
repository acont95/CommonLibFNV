#pragma once
#include "Gamebryo/NiTimeController.hpp"

namespace CommonLib {

  class NiFixedString;
  class NiInterpolator;
  class NiBlendInterpolator;

  class NiInterpController : public NiTimeController
  {
    public:
      virtual ~NiInterpController();

      virtual unsigned short       GetInterpolatorCount() const;
      virtual const char*          GetInterpolatorID(unsigned short usIndex = 0) const;
      virtual unsigned short       GetInterpolatorIndex(const char* pcID) const;
      virtual unsigned short       GetInterpolatorIndexFx(const NiFixedString& kID) const;
      virtual NiInterpolator*      GetInterpolator(unsigned short usIndex = 0) const;
      virtual void                 SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0);
      virtual void                 ResetTimeExtrema();
      virtual const char*          GetCtlrID() const;
      virtual NiInterpolator*      CreatePoseInterpolator(unsigned short usIndex = 0);
      virtual void                 SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex = 0);
      virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex = 0, bool bManagerControlled = false, bool bBool = false, float fWeightThreshold = 0.0f, unsigned char ucArraySize = 2);
      virtual void                 GuaranteeTimeRange(float fStartTime, float fEndTime);
      virtual bool                 InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const;
  };

  static_assert(sizeof(NiInterpController) == 0x34, "NiInterpController has wrong size");
  
} // namespace CommonLib

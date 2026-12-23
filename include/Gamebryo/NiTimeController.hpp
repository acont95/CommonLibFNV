#pragma once
#include <cstdint>
#include "Gamebryo/NiObject.hpp"
#include "Gamebryo/NiPointer.hpp"

namespace CommonLib {

  class NiObjectNET;
  class NiUpdateData;

  class NiTimeController : public NiObject
  {
    public:

      enum AnimType
      {
        APP_TIME = 0x0,
        APP_INIT = 0x1,
      };

      enum CycleType 
      {
        LOOP = 0x0,
        REVERSE = 0x1,
        CLAMP = 0x2,
        MAX_CYCLE_TYPES = 0x3,
      };

      std::uint16_t m_uFlags;
      float m_fFrequency;
      float m_fPhase;
      float m_fLoKeyTime;
      float m_fHiKeyTime;
      float m_fStartTime;
      float m_fLastTime;
      float m_fWeightedLastTime;
      float m_fScaledTime;
      NiObjectNET *m_pkTarget;
      NiPointer<NiTimeController> m_spNext;

      virtual ~NiTimeController();

      virtual void  Start(float afTime);
      virtual void  Stop();
      virtual void  Update(NiUpdateData* arData);
      virtual void  SetTarget(NiObjectNET* apTarget);
      virtual bool  IsTransformController() const;
      virtual bool  IsVertexController() const;
      virtual float ComputeScaledTime(float afTime);
      virtual void  OnPreDisplay();
      virtual bool  IsStreamable() const;
      virtual bool  TargetIsRequiredType() const;
  };

  static_assert(sizeof(NiTimeController) == 0x34, "NiTimeController has wrong size");
  
} // namespace CommonLib

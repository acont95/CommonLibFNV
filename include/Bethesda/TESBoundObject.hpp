#pragma once
#include "Gamebryo/NiNPShortPoint3.hpp"
#include "Bethesda/TESObject.hpp"

namespace CommonLib {

  class TESObjectREFR;

  class TESBoundObject : public TESObject
  {
    public:
      virtual NiAVObject* Clone3D(TESObjectREFR *);
      virtual bool ReplaceModel(const char *);

      struct BOUND_DATA
      {
        NiNPShortPoint3 BoundMin;
        NiNPShortPoint3 BoundMax;
      };

      BOUND_DATA BoundData;
  };

  static_assert(sizeof(TESBoundObject) == 0x30, "TESBoundObject has wrong size");
  
} // namespace CommonLib

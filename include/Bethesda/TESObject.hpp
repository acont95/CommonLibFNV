#pragma once
#include "Bethesda/TESForm.hpp"

namespace CommonLib {

  class TESObjectList;
  class NiAVObject;
  class TESWaterForm;
  class BipedAnim;

  class TESObject : public TESForm {
    public:

      TESObjectList *m_pParentList;
      TESObject *nod_lpPrev;
      TESObject *nod_lpNext;

      virtual NiAVObject* Load3D();
      virtual bool IsBoundAnimObject();
      virtual TESWaterForm* GetWaterType();
      virtual bool IsAutoCalc();
      virtual void SetAutoCalc(bool);
      virtual NiAVObject* Clone3D(TESObjectREFR *, bool);
      virtual void UnClone3D(TESObjectREFR *);
      virtual bool IsMarker();
      virtual bool IsOcclusionMarker();
      virtual void InitDefaultWorn();
      virtual bool ReplaceModel();
      virtual bool ReplaceModel(BipedAnim *);
      virtual void Set3D(NiAVObject *, bool);
      virtual unsigned int IncRef();
      virtual unsigned int DecRef();
      virtual NiAVObject* LoadGraphics(TESObjectREFR *);
  };

  static_assert(sizeof(TESObject) == 0x24, "TESObject has wrong size");
  
} // namespace CommonLib

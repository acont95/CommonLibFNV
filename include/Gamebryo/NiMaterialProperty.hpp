#pragma once
#include "Gamebryo/NiProperty.hpp"
#include "Gamebryo/NiColor.hpp"

namespace CommonLib {

  class NiMaterialProperty : public NiProperty
  {
    public:
      int m_iIndex;
      NiColor m_spec;
      NiColor m_emit;
      NiColor *m_external_emit;
      float m_fShine;
      float m_fAlpha;
      float m_fEmitMult;
      unsigned int m_uiRevID;
      void *m_pvRendererData;
  };

  static_assert(sizeof(NiMaterialProperty) == 0x4C, "NiMaterialProperty has wrong size");
  
} // namespace CommonLib

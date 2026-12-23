#pragma once
#include "Gamebryo/NiObjectNET.hpp"

namespace CommonLib {

  class NiProperty : public NiObjectNET
  {
    public:
      enum
      {
        ALPHA = 0x0,
        CULLING = 0x1,
        MATERIAL = 0x2,
        SHADE = 0x3,
        STENCIL = 0x4,
        TEXTURING = 0x5,
        WIREFRAME = 0x6,
        MAX_TYPES = 0x7,
        DITHER = 0x8,
        SPECULAR = 0x9,
        VERTEX_COLOR = 0xA,
        ZBUFFER = 0xB,
        REND_SPEC = 0xC,
      };
  };

  static_assert(sizeof(NiProperty) == 0x18, "NiProperty has wrong size");
  
} // namespace CommonLib

#pragma once
#include "Gamebryo/NiPointer.hpp"
#include "Gamebryo/NiAccumulator.hpp"
#include "Gamebryo/NiShader.hpp"
#include "Gamebryo/NiCriticalSection.hpp"

namespace CommonLib {

  class NiPropertyState;
  class NiDynamicEffectState;

  class NiRenderer : public NiObject
  {
    public:
      NiRenderer();
      virtual ~NiRenderer();

      enum ClearFlags
      {
        CLEAR_BACKBUFFER = 0x1,
        CLEAR_STENCIL = 0x2,
        CLEAR_ZBUFFER = 0x4,
        CLEAR_NONE = 0x0,
        CLEAR_ALL = 0x7,
      };

      enum {
        CAPS_PALETTIZED = 0x1,
        CAPS_HARDWARESKINNING = 0x2,
        CAPS_NONPOW2_CONDITIONAL_TEXT = 0x4,
        CAPS_NONPOW2_TEXT = 0x8,
        CAPS_AA_RENDERED_TEXTURES = 0x10,
        CAPS_MAX = 0x10,
      };

      enum EFrameState
      {
        FRAMESTATE_OUTSIDE_FRAME = 0x0,
        FRAMESTATE_INSIDE_FRAME = 0x1,
        FRAMESTATE_INSIDE_OFFSCREEN_FRAME = 0x2,
        FRAMESTATE_WAITING_FOR_DISPLAY = 0x3,
      };


      NiPointer<NiAccumulator> m_spAccum;
      NiPropertyState *m_pkCurrProp;
      NiDynamicEffectState *m_pkCurrEffects;
      NiPointer<NiShader> m_spErrorShader;
      NiCriticalSection m_kRendererLock;
      NiCriticalSection m_kPrecacheCriticalSection;
      NiCriticalSection m_kSourceDataCriticalSection;
      NiRenderer::EFrameState m_eFrameState;
      unsigned int m_uiFrameID;
      bool m_bRenderTargetGroupActive;
      bool m_bBatchRendering;
  };

  static_assert(sizeof(NiRenderer) == 0x280, "NiRenderer has wrong size");
  
} // namespace CommonLib

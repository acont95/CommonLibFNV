#pragma once
#include <cstdint>
#include <D3D9.h>
#include <D3D9Caps.h>
#include <D3D9Types.h>
#include "Gamebryo/NiObject.hpp"
#include "Gamebryo/NiRenderer.hpp"
#include "Gamebryo/NiTPointerMap.hpp"
#include "Gamebryo/NiUniversalTypes.hpp"
#include "Gamebryo/NiSkinPartition.hpp"
#include "Gamebryo/NiTPointerList.hpp"
#include "Gamebryo/NiD3DShaderLibraryVersion.hpp"
#include "Gamebryo/NiTMap.hpp"
#include "Gamebryo/NiFrustum.hpp"
#include "Gamebryo/NiRect.hpp"

namespace CommonLib {

  class NiVBBlock;
  class NiDX9SystemDesc;
  class NiDX9AdapterDesc;
  class NiDX9DeviceDesc;
  class NiGeometry;
  class NiGeometryBufferData;
  class NiD3DShaderInterface;
  class PrePackObject;
  class NiPixelFormat;
  class NiPixelData;
  class NiRenderTargetGroup;
  class NiD3DGeometryGroupManager;
  class NiUnsharedGeometryGroup;
  class NiDX9RenderState;
  class NiDynamicGeometryGroup;
  class NiDX9VertexBufferManager;
  class NiDX9IndexBufferManager;
  class NiDX9TextureManager;
  class NiRenderedTexture;
  class NiDX9LightManager;
  class NiDX9RenderedTextureData;
  class NiRenderedCubeMap;
  class NiDX9RenderedCubeMapData;
  class NiDynamicTexture;
  class NiDX9DynamicTextureData;
  class NiTexture;
  class NiDX92DBufferData;
  class NiD3DDefaultShader;
  class NiMaterial;

  typedef LPDIRECT3D9 (CALLBACK *NILPD3DCREATE) (unsigned int);

  class NiDX9Renderer : public NiRenderer
  {
    public:

      // Flags for creation options.
      enum FlagType
      {
        USE_NOFLAGS                      = 0x00000000,
        USE_MANUALDEPTHSTENCIL           = 0x00000001,
        USE_FULLSCREEN                   = 0x00000004,
        USE_STENCIL                      = 0x00000008,
        USE_16BITBUFFERS                 = 0x00000010,
        USE_MULTITHREADED                = 0x00000020,
        USE_FPU_PRESERVE                 = 0x00000040
      };

      // Device Description
      enum DeviceDesc
      {
        DEVDESC_PURE,
        DEVDESC_HAL_HWVERTEX,
        DEVDESC_HAL_MIXEDVERTEX,
        DEVDESC_HAL_SWVERTEX,
        DEVDESC_REF,
        DEVDESC_REF_HWVERTEX,
        DEVDESC_REF_MIXEDVERTEX,
        DEVDESC_NUM
      };

      //  DX9 supported frame buffer formats
      enum FrameBufferFormat
      {
        FBFMT_UNKNOWN = 0,
        FBFMT_R8G8B8,
        FBFMT_A8R8G8B8,
        FBFMT_X8R8G8B8,
        FBFMT_R5G6B5,
        FBFMT_X1R5G5B5,
        FBFMT_A1R5G5B5,
        FBFMT_A4R4G4B4,
        FBFMT_R3G3B2,
        FBFMT_A8,
        FBFMT_A8R3G3B2,
        FBFMT_X4R4G4B4,
        FBFMT_R16F,
        FBFMT_G16R16F,
        FBFMT_A16B16G16R16F,
        FBFMT_R32F,
        FBFMT_G32R32F,
        FBFMT_A32B32G32R32F,
        FBFMT_NUM
      };

      //  DX9 supported depth/stencil buffer formats
      enum DepthStencilFormat
      {
        DSFMT_UNKNOWN      =   0,
        DSFMT_D16_LOCKABLE =  70,
        DSFMT_D32          =  71,
        DSFMT_D15S1        =  73,
        DSFMT_D24S8        =  75,
        DSFMT_D16          =  80,
        DSFMT_D24X8        =  77,
        DSFMT_D24X4S4      =  79,
      };

      // Presentation Interval
      enum PresentationInterval
      {
        PRESENT_INTERVAL_IMMEDIATE = 0,
        PRESENT_INTERVAL_ONE = 1,
        PRESENT_INTERVAL_TWO = 2,
        PRESENT_INTERVAL_THREE = 3,
        PRESENT_INTERVAL_FOUR = 4,
        PRESENT_INTERVAL_NUM
      };

      // Swap Effect
      enum SwapEffect
      {
        SWAPEFFECT_DEFAULT,
        SWAPEFFECT_DISCARD,
        SWAPEFFECT_FLIP,
        SWAPEFFECT_COPY,
        SWAPEFFECT_NUM
      };

      enum FramebufferMode
      {
        FBMODE_DEFAULT,
        FBMODE_LOCKABLE,
        FBMODE_MULTISAMPLES_2           = 0x00010000,
        FBMODE_MULTISAMPLES_3           = 0x00020000,
        FBMODE_MULTISAMPLES_4           = 0x00030000,
        FBMODE_MULTISAMPLES_5           = 0x00040000,
        FBMODE_MULTISAMPLES_6           = 0x00050000,
        FBMODE_MULTISAMPLES_7           = 0x00060000,
        FBMODE_MULTISAMPLES_8           = 0x00070000,
        FBMODE_MULTISAMPLES_9           = 0x00080000,
        FBMODE_MULTISAMPLES_10          = 0x00090000,
        FBMODE_MULTISAMPLES_11          = 0x000a0000,
        FBMODE_MULTISAMPLES_12          = 0x000b0000,
        FBMODE_MULTISAMPLES_13          = 0x000c0000,
        FBMODE_MULTISAMPLES_14          = 0x000d0000,
        FBMODE_MULTISAMPLES_15          = 0x000e0000,
        FBMODE_MULTISAMPLES_16          = 0x000f0000,
        FBMODE_MULTISAMPLES_NONMASKABLE = 0x80000000,
        FBMODE_QUALITY_MASK             = 0x0000FFFF,
        FBMODE_NUM = 18
      };

      // Refresh Rate
      enum RefreshRate
      {
        REFRESHRATE_DEFAULT   = 0
      };

      enum TexFormat
      {
        TEX_RGB555,
        TEX_RGB565,
        TEX_RGB888,
        TEX_RGBA5551,
        TEX_RGBA4444,
        TEX_RGBA8888,
        TEX_PAL8,
        TEX_PALA8,
        TEX_DXT1,
        TEX_DXT3,
        TEX_DXT5,
        TEX_BUMP88,
        TEX_BUMPLUMA556,
        TEX_BUMPLUMA888,
        TEX_L8,
        TEX_A8,
        TEX_R16F,
        TEX_RG32F,
        TEX_RGBA64F,
        TEX_R32F,
        TEX_RG64F,
        TEX_RGBA128F,
        TEX_DEFAULT,
        TEX_NUM         = TEX_DEFAULT
      };

      enum TexUsage
      {
        TEXUSE_TEX,
        TEXUSE_RENDERED_TEX,
        TEXUSE_CUBE,
        TEXUSE_RENDERED_CUBE,
        TEXUSE_NUM
      };

      enum FramebufferStatus
      {
        FBSTATUS_OK,
        FBSTATUS_NOT_FOUND,
        FBSTATUS_NEEDS_RESET
      };

      enum RecreateStatus
      {
        RECREATESTATUS_FAILED,
        RECREATESTATUS_RESTORED,
        RECREATESTATUS_OK,
      };

      enum
      {
        HW_BONE_LIMIT = 4
      };

      virtual ~NiDX9Renderer();

      // Callbacks for improved response to D3D device reset
      typedef bool (*RESETNOTIFYFUNC)(bool bBeforeReset, void* pvData);

      typedef bool (*LOSTDEVICENOTIFYFUNC)(void* pvData);

      LPDIRECT3DVERTEXDECLARATION9 hParticleVertedDecls[2];

      LPDIRECT3DDEVICE9 m_pkD3DDevice9;
      D3DCAPS9 m_kD3DCaps9;

      NiWindowRef m_kWndDevice;
      NiWindowRef m_kWndFocus;
      mutable char m_acDriverDesc[512];
      unsigned int m_uiAdapter;
      D3DDEVTYPE m_eDevType;
      unsigned int m_uiBehaviorFlags;
      D3DFORMAT m_eAdapterFormat;
      bool m_bSWVertexCapable;
      bool m_bSWVertexSwitchable;
      
      const NiDX9AdapterDesc* m_pkAdapterDesc;
      const NiDX9DeviceDesc* m_pkDeviceDesc;

      unsigned int m_uiBackground;
      float m_fZClear;
      unsigned int m_uiStencilClear;
      unsigned int m_uiRendFlags;
      mutable char m_acBehavior[32];

      // Prepacking
      NiTPointerMap<NiVBBlock*, PrePackObject*> m_kPrePackObjects;

      // Batches
      class BatchedObject : public NiMemObject
      {
      public:
        void Release();
        static void Purge();

        NiGeometry* m_pkGeometry;
        NiSkinPartition::Partition* m_pkCurrPartition;

        NiGeometryBufferData* m_pkBuffData;
        
        BatchedObject* m_pkNext;
      };

      BatchedObject* m_pkBatchHead;
      BatchedObject* m_pkBatchTail;
      NiPropertyState* m_pkBatchedPropertyState;
      NiDynamicEffectState* m_pkBatchedEffectState;
      NiPointer<NiD3DShaderInterface> m_spBatchedShader;

      // Local copies of camera vectors for points and texture transforms
      NiPoint3 m_kCamRight;
      NiPoint3 m_kCamUp;
      NiPoint3 m_kModelCamRight;
      NiPoint3 m_kModelCamUp;

      NiBound m_kWorldBound;
	    const NiBound m_kDefaultBound;

      float m_fNearDepth, m_fDepthRange;
      
      D3DMATRIX m_kD3DIdentity;

      D3DVIEWPORT9 m_kD3DPort; // full framebuffer viewport

      unsigned int m_uiHWBones;
      unsigned int m_uiMaxStreams;
      unsigned int m_uiMaxPixelShaderVersion;
      unsigned int m_uiMaxVertexShaderVersion;
      bool m_bMipmapCubeMaps;
      bool m_bDynamicTexturesCapable;

      unsigned int m_uiResetCounter;
      bool m_bDeviceLost;

      // Pixel Format mappings
      NiPixelFormat* m_aapkTextureFormats[TEXUSE_NUM][TEX_NUM];
      NiPixelFormat* m_apkDefaultTextureFormat[TEXUSE_NUM];
      // Default texture data
      NiPointer<NiPixelData> m_aspDefaultTextureData[TEXUSE_NUM];

      TexFormat m_eReplacementDataFormat;

      NiPointer<NiRenderTargetGroup> m_spDefaultRenderTargetGroup;
      NiRenderTargetGroup* m_pkCurrRenderTargetGroup;

      NiRenderTargetGroup* m_pkCurrOnscreenRenderTargetGroup;
      NiTPointerMap<NiWindowRef, NiPointer<NiRenderTargetGroup>> 
          m_kOnscreenRenderTargetGroups;
      unsigned int m_uiMaxNumRenderTargets;
      bool m_bIndependentBitDepths;
      bool m_bMRTPostPixelShaderBlending;

      NiPointer<NiPropertyState> m_spScreenTexturePropertyState;

      // Geometry Groups
      NiD3DGeometryGroupManager* m_pkGeometryGroupManager;
      NiUnsharedGeometryGroup* m_pkDefaultGroup;
      NiDynamicGeometryGroup* m_pkDynamicGroup;

      // Managers
      NiDX9RenderState* m_pkRenderState;
      NiDX9VertexBufferManager* m_pkVBManager;
      NiDX9IndexBufferManager* m_pkIBManager;
      NiDX9TextureManager* m_pkTextureManager;
      NiDX9LightManager* m_pkLightManager;

      // Rendered textures and cube maps
      NiTPointerMap<NiRenderedTexture*, NiDX9RenderedTextureData*> 
          m_kRenderedTextures;
      NiTPointerMap<NiRenderedCubeMap*, NiDX9RenderedCubeMapData*> 
          m_kRenderedCubeMaps;

      // Dynamic textures
      NiTPointerMap<NiDynamicTexture*, NiDX9DynamicTextureData*> 
          m_kDynamicTextures;
 
      // Clipper texture
      NiPointer<NiTexture> m_spClipperImage;

      NiTPointerList<NiPointer<NiDX92DBufferData>> m_kBuffersToUseAtDisplayFrame;

      // Shaders
      NiTPointerList<NiD3DShaderInterface*> m_kD3DShaders;
      NiD3DShaderLibraryVersion m_kShaderLibraryVersion;

      // Temporary members - used to speed up code
      __declspec(align(16)) D3DMATRIX m_kD3DMat;
      D3DMATRIX m_kD3DView;
      D3DMATRIX m_kD3DProj;
      D3DMATRIX m_kViewProj;
      D3DMATRIX m_kInvView;
      // Screen texture members
      NiPoint2* m_pkScreenTextureVerts;
      NiColorA* m_pkScreenTextureColors;
      NiPoint2* m_pkScreenTextureTexCoords;
      unsigned short m_usNumScreenTextureVerts;
      unsigned short* m_pusScreenTextureIndices;
      unsigned int m_uiNumScreenTextureIndices;

      // Creation parameters
      unsigned int m_uiCreationWidth;
      unsigned int m_uiCreationHeight;
      unsigned int m_uiCreationUseFlags;
      NiWindowRef m_kCreationWndDevice;
      NiWindowRef m_kCreationWndFocus;
      unsigned int m_uiCreationAdapter;
      DeviceDesc m_eCreationDesc;
      FrameBufferFormat m_eCreationFBFormat;
      DepthStencilFormat m_eCreationDSFormat;
      PresentationInterval m_eCreationPresentationInterval;
      SwapEffect m_eCreationSwapEffect;
      unsigned int m_uiCreationFBMode;
      unsigned int m_uiCreationBackBufferCount;
      unsigned int m_uiCreationRefreshRate;

      // Default shader
      NiPointer<NiD3DDefaultShader> m_spLegacyDefaultShader;
      NiPointer<NiMaterial> m_spLegacyDefaultShaderMaterial;

      // Reset notification functions
      NiTPrimitiveArray<RESETNOTIFYFUNC> m_kResetNotifyFuncs;
      NiTPrimitiveArray<void*> m_kResetNotifyFuncData;

      // LostDevice notification functions
      NiTPrimitiveArray<LOSTDEVICENOTIFYFUNC> m_kLostDeviceNotifyFuncs;
      NiTPrimitiveArray<void*> m_kLostDeviceNotifyFuncData;

      mutable NiTMap<D3DFORMAT, NiPixelFormat*> m_kDepthStencilFormats;

      // Cached camera data.
      NiFrustum m_kCachedFrustum;
      NiRect<float> m_kCachedPort;
  };

  static_assert(sizeof(NiDX9Renderer) == 0xB80, "NiDX9Rednerer has wrong size");
  
} // namespace CommonLib

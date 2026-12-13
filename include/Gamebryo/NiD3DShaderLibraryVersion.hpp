#pragma once
#include "Gamebryo/NiMemObject.hpp"


namespace CommonLib {

  class NiD3DShaderLibraryVersion : public NiMemObject
  {
    public:
      unsigned int m_uiSystemPixelShaderVersion;
      unsigned int m_uiMinPixelShaderVersion;
      unsigned int m_uiRequestedPixelShaderVersion;
      unsigned int m_uiSystemVertexShaderVersion;
      unsigned int m_uiMinVertexShaderVersion;
      unsigned int m_uiRequestedVertexShaderVersion;
      unsigned int m_uiSystemUserVersion;
      unsigned int m_uiMinUserVersion;
      unsigned int m_uiRequestedUserVersion;
      unsigned int m_uiPlatform;
  };

  static_assert(sizeof(NiD3DShaderLibraryVersion) == 0x28, "NiD3DShaderLibraryVersion has wrong size");
  
} // namespace CommonLib

#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b74a40
inline ResourceSource::ResourceSource()
    : m_eResource(ResourceTypes(-1)),
      m_iResourceAmount(0),
      m_uiPlotIndex(0),
      m_bPillaged(false) {}

} // namespace GameCore::Player

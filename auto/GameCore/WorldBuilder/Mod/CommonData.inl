#pragma once
#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
namespace GameCore::WorldBuilder::Mod {
inline inline void CommonData::SetDirty(bool bState) {
    m_bDirty = bState;
}
}
namespace GameCore::WorldBuilder::Mod {
inline CommonData::CommonData()
    : m_bDirty(false) {}
}

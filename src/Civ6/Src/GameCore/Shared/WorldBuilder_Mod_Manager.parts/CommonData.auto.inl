#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
namespace GameCore::WorldBuilder::Mod {
inline inline void CommonData::SetDirty(bool bState) {
    m_bDirty = bState;
}
}
namespace GameCore::WorldBuilder::Mod {
inline CommonData::CommonData()
    : m_bDirty(false) {}
}

#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
namespace GameCore::WorldBuilder::Mod {
inline WorldBuilderSettings::WorldBuilderSettings() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline void WorldBuilderSettings::SetID(const char* pszID) {
    SetString(m_szID, pszID);
}
}

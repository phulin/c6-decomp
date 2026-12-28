#pragma once
#include "GameCore/WorldBuilder/Mod/WorldBuilderSettings.hpp"
namespace GameCore::WorldBuilder::Mod {
inline WorldBuilderSettings::WorldBuilderSettings() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline void WorldBuilderSettings::SetID(const char* pszID) {
    SetString(m_szID, pszID);
}
}

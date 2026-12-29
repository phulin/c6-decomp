#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& MapSettings::GetID() const {
    return m_szID;
}
}
namespace GameCore::WorldBuilder::Mod {
inline MapSettings::MapSettings() = default;
}

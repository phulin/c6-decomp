#pragma once
#include "GameCore/WorldBuilder/Mod/MapSettings.hpp"
#include "Localization/String.hpp"
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& MapSettings::GetID() const {
    return m_szID;
}
}
namespace GameCore::WorldBuilder::Mod {
inline MapSettings::MapSettings() = default;
}

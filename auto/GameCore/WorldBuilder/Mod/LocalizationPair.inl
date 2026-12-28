#pragma once
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "Localization/String.hpp"
namespace GameCore::WorldBuilder::Mod {
inline LocalizationPair::LocalizationPair() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& LocalizationPair::GetID() const {
    return m_szID;
}
}

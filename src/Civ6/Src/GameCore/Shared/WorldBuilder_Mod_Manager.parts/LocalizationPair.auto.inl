#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
namespace GameCore::WorldBuilder::Mod {
inline LocalizationPair::LocalizationPair() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& LocalizationPair::GetID() const {
    return m_szID;
}
}

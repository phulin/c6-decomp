#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
namespace GameCore::WorldBuilder::Mod {
inline const GameCore::WorldBuilder::Mod::LocalizationStringTable & Manager::GetLocalizationStrings() const {
    return m_kLocalizationStrings;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const GameCore::WorldBuilder::Mod::MetaData & Manager::GetMetaData() const {
    return m_kMetaData;
}
}
namespace GameCore::WorldBuilder::Mod {
inline MetaData& Manager::EditMetaData() {
    return m_kMetaData;
}
}
namespace GameCore::WorldBuilder::Mod {
inline MapSettings& Manager::EditMapSettings() {
    return m_kMapSettings;
}
}

#pragma once
#include "GameCore/WorldBuilder/Mod/Manager.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationStringTable.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/Mod/MetaData.hpp"
#include "GameCore/WorldBuilder/Mod/MapSettings.hpp"
namespace GameCore::WorldBuilder::Mod {
inline const GameCore::WorldBuilder::Mod::LocalizationStringTable & Manager::GetLocalizationStrings() const {
    return m_kLocalizationStrings;
}
}
namespace GameCore::WorldBuilder::Mod {
inline void Manager::Uninitialize() {
    return;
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

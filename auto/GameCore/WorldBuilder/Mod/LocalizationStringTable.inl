#pragma once
#include "GameCore/WorldBuilder/Mod/LocalizationStringTable.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Mod/Manager.hpp"
#include "GameCore/WorldBuilder/Mod/MapSettings.hpp"
#include "GameCore/WorldBuilder/Mod/MetaData.hpp"
#include "GameCore/WorldBuilder/Mod/WorldBuilderSettings.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "Localization/String.hpp"
#include "String/Buffer.inl"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
namespace GameCore::WorldBuilder::Mod {
inline const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & LocalizationStringTable::GetLanguages() const {
    return m_kList;
}
}
namespace GameCore::WorldBuilder::Mod {
inline LocalizationStringTable::LocalizationStringTable() = default;
}

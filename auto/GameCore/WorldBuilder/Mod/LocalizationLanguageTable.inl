#pragma once
#include "GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationStringTable.hpp"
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
inline LocalizationLanguageTable::LocalizationLanguageTable() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& LocalizationLanguageTable::GetLocale() const {
    return m_szLocale;
}
}
namespace GameCore::WorldBuilder::Mod {
inline bool LocalizationLanguageTable::Add(const char* pszID, const char* pszString) {
    return m_kStrings.Add(pszID, pszString);
}
}

#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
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

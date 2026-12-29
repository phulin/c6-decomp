#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/LocalizationLanguageTable.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/LocalizationPair.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/LocalizationStringTable.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/WorldBuilderSettings.auto.inl"

namespace Platform {
int strcmp(const char*, const char*);
bool IsEmptyGUID(const ::Types::GUID&);
void CreateGUID(::Types::GUID&);
char* GUIDToString(char*, unsigned int, const ::Types::GUID&, bool);
}

namespace Localization {
String Lookup(const char*);
class Language {
public:
    const char* GetType() const;
};
const Language* GetCurrentLanguage();
}

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67340
static bool SetStringIfChanged(::String::BasicU8& kDest, const char* pszSource) {
    if (pszSource) {
        if (Platform::strcmp(kDest.c_str(), pszSource) != 0) {
            kDest = pszSource;
            return true;
        }
    } else if (kDest.GetLength() != 0) {
        kDest.Empty();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d67310
void CommonData::SetString(::String::BasicU8& kDest, const char* pszSource) {
    if (SetStringIfChanged(kDest, pszSource)) SetDirty(true);
}

} // namespace GameCore::WorldBuilder::Mod

namespace Platform {
void ClearGUID(::Types::GUID &);
}

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67460
void MetaData::Clear() {
    m_uiVersion = 1;
    Platform::ClearGUID(m_id);
    m_szType = "WorldBuilderMap";
    m_szTitle.Empty();
    m_szTeaser.Empty();
    m_szDescription.Empty();
    m_szAuthors.Empty();
    m_szSpecialThanks.Empty();
}

// Linux XP2 RVA 0x2d674c0
void MetaData::SetID(const ::Types::GUID& kGUID) {
    if (m_id != kGUID) {
        m_id = kGUID;
        SetDirty(true);
    }
}

// Linux XP2 RVA 0x2d67510
void MetaData::SetVersion(uint uiVersion) {
    if (m_uiVersion != uiVersion) {
        m_uiVersion = uiVersion;
        SetDirty(true);
    }
}

// Linux XP2 RVA 0x2d67530
void MetaData::SetType(const char* pszType) {
    SetString(m_szType, pszType);
}

// Linux XP2 RVA 0x2d67540
void MetaData::SetTitle(const char* pszTitle) {
    SetString(m_szTitle, pszTitle);
}

// Linux XP2 RVA 0x2d67550
void MetaData::SetTeaser(const char* pszTeaser) {
    SetString(m_szTeaser, pszTeaser);
}

// Linux XP2 RVA 0x2d67560
void MetaData::SetDescription(const char* pszDescription) {
    SetString(m_szDescription, pszDescription);
}

// Linux XP2 RVA 0x2d67570
void MetaData::SetAuthors(const char* pszAuthors) {
    SetString(m_szAuthors, pszAuthors);
}

// Linux XP2 RVA 0x2d67580
void MetaData::SetSpecialThanks(const char* pszSpecialThanks) {
    SetString(m_szSpecialThanks, pszSpecialThanks);
}

// Linux XP2 RVA 0x2d675f0
void MapSettings::SetID(const char* pszID) {
    SetString(m_szID, pszID);
}

// Linux XP2 RVA 0x2d67600
void MapSettings::SetName(const char* pszName) {
    SetString(m_szName, pszName);
}

// Linux XP2 RVA 0x2d67610
void MapSettings::SetDescription(const char* pszDescription) {
    SetString(m_szDescription, pszDescription);
}

// Linux XP2 RVA 0x2d67620
void MapSettings::Clear() {
    m_szID.Empty();
    m_szName.Empty();
    m_szDescription.Empty();
}

// Linux XP2 RVA 0x2d67680
bool LocalizationPair::SetID(const char* pszID) {
    return SetStringIfChanged(m_szID, pszID);
}

// Linux XP2 RVA 0x2d67690
bool LocalizationPair::SetString(const char* pszString) {
    return SetStringIfChanged(m_szString, pszString);
}

// Linux XP2 RVA 0x2d676a0
bool LocalizationPairs::Add(const char* pszID, const char* pszString) {
    const auto existing = Find(pszID);
    if (existing != m_kList.end()) return existing->SetString(pszString);
    if (pszID && *pszID) {
        m_kList.push_back(LocalizationPair());
    auto&& r_ = m_kList.back();
        r_.SetID(pszID);
        return r_.SetString(pszString);
    }
    return false;
}

// Linux XP2 RVA 0x2d67750
LocalizationPairs::List::iterator LocalizationPairs::Find(const char* pszID) {
    if (pszID && *pszID) {
        for (auto it = m_kList.begin(); it != m_kList.end(); ++it)
            if (Platform::strcmp(it->GetID().c_str(), pszID) == 0) return it;
    }
    return m_kList.end();
}

// Linux XP2 RVA 0x2d67930
bool LocalizationLanguageTable::SetLocale(const char* szLocale) {
    return SetStringIfChanged(m_szLocale, szLocale);
}

// Linux XP2 RVA 0x2d679a0
bool LocalizationStringTable::Add(const char* pszLocale, const char* pszID, const char* pszString) {
    const auto language = FindLocale(pszLocale);
    if (language != m_kList.end()) {
        if (language->Add(pszID, pszString)) {
            SetDirty(true);
            return true;
        }
    } else if (pszLocale && *pszLocale) {
        SetDirty(true);
        m_kList.push_back(LocalizationLanguageTable());
        m_kList.back().SetLocale(pszLocale);
        return m_kList.back().Add(pszID, pszString);
    }
    return false;
}

// Linux XP2 RVA 0x2d67a80
LocalizationStringTable::List::iterator LocalizationStringTable::FindLocale(const char* pszLocale) {
    if (pszLocale && *pszLocale) {
        for (auto it = m_kList.begin(); it != m_kList.end(); ++it)
            if (Platform::strcmp(it->GetLocale().c_str(), pszLocale) == 0) return it;
    }
    return m_kList.end();
}

// Linux XP2 RVA 0x2d67b50
void LocalizationStringTable::Clear() {
    m_kList.clear();
}

// Linux XP2 RVA 0x2d68180
LocalizationStringTable& Manager::EditLocalizationStrings() {
    return m_kLocalizationStrings;
}

// Linux XP2 RVA 0x2d67d30
void Manager::Initialize() {
    ::Types::GUID guid = WorldBuilder::Manager::GetInstance().GetID();
    if (Platform::IsEmptyGUID(guid)) Platform::CreateGUID(guid);
    m_kMetaData.SetID(guid);
    m_kMetaData.SetVersion(1);
    m_kMapSettings.SetID("MAP");
    m_kMapSettings.SetDirty(false);
    m_kWorldBuilderSettings.SetID("WORLDBUILDER");

    ::String::Buffer<64, ::String::ASCII> id;
    Platform::GUIDToString(id.GetBufferWriter(), id.GetBufferSize(), guid, false);

    ::String::Buffer<512, ::String::ASCII> key;
    key.Format("LOC_%s_MOD_TITLE", id.c_str());
    m_kMetaData.SetTitle(key.c_str());
    {
        auto text = Localization::Lookup("LOC_WORLDBUILDER_DEFAULT_MOD_TITLE");
        if (!text.IsEmpty()) m_kLocalizationStrings.Add(Localization::GetCurrentLanguage()->GetType(), key.c_str(), text.toUTF8());
    }

    key.Format("LOC_%s_MOD_DESCRIPTION", id.c_str());
    m_kMetaData.SetDescription(key.c_str());
    {
        auto text = Localization::Lookup("LOC_WORLDBUILDER_DEFAULT_MOD_DESCRIPTION");
        if (!text.IsEmpty()) m_kLocalizationStrings.Add(Localization::GetCurrentLanguage()->GetType(), key.c_str(), text.toUTF8());
    }

    key.Format("LOC_%s_MAP_NAME", id.c_str());
    m_kMapSettings.SetName(key.c_str());
    {
        auto text = Localization::Lookup("LOC_WORLDBUILDER_DEFAULT_MAP_NAME");
        if (!text.IsEmpty()) m_kLocalizationStrings.Add(Localization::GetCurrentLanguage()->GetType(), key.c_str(), text.toUTF8());
    }

    key.Format("LOC_%s_MAP_DESCRIPTION", id.c_str());
    m_kMapSettings.SetDescription(key.c_str());
    {
        auto text = Localization::Lookup("LOC_WORLDBUILDER_DEFAULT_MAP_DESCRIPTION");
        if (!text.IsEmpty()) m_kLocalizationStrings.Add(Localization::GetCurrentLanguage()->GetType(), key.c_str(), text.toUTF8());
    }
}

// Linux XP2 RVA 0x2d68190
Manager& Manager::GetInstance() {
    return WorldBuilder::Manager::GetInstance().GetModManager();
}

Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::Mod {
Manager::~Manager() = default;
}

namespace GameCore::WorldBuilder::Mod {

void Manager::Uninitialize() {
    return;
}

// Linux XP2 RVA 0x2d67390
MetaData::MetaData()
    : m_uiVersion(1) {
    Clear();
}

// Linux XP2 RVA 0x2d67940
bool LocalizationLanguageTable::Add(const char* pszID, const char* pszString) {
    return m_kStrings.Add(pszID, pszString);
}

// Linux XP2 RVA 0x2d67c90
void WorldBuilderSettings::SetID(const char* pszID) {
    SetString(m_szID, pszID);
}

// Linux XP2 RVA 0x2d68150
MetaData& Manager::EditMetaData() {
    return m_kMetaData;
}

// Linux XP2 RVA 0x2d68160
MapSettings& Manager::EditMapSettings() {
    return m_kMapSettings;
}

} // namespace GameCore::WorldBuilder::Mod

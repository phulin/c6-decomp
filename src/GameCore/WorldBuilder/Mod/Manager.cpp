#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"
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

// Linux XP2 RVA 0x2d681c0
CommonData::CommonData()
    : m_bDirty(false) {}

// Linux XP2 RVA 0x2d681b0
inline void CommonData::SetDirty(bool bState) {
    m_bDirty = bState;
}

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

// Linux XP2 RVA 0x2d69ac0
uint GameCore::WorldBuilder::Mod::MetaData::GetVersion() const {
    return m_uiVersion;
}

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67390
MetaData::MetaData()
    : m_uiVersion(1) {
    Clear();
}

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

// Linux XP2 RVA 0x2d69ab0
::Types::GUID MetaData::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2d69ad0
const ::String::BasicU8 & MetaData::GetTitle() const {
    return m_szTitle;
}

// Linux XP2 RVA 0x2d69ae0
const ::String::BasicU8 & MetaData::GetType() const {
    return m_szType;
}

// Linux XP2 RVA 0x2d69af0
const ::String::BasicU8 & MetaData::GetTeaser() const {
    return m_szTeaser;
}

// Linux XP2 RVA 0x2d69b00
const ::String::BasicU8 & MetaData::GetDescription() const {
    return m_szDescription;
}

// Linux XP2 RVA 0x2d69b10
const ::String::BasicU8 & MetaData::GetAuthors() const {
    return m_szAuthors;
}

// Linux XP2 RVA 0x2d69b20
const ::String::BasicU8 & MetaData::GetSpecialThanks() const {
    return m_szSpecialThanks;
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

// Linux XP2 RVA 0x2d67590
MapSettings::MapSettings() = default;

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

// Linux XP2 RVA 0x2d69b60
const ::String::BasicU8& MapSettings::GetID() const {
    return m_szID;
}

// Linux XP2 RVA 0x2d67650
LocalizationPair::LocalizationPair() = default;

// Linux XP2 RVA 0x2d465f0
const ::String::BasicU8& LocalizationPair::GetID() const {
    return m_szID;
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
        m_kList.back().SetID(pszID);
        m_kList.back().SetString(pszString);
        return true;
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

// Linux XP2 RVA 0x2d67910
LocalizationLanguageTable::LocalizationLanguageTable() = default;

// Linux XP2 RVA 0x2d465c0
const ::String::BasicU8& LocalizationLanguageTable::GetLocale() const {
    return m_szLocale;
}

// Linux XP2 RVA 0x2d67930
bool LocalizationLanguageTable::SetLocale(const char* szLocale) {
    return SetStringIfChanged(m_szLocale, szLocale);
}

// Linux XP2 RVA 0x2d67940
bool LocalizationLanguageTable::Add(const char* pszID, const char* pszString) {
    return m_kStrings.Add(pszID, pszString);
}

// Linux XP2 RVA 0x2d465b0
const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & LocalizationStringTable::GetLanguages() const {
    return m_kList;
}

// Linux XP2 RVA 0x2d67980
LocalizationStringTable::LocalizationStringTable() = default;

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

// Linux XP2 RVA 0x2d67c70
WorldBuilderSettings::WorldBuilderSettings() = default;

// Linux XP2 RVA 0x2d465a0
const GameCore::WorldBuilder::Mod::LocalizationStringTable & Manager::GetLocalizationStrings() const {
    return m_kLocalizationStrings;
}

// Linux XP2 RVA 0x2d68140
void Manager::Uninitialize() {
    return;
}

// Linux XP2 RVA 0x2d69ff0
const GameCore::WorldBuilder::Mod::MetaData & Manager::GetMetaData() const {
    return m_kMetaData;
}

// Linux XP2 RVA 0x2d67ca0
Manager::Manager() = default;

// Linux XP2 RVA 0x2d67d00
Manager::~Manager() = default;

// Linux XP2 RVA 0x2d68150
MetaData& Manager::EditMetaData() {
    return m_kMetaData;
}

// Linux XP2 RVA 0x2d68160
MapSettings& Manager::EditMapSettings() {
    return m_kMapSettings;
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

// Linux XP2 RVA 0x2d67c90
void WorldBuilderSettings::SetID(const char* pszID) {
    SetString(m_szID, pszID);
}

} // namespace GameCore::WorldBuilder::Mod

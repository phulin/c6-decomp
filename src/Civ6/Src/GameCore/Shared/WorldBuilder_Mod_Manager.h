#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::WorldBuilder::Mod {

class CommonData {
protected:
    bool m_bDirty;
    // XP2 declaration 0x2d67310
    void SetString(::String::BasicU8 & kDest, const char * pszSource);
public:
    // XP2 declaration 0x2d681c0
    CommonData();
    bool IsDirty() const;
    // XP2 declaration 0x2d681b0
    void SetDirty(bool bState);
};

} // namespace GameCore::WorldBuilder::Mod

#include "CivTech/Libs/Types/Types_GUID.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Mod {

class MetaData : public GameCore::WorldBuilder::Mod::CommonData {
    ::Types::GUID m_id;
    uint m_uiVersion;
    ::String::BasicU8 m_szType;
    ::String::BasicU8 m_szTitle;
    ::String::BasicU8 m_szTeaser;
    ::String::BasicU8 m_szDescription;
    ::String::BasicU8 m_szAuthors;
    ::String::BasicU8 m_szSpecialThanks;
public:
    // XP2 declaration 0x2d67390
    MetaData();
    // XP2 declaration 0x2d69ab0
    ::Types::GUID GetID() const;
    // XP2 declaration 0x2d674c0
    void SetID(const ::Types::GUID & kGUID);
    // XP2 declaration 0x2d69ac0
    uint GetVersion() const;
    // XP2 declaration 0x2d67510
    void SetVersion(uint uiVersion);
    // XP2 declaration 0x2d69ae0
    const ::String::BasicU8 & GetType() const;
    // XP2 declaration 0x2d67530
    void SetType(const char * pszType);
    // XP2 declaration 0x2d69ad0
    const ::String::BasicU8 & GetTitle() const;
    // XP2 declaration 0x2d67540
    void SetTitle(const char * pszTitle);
    // XP2 declaration 0x2d69af0
    const ::String::BasicU8 & GetTeaser() const;
    // XP2 declaration 0x2d67550
    void SetTeaser(const char * pszTeaser);
    // XP2 declaration 0x2d69b00
    const ::String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d67560
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d69b10
    const ::String::BasicU8 & GetAuthors() const;
    // XP2 declaration 0x2d67570
    void SetAuthors(const char * pszAuthors);
    // XP2 declaration 0x2d69b20
    const ::String::BasicU8 & GetSpecialThanks() const;
    // XP2 declaration 0x2d67580
    void SetSpecialThanks(const char * pszSpecialThanks);
    // XP2 declaration 0x2d67460
    void Clear();
};

class MapSettings : public GameCore::WorldBuilder::Mod::CommonData {
    ::String::BasicU8 m_szID;
    ::String::BasicU8 m_szName;
    ::String::BasicU8 m_szDescription;
public:
    // XP2 declaration 0x2d67590
    MapSettings();
    // XP2 declaration 0x2d69b60
    const ::String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d675f0
    void SetID(const char * pszID);
    // XP2 declaration 0x2d69b40
    const ::String::BasicU8 & GetName() const;
    // XP2 declaration 0x2d67600
    void SetName(const char * pszName);
    // XP2 declaration 0x2d69b50
    const ::String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d67610
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d67620
    void Clear();
};

class WorldBuilderSettings : public GameCore::WorldBuilder::Mod::CommonData {
    ::String::BasicU8 m_szID;
public:
    // XP2 declaration 0x2d67c70
    WorldBuilderSettings();
    // XP2 declaration 0x2d69b30
    const ::String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d67c90
    void SetID(const char * pszID);
};

class LocalizationPair {
    ::String::BasicU8 m_szID;
    ::String::BasicU8 m_szString;
public:
    // XP2 declaration 0x2d67650
    LocalizationPair();
    // XP2 declaration 0x2d465f0
    const ::String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d67680
    bool SetID(const char * pszID);
    // XP2 declaration 0x2d46600
    const ::String::BasicU8 & GetString() const;
    // XP2 declaration 0x2d67690
    bool SetString(const char * pszString);
};

} // namespace GameCore::WorldBuilder::Mod

namespace GameCore::WorldBuilder::Mod { class LocalizationPair; }

namespace GameCore::WorldBuilder::Mod {

class LocalizationPairs {
    using List = std::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >;
    GameCore::WorldBuilder::Mod::LocalizationPairs::List m_kList;
public:
    // XP2 declaration 0x2d676a0
    bool Add(const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67840
    bool Remove(const char * pszID);
    // XP2 declaration 0x2d677c0
    bool SetByIndex(int iIndex, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d465e0
    const GameCore::WorldBuilder::Mod::LocalizationPairs::List & GetList() const;
    // XP2 declaration 0x2d67870
    void Clear();
    // XP2 declaration 0x2d67880
    const char * Find(const char * pszID) const;
private:
    // XP2 declaration 0x2d67750
    std::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator Find(const char * pszID);
};

class LocalizationLanguageTable {
    ::String::BasicU8 m_szLocale;
    GameCore::WorldBuilder::Mod::LocalizationPairs m_kStrings;
public:
    // XP2 declaration 0x2d67910
    LocalizationLanguageTable();
    // XP2 declaration 0x2d465c0
    const ::String::BasicU8 & GetLocale() const;
    // XP2 declaration 0x2d67930
    bool SetLocale(const char * szLocale);
    // XP2 declaration 0x2d465d0
    const GameCore::WorldBuilder::Mod::LocalizationPairs & GetStrings() const;
    // XP2 declaration 0x2d67940
    bool Add(const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67950
    bool SetByIndex(int iIndex, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67960
    bool Remove(const char * pszID);
    // XP2 declaration 0x2d67970
    const char * Find(const char * pszID) const;
};

} // namespace GameCore::WorldBuilder::Mod

namespace GameCore::WorldBuilder::Mod { class LocalizationLanguageTable; }

namespace GameCore::WorldBuilder::Mod {

class LocalizationStringTable : public GameCore::WorldBuilder::Mod::CommonData {
    using List = std::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >;
    GameCore::WorldBuilder::Mod::LocalizationStringTable::List m_kList;
public:
    // XP2 declaration 0x2d67980
    LocalizationStringTable();
    // XP2 declaration 0x2d679a0
    bool Add(const char * pszLocale, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67b00
    bool Remove(const char * pszLocale, const char * pszID);
    // XP2 declaration 0x2d67b50
    void Clear();
    // XP2 declaration 0x2d67b60
    const char * Find(const char * pszLocale, const char * pszID) const;
    // XP2 declaration 0x2d67ba0
    std::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator FindLocale(const char * pszLocale) const;
    // XP2 declaration 0x2d67c20
    bool SetByIndex(int iIndex, const char * pszLocale, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d465b0
    const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & GetLanguages() const;
private:
    // XP2 declaration 0x2d67a80
    std::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator FindLocale(const char * pszLocale);
};

class Manager {
    GameCore::WorldBuilder::Mod::MetaData m_kMetaData;
    GameCore::WorldBuilder::Mod::MapSettings m_kMapSettings;
    GameCore::WorldBuilder::Mod::WorldBuilderSettings m_kWorldBuilderSettings;
    GameCore::WorldBuilder::Mod::LocalizationStringTable m_kLocalizationStrings;
public:
    // XP2 declaration 0x2d67ca0
    Manager();
    // XP2 declaration 0x2d67d00
    ~Manager();
    // XP2 declaration 0x2d67d30
    void Initialize();
    // XP2 declaration 0x2d68140
    void Uninitialize();
    // XP2 declaration 0x2d69ff0
    const GameCore::WorldBuilder::Mod::MetaData & GetMetaData() const;
    // XP2 declaration 0x2d68150
    GameCore::WorldBuilder::Mod::MetaData & EditMetaData();
    // XP2 declaration 0x2d6a000
    const GameCore::WorldBuilder::Mod::MapSettings & GetMapSettings() const;
    // XP2 declaration 0x2d68160
    GameCore::WorldBuilder::Mod::MapSettings & EditMapSettings();
    // XP2 declaration 0x2d6a010
    const GameCore::WorldBuilder::Mod::WorldBuilderSettings & GetWorldBuilderSettings() const;
    // XP2 declaration 0x2d68170
    GameCore::WorldBuilder::Mod::WorldBuilderSettings & EditWorldBuilderSettings();
    // XP2 declaration 0x2d465a0
    const GameCore::WorldBuilder::Mod::LocalizationStringTable & GetLocalizationStrings() const;
    // XP2 declaration 0x2d68180
    GameCore::WorldBuilder::Mod::LocalizationStringTable & EditLocalizationStrings();
    // XP2 declaration 0x2d68190
    static GameCore::WorldBuilder::Mod::Manager & GetInstance();
private:
    Manager(const GameCore::WorldBuilder::Mod::Manager &);
    GameCore::WorldBuilder::Mod::Manager & operator=(const GameCore::WorldBuilder::Mod::Manager &);
};

inline void CommonData::SetDirty(bool bState) {
    m_bDirty = bState;
}
}
namespace GameCore::WorldBuilder::Mod {
inline CommonData::CommonData()
    : m_bDirty(false) {}
}

#include "Reconstruction/inc/Localization/String.hpp"
inline uint GameCore::WorldBuilder::Mod::MetaData::GetVersion() const {
    return m_uiVersion;
}
namespace GameCore::WorldBuilder::Mod {
inline ::Types::GUID MetaData::GetID() const {
    return m_id;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetTitle() const {
    return m_szTitle;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetType() const {
    return m_szType;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetTeaser() const {
    return m_szTeaser;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetDescription() const {
    return m_szDescription;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetAuthors() const {
    return m_szAuthors;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetSpecialThanks() const {
    return m_szSpecialThanks;
}
}

namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& MapSettings::GetID() const {
    return m_szID;
}
}
namespace GameCore::WorldBuilder::Mod {
inline MapSettings::MapSettings() = default;
}

namespace GameCore::WorldBuilder::Mod {
inline WorldBuilderSettings::WorldBuilderSettings() = default;
}

namespace GameCore::WorldBuilder::Mod {
inline LocalizationPair::LocalizationPair() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& LocalizationPair::GetID() const {
    return m_szID;
}
}

namespace GameCore::WorldBuilder::Mod {
inline LocalizationLanguageTable::LocalizationLanguageTable() = default;
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8& LocalizationLanguageTable::GetLocale() const {
    return m_szLocale;
}
}

namespace GameCore::WorldBuilder::Mod {
inline const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & LocalizationStringTable::GetLanguages() const {
    return m_kList;
}
}
namespace GameCore::WorldBuilder::Mod {
inline LocalizationStringTable::LocalizationStringTable() = default;
}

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

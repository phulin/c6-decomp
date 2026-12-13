#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::CommonData
namespace GameCore::WorldBuilder::Mod {
class CommonData {
protected:
    bool m_bDirty;  // offset 0x0
    // XP2 declaration 0x2d67310
    void SetString(String::BasicU8 & kDest, const char * pszSource);
public:
    // XP2 declaration 0x2d681c0
    CommonData();
    // No separate body
    bool IsDirty() const;
    // XP2 declaration 0x2d681b0
    void SetDirty(bool bState);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationLanguageTable
namespace GameCore::WorldBuilder::Mod {
class LocalizationLanguageTable {
public:
    // XP2 declaration 0x2d68300
    ~LocalizationLanguageTable();
    // XP2 declaration 0x2d68550
    LocalizationLanguageTable(GameCore::WorldBuilder::Mod::LocalizationLanguageTable &&);
private:
    String::BasicU8 m_szLocale;  // offset 0x0
    GameCore::WorldBuilder::Mod::LocalizationPairs m_kStrings;  // offset 0x8
public:
    // XP2 declaration 0x2d67910
    LocalizationLanguageTable();
    // XP2 declaration 0x2d465c0
    const String::BasicU8 & GetLocale() const;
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
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationPair
namespace GameCore::WorldBuilder::Mod {
class LocalizationPair {
public:
    // XP2 declaration 0x2d68230
    ~LocalizationPair();
    // XP2 declaration 0x2d68510
    LocalizationPair(GameCore::WorldBuilder::Mod::LocalizationPair &&);
private:
    String::BasicU8 m_szID;  // offset 0x0
    String::BasicU8 m_szString;  // offset 0x8
public:
    // XP2 declaration 0x2d67650
    LocalizationPair();
    // XP2 declaration 0x2d465f0
    const String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d67680
    bool SetID(const char * pszID);
    // XP2 declaration 0x2d46600
    const String::BasicU8 & GetString() const;
    // XP2 declaration 0x2d67690
    bool SetString(const char * pszString);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationPairs
namespace GameCore::WorldBuilder::Mod {
class LocalizationPairs {
public:
    // XP2 declaration 0x2d68290
    LocalizationPairs();
    // XP2 declaration 0x2d68400
    ~LocalizationPairs();
    // XP2 declaration 0x2d68580
    LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs &&);
private:
    using List = std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >;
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
    std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator Find(const char * pszID);
    GameCore::WorldBuilder::Mod::LocalizationPairs::List m_kList;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::LocalizationStringTable
namespace GameCore::WorldBuilder::Mod {
class LocalizationStringTable : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d683a0
    ~LocalizationStringTable();
private:
    using List = std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >;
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
    std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator FindLocale(const char * pszLocale) const;
    // XP2 declaration 0x2d67c20
    bool SetByIndex(int iIndex, const char * pszLocale, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d465b0
    const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & GetLanguages() const;
private:
    // XP2 declaration 0x2d67a80
    std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator FindLocale(const char * pszLocale);
    GameCore::WorldBuilder::Mod::LocalizationStringTable::List m_kList;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::Manager
namespace GameCore::WorldBuilder::Mod {
class Manager {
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
    // No separate body
    Manager(const GameCore::WorldBuilder::Mod::Manager &);
    // No separate body
    GameCore::WorldBuilder::Mod::Manager & operator=(const GameCore::WorldBuilder::Mod::Manager &);
    GameCore::WorldBuilder::Mod::MetaData m_kMetaData;  // offset 0x0
    GameCore::WorldBuilder::Mod::MapSettings m_kMapSettings;  // offset 0x48
    GameCore::WorldBuilder::Mod::WorldBuilderSettings m_kWorldBuilderSettings;  // offset 0x68
    GameCore::WorldBuilder::Mod::LocalizationStringTable m_kLocalizationStrings;  // offset 0x78
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::MapSettings
namespace GameCore::WorldBuilder::Mod {
class MapSettings : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d68330
    ~MapSettings();
private:
    String::BasicU8 m_szID;  // offset 0x8
    String::BasicU8 m_szName;  // offset 0x10
    String::BasicU8 m_szDescription;  // offset 0x18
public:
    // XP2 declaration 0x2d67590
    MapSettings();
    // XP2 declaration 0x2d69b60
    const String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d675f0
    void SetID(const char * pszID);
    // XP2 declaration 0x2d69b40
    const String::BasicU8 & GetName() const;
    // XP2 declaration 0x2d67600
    void SetName(const char * pszName);
    // XP2 declaration 0x2d69b50
    const String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d67610
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d67620
    void Clear();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::MetaData
namespace GameCore::WorldBuilder::Mod {
class MetaData : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d68360
    ~MetaData();
private:
    Types::GUID m_id;  // offset 0x4
    uint m_uiVersion;  // offset 0x14
    String::BasicU8 m_szType;  // offset 0x18
    String::BasicU8 m_szTitle;  // offset 0x20
    String::BasicU8 m_szTeaser;  // offset 0x28
    String::BasicU8 m_szDescription;  // offset 0x30
    String::BasicU8 m_szAuthors;  // offset 0x38
    String::BasicU8 m_szSpecialThanks;  // offset 0x40
public:
    // XP2 declaration 0x2d67390
    MetaData();
    // XP2 declaration 0x2d69ab0
    Types::GUID GetID() const;
    // XP2 declaration 0x2d674c0
    void SetID(const Types::GUID & kGUID);
    // XP2 declaration 0x2d69ac0
    uint GetVersion() const;
    // XP2 declaration 0x2d67510
    void SetVersion(uint uiVersion);
    // XP2 declaration 0x2d69ae0
    const String::BasicU8 & GetType() const;
    // XP2 declaration 0x2d67530
    void SetType(const char * pszType);
    // XP2 declaration 0x2d69ad0
    const String::BasicU8 & GetTitle() const;
    // XP2 declaration 0x2d67540
    void SetTitle(const char * pszTitle);
    // XP2 declaration 0x2d69af0
    const String::BasicU8 & GetTeaser() const;
    // XP2 declaration 0x2d67550
    void SetTeaser(const char * pszTeaser);
    // XP2 declaration 0x2d69b00
    const String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d67560
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d69b10
    const String::BasicU8 & GetAuthors() const;
    // XP2 declaration 0x2d67570
    void SetAuthors(const char * pszAuthors);
    // XP2 declaration 0x2d69b20
    const String::BasicU8 & GetSpecialThanks() const;
    // XP2 declaration 0x2d67580
    void SetSpecialThanks(const char * pszSpecialThanks);
    // XP2 declaration 0x2d67460
    void Clear();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Mod::WorldBuilderSettings
namespace GameCore::WorldBuilder::Mod {
class WorldBuilderSettings : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d68320
    ~WorldBuilderSettings();
private:
    String::BasicU8 m_szID;  // offset 0x8
public:
    // XP2 declaration 0x2d67c70
    WorldBuilderSettings();
    // XP2 declaration 0x2d69b30
    const String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d67c90
    void SetID(const char * pszID);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Configuration::Map::Instance
namespace GameCore::Configuration::Map {
class Instance {
public:
    // XP2 declaration 0x28ea2c0  stock configuration
    Instance();
    // XP2 declaration 0x28ea300  stock configuration
    void Initialize(Data::TypedVariantMap & kParent);
    // XP2 declaration 0x28ea2d0  stock configuration
    void Reset();
    // XP2 declaration 0x28ea3e0
    bool IsRandomMapScript() const;
    // XP2 declaration 0x28ea400  stock configuration
    bool HasScript() const;
    // XP2 declaration 0x28ea460
    bool GetScript(char16 * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea510  stock configuration
    bool GetScript(wchar * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea600
    bool GetScript(char * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea6e0
    void SetScript(const char * pszBuffer);
    // XP2 declaration 0x28ea6c0
    void SetScript(const char16 * pszBuffer);
    // XP2 declaration 0x28ea700
    bool GetMapImportFilename(char * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea7c0
    void SetMapImportFilename(const char16 * pszBuffer);
    // XP2 declaration 0x28ea7e0  stock configuration
    bool GetMapWorldWrap() const;
    // XP2 declaration 0x28ea800
    void SetMapWorldWrap(const bool bNewValue);
    // XP2 declaration 0x28ea820
    bool IsRandomMapSize() const;
    // XP2 declaration 0x28ea840  stock configuration
    bool IsWorldBuilder() const;
    // XP2 declaration 0x28ea9b0  stock configuration
    void SetWorldBuilder(bool bState);
    // XP2 declaration 0x28ea9d0  stock configuration
    GameCore::MapSizeTypes GetMapSize() const;
    // XP2 declaration 0x28ea9f0
    void SetMapSize(GameCore::MapSizeTypes eMapSize);
    // XP2 declaration 0x28eaa10  stock configuration
    uint GetRandomSeed() const;
    // XP2 declaration 0x2973e40  stock configuration
    const Data::TypedVariantMap & GetValues() const;
    // No separate body
    Data::TypedVariantMap & EditValues() const;
protected:
    // XP2 declaration 0x28ea3c0  stock configuration
    void BindEntries();
    Data::TypedVariantMap * m_pkParent;  // offset 0x0
    Data::TypedVariantMap * m_pkVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x28e5630
// DWARF Configuration_Game.cpp:530; GameCore::Configuration::Game::GetInstance()
const GameCore::Configuration::Game::Instance & GameCore::Configuration::Game::GetInstance();
// XP2 declaration 0x28eaa30
// DWARF Configuration_Map.cpp:263; GameCore::Configuration::Map::GetInstance()
const GameCore::Configuration::Map::Instance & GameCore::Configuration::Map::GetInstance();
#endif // XP2 scaffold: outside stock declarations

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Configuration::Map {

class Instance {
protected:
    ::Data::TypedVariantMap * m_pkParent;
    ::Data::TypedVariantMap * m_pkVariants;
public:
    // XP2 declaration 0x28ea2c0
    Instance();
    // XP2 declaration 0x28ea300
    void Initialize(::Data::TypedVariantMap & kParent);
    // XP2 declaration 0x28ea2d0
    void Reset();
    // XP2 declaration 0x28ea3e0
    bool IsRandomMapScript() const;
    // XP2 declaration 0x28ea400
    bool HasScript() const;
    // XP2 declaration 0x28ea460
    bool GetScript(char16 * pszBuffer, uint uiBufferLength) const;
    // XP2 declaration 0x28ea510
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
    // XP2 declaration 0x28ea7e0
    bool GetMapWorldWrap() const;
    // XP2 declaration 0x28ea800
    void SetMapWorldWrap(const bool bNewValue);
    // XP2 declaration 0x28ea820
    bool IsRandomMapSize() const;
    // XP2 declaration 0x28ea840
    bool IsWorldBuilder() const;
    // XP2 declaration 0x28ea9b0
    void SetWorldBuilder(bool bState);
    // XP2 declaration 0x28ea9d0
    GameCore::MapSizeTypes GetMapSize() const;
    // XP2 declaration 0x28ea9f0
    void SetMapSize(GameCore::MapSizeTypes eMapSize);
    // XP2 declaration 0x28eaa10
    uint GetRandomSeed() const;
    // XP2 declaration 0x2973e40
    const ::Data::TypedVariantMap & GetValues() const;
    ::Data::TypedVariantMap & EditValues() const;
protected:
    // XP2 declaration 0x28ea3c0
    void BindEntries();
};

} // namespace GameCore::Configuration::Map

#include "CivTech/Libs/DataVariant/Data_Variant.h"
namespace GameCore::Configuration::Map {
inline const Data::TypedVariantMap& Instance::GetValues() const {
    return *m_pkVariants;
}
}

namespace GameCore::Configuration::Map { class Instance; }

namespace GameCore::Configuration::Map {

// XP2 declaration 0x28eaa40
GameCore::Configuration::Map::Instance & EditInstance();
// XP2 declaration 0x28eaa30
const GameCore::Configuration::Map::Instance & GetInstance();

} // namespace GameCore::Configuration::Map

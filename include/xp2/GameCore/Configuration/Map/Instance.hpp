#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Configuration::Map {

class Instance {
public:
    // XP2 declaration 0x28ea3e0
    bool IsRandomMapScript() const;
    // XP2 declaration 0x28ea460
    // DWARF: bool GetScript(char16 * pszBuffer, uint uiBufferLength) const;
    bool GetScript(xp2::Type<"char16"> * pszBuffer, unsigned int uiBufferLength) const;
    // XP2 declaration 0x28ea600
    bool GetScript(char * pszBuffer, unsigned int uiBufferLength) const;
    // XP2 declaration 0x28ea6c0
    // DWARF: void SetScript(const char16 * pszBuffer);
    void SetScript(const xp2::Type<"char16"> * pszBuffer);
    // XP2 declaration 0x28ea700
    bool GetMapImportFilename(char * pszBuffer, unsigned int uiBufferLength) const;
    // XP2 declaration 0x28ea7c0
    // DWARF: void SetMapImportFilename(const char16 * pszBuffer);
    void SetMapImportFilename(const xp2::Type<"char16"> * pszBuffer);
    // XP2 declaration 0x28ea820
    bool IsRandomMapSize() const;
private:
    xp2::Type<"Data::TypedVariantMap"> * m_pkParent;  // 0x0
    xp2::Type<"Data::TypedVariantMap"> * m_pkVariants;  // 0x8
};

} // namespace xp2::GameCore::Configuration::Map

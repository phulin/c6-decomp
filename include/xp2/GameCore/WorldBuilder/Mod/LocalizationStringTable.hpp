#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Mod/CommonData.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class LocalizationStringTable : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d465b0
    // DWARF: const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & GetLanguages() const;
    const xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationStringTable::List"> & GetLanguages() const;
    // XP2 declaration 0x2d67980
    LocalizationStringTable();
    // XP2 declaration 0x2d679a0
    bool Add(const char * pszLocale, const char * pszID, const char * pszString);
private:
    // XP2 declaration 0x2d67a80
    // DWARF: std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator FindLocale(const char * pszLocale);
    xp2::Type<"std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::iterator"> FindLocale(const char * pszLocale);
public:
    // XP2 declaration 0x2d67b00
    bool Remove(const char * pszLocale, const char * pszID);
    // XP2 declaration 0x2d67b50
    void Clear();
    // XP2 declaration 0x2d67b60
    const char * Find(const char * pszLocale, const char * pszID) const;
    // XP2 declaration 0x2d67ba0
    // DWARF: std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator FindLocale(const char * pszLocale) const;
    xp2::Type<"std::__1::list<GameCore::WorldBuilder::Mod::LocalizationLanguageTable, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationLanguageTable> >::const_iterator"> FindLocale(const char * pszLocale) const;
    // XP2 declaration 0x2d67c20
    bool SetByIndex(int iIndex, const char * pszLocale, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d683a0
    ~LocalizationStringTable();
private:
    xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationStringTable::List"> m_kList;  // 0x8
};

} // namespace xp2::GameCore::WorldBuilder::Mod

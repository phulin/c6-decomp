#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Mod { class LocalizationLanguageTable; }

#include "GameCore/WorldBuilder/Mod/CommonData.hpp"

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

} // namespace GameCore::WorldBuilder::Mod

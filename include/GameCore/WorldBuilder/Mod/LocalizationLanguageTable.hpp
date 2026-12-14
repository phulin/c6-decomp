#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationPairs.hpp"

namespace GameCore::WorldBuilder::Mod {

class LocalizationLanguageTable {
public:
    // XP2 declaration 0x2d465c0
    const String::BasicU8 & GetLocale() const;
    // XP2 declaration 0x2d465d0
    const GameCore::WorldBuilder::Mod::LocalizationPairs & GetStrings() const;
    // XP2 declaration 0x2d67910
    LocalizationLanguageTable();
    // XP2 declaration 0x2d67930
    bool SetLocale(const char * szLocale);
    // XP2 declaration 0x2d67940
    bool Add(const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67950
    bool SetByIndex(int iIndex, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67960
    bool Remove(const char * pszID);
    // XP2 declaration 0x2d67970
    const char * Find(const char * pszID) const;
    // XP2 declaration 0x2d68300
    ~LocalizationLanguageTable();
    // XP2 declaration 0x2d68550
    LocalizationLanguageTable(GameCore::WorldBuilder::Mod::LocalizationLanguageTable &&);
private:
    String::BasicU8 m_szLocale;  // 0x0
    GameCore::WorldBuilder::Mod::LocalizationPairs m_kStrings;  // 0x8
};

} // namespace GameCore::WorldBuilder::Mod

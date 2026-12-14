#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class LocalizationPairs {
public:
    // XP2 declaration 0x2d465e0
    // DWARF: const GameCore::WorldBuilder::Mod::LocalizationPairs::List & GetList() const;
    const xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationPairs::List"> & GetList() const;
    // XP2 declaration 0x2d676a0
    bool Add(const char * pszID, const char * pszString);
private:
    // XP2 declaration 0x2d67750
    // DWARF: std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator Find(const char * pszID);
    xp2::Type<"std::__1::list<GameCore::WorldBuilder::Mod::LocalizationPair, std::__1::allocator<GameCore::WorldBuilder::Mod::LocalizationPair> >::iterator"> Find(const char * pszID);
public:
    // XP2 declaration 0x2d677c0
    bool SetByIndex(int iIndex, const char * pszID, const char * pszString);
    // XP2 declaration 0x2d67840
    bool Remove(const char * pszID);
    // XP2 declaration 0x2d67870
    void Clear();
    // XP2 declaration 0x2d67880
    const char * Find(const char * pszID) const;
    // XP2 declaration 0x2d68290
    LocalizationPairs();
    // XP2 declaration 0x2d68400
    ~LocalizationPairs();
    // XP2 declaration 0x2d68580
    LocalizationPairs(GameCore::WorldBuilder::Mod::LocalizationPairs &&);
private:
    xp2::Type<"GameCore::WorldBuilder::Mod::LocalizationPairs::List"> m_kList;  // 0x0
};

} // namespace xp2::GameCore::WorldBuilder::Mod

#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class LocalizationPair {
public:
    // XP2 declaration 0x2d465f0
    const String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d46600
    const String::BasicU8 & GetString() const;
    // XP2 declaration 0x2d67650
    LocalizationPair();
    // XP2 declaration 0x2d67680
    bool SetID(const char * pszID);
    // XP2 declaration 0x2d67690
    bool SetString(const char * pszString);
    // XP2 declaration 0x2d68230
    ~LocalizationPair();
    // XP2 declaration 0x2d68510
    LocalizationPair(GameCore::WorldBuilder::Mod::LocalizationPair &&);
private:
    String::BasicU8 m_szID;  // 0x0
    String::BasicU8 m_szString;  // 0x8
};

} // namespace xp2::GameCore::WorldBuilder::Mod

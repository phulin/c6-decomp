#pragma once

#include "Libraries.hpp"

#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"

namespace GameCore::WorldBuilder::Mod {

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

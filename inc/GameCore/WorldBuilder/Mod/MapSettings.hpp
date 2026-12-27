#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"

namespace GameCore::WorldBuilder::Mod {

class MapSettings : public GameCore::WorldBuilder::Mod::CommonData {
    ::String::BasicU8 m_szID;
    ::String::BasicU8 m_szName;
    ::String::BasicU8 m_szDescription;
public:
    // XP2 declaration 0x2d67590
    MapSettings();
    // XP2 declaration 0x2d69b60
    const ::String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d675f0
    void SetID(const char * pszID);
    // XP2 declaration 0x2d69b40
    const ::String::BasicU8 & GetName() const;
    // XP2 declaration 0x2d67600
    void SetName(const char * pszName);
    // XP2 declaration 0x2d69b50
    const ::String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d67610
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d67620
    void Clear();
};

} // namespace GameCore::WorldBuilder::Mod

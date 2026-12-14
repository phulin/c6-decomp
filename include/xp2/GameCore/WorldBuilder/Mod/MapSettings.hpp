#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Mod/CommonData.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class MapSettings : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d67590
    MapSettings();
    // XP2 declaration 0x2d675f0
    void SetID(const char * pszID);
    // XP2 declaration 0x2d67600
    void SetName(const char * pszName);
    // XP2 declaration 0x2d67610
    void SetDescription(const char * pszDescription);
    // XP2 declaration 0x2d67620
    void Clear();
    // XP2 declaration 0x2d68330
    ~MapSettings();
    // XP2 declaration 0x2d69b40
    const String::BasicU8 & GetName() const;
    // XP2 declaration 0x2d69b50
    const String::BasicU8 & GetDescription() const;
    // XP2 declaration 0x2d69b60
    const String::BasicU8 & GetID() const;
private:
    String::BasicU8 m_szID;  // 0x8
    String::BasicU8 m_szName;  // 0x10
    String::BasicU8 m_szDescription;  // 0x18
};

} // namespace xp2::GameCore::WorldBuilder::Mod

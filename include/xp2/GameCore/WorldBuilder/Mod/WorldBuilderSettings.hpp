#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Mod/CommonData.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

class WorldBuilderSettings : public GameCore::WorldBuilder::Mod::CommonData {
public:
    // XP2 declaration 0x2d67c70
    WorldBuilderSettings();
    // XP2 declaration 0x2d67c90
    void SetID(const char * pszID);
    // XP2 declaration 0x2d68320
    ~WorldBuilderSettings();
    // XP2 declaration 0x2d69b30
    const String::BasicU8 & GetID() const;
private:
    String::BasicU8 m_szID;  // 0x8
};

} // namespace xp2::GameCore::WorldBuilder::Mod

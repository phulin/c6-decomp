#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Mod/CommonData.hpp"

namespace GameCore::WorldBuilder::Mod {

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

} // namespace GameCore::WorldBuilder::Mod

#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"

namespace GameCore::WorldBuilder::Mod {

class WorldBuilderSettings : public GameCore::WorldBuilder::Mod::CommonData {
    ::String::BasicU8 m_szID;
public:
    // XP2 declaration 0x2d67c70
    WorldBuilderSettings();
    // XP2 declaration 0x2d69b30
    const ::String::BasicU8 & GetID() const;
    // XP2 declaration 0x2d67c90
    void SetID(const char * pszID);
};

} // namespace GameCore::WorldBuilder::Mod

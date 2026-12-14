#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Component/IInstance.hpp"

namespace xp2::GameCore::Map::Territory {

class Builder : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x2d1a280
    static const GameCore::Map::Territory::Builder & Get();
    // XP2 declaration 0x2d1a2e0
    static GameCore::Map::Territory::Builder & Edit();
    // XP2 declaration 0x2d1a340
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1a3b0
    static GameCore::Map::Territory::Builder * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a4c0
    virtual ~Builder();
private:
    unsigned int ms_uiComponentIndex;
    GameCore::Map::Territory::Instance * m_pkBuildTerritory;  // 0x18
    GameCore::Pathfinder::Instance * m_pkTerritoryFinder;  // 0x20
    xp2::Type<"GameCore::Message::Handle"> m_MapGenerationCompleteSignal;  // 0x28
};

} // namespace xp2::GameCore::Map::Territory

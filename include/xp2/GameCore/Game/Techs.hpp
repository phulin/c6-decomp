#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class Techs : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x276a2e0
    const GameCore::Game::TechList & GetActiveTechs() const;
    // XP2 declaration 0x2a2c840
    // XP2 declaration 0x2a2c890
    virtual ~Techs();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Techs>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::TechNode, eastl::allocator>, GameCore::Game::Techs>"> m_vTechNodes;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::TechTypes, eastl::allocator>, GameCore::Game::Techs>"> m_vActiveTechs;  // 0xe0
    GameCore::Game::TechList m_vEmptyPrereqList;  // 0x110
};

} // namespace xp2::GameCore::Game

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class Archaeology : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x29614c0
    // XP2 declaration 0x2961520
    virtual ~Archaeology();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Archaeology>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>, GameCore::Game::Archaeology>"> m_vkArchaeologyList;  // 0xb0
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Archaeology>"> m_bLandSitesGenerated;  // 0xe0
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Archaeology>"> m_bSeaSitesGenerated;  // 0xf8
    GameCore::Game::TempArchaeologicalMap m_kTempMap;  // 0x110
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_aPlayerCounts;  // 0x140
};

} // namespace xp2::GameCore::Game

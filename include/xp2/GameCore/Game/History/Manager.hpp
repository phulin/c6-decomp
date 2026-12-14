#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game::History {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x29dbb70
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::History::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::History::Moment, eastl::allocator>, GameCore::Game::History::Manager>"> m_vkMomentList;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Game::History::Manager>"> m_iTotalMomentsRecorded;  // 0xe0
    xp2::Type<"GameCore::Game::History::Manager::SignalHandlerList"> m_vSignalHandlers;  // 0xf8
};

} // namespace xp2::GameCore::Game::History

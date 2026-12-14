#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::City::Commands {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x281aef0
    // XP2 declaration 0x281af50
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"GameCore::City::Commands::Manager::HandlerArray"> m_aHandlers;  // 0x18
    xp2::Type<"GameCore::City::Commands::Manager::HandlerMap"> m_kHandlerMap;  // 0x38
};

} // namespace xp2::GameCore::City::Commands

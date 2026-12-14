#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Unit::Commands {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2d8b400
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d8b480
    static GameCore::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d8b510
    // XP2 declaration 0x2d8b570
    virtual ~Manager();
    // XP2 declaration 0x2d8b5e0
    virtual void RegisterCommands();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"GameCore::Unit::Commands::Manager::HandlerArray"> m_aHandlers;  // 0x18
    xp2::Type<"GameCore::Unit::Commands::Manager::HandlerMap"> m_kHandlerMap;  // 0x38
};

} // namespace xp2::GameCore::Unit::Commands

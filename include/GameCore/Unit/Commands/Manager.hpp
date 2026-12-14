#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace GameCore::Unit::Commands {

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
    using HandlerArray = eastl::vector<BaseHandler*>;
    using HandlerMap = eastl::map<unsigned int, GameCore::UnitCommandTypes>;

    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    HandlerArray m_aHandlers;  // 0x18
    HandlerMap m_kHandlerMap;  // 0x38
};

} // namespace GameCore::Unit::Commands

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Unit::Upgrade {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2c48a60
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2c48ae0
    static GameCore::Unit::Upgrade::Manager * CreateComponent();
    // XP2 declaration 0x2c48b60
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2c48b70
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2c49660
    Manager();
    // XP2 declaration 0x2c496c0
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
};

} // namespace xp2::GameCore::Unit::Upgrade

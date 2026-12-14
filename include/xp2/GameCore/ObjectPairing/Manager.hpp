#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::ObjectPairing {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2696480
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2696500
    static GameCore::ObjectPairing::Manager * CreateComponent();
    // XP2 declaration 0x26966e0
    // XP2 declaration 0x2696720
    virtual ~Manager();
    // XP2 declaration 0x2696750
    virtual void Uninitialize();
    // XP2 declaration 0x26967a0
    static GameCore::ObjectPairing::Manager & GetInstance();
    // XP2 declaration 0x2696df0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::ObjectPairing::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager>"> m_ChildLists;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager>"> m_Parents;  // 0xf0
};

} // namespace xp2::GameCore::ObjectPairing

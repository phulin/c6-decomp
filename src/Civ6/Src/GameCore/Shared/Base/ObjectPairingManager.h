#pragma once

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace GameCore::Player { class ComponentID; }

namespace GameCore::ObjectPairing {

using IDArray = eastl::vector<GameCore::Player::ComponentID, eastl::allocator>;

} // namespace GameCore::ObjectPairing

namespace GameCore::Player { class ComponentID; }

namespace GameCore::ObjectPairing {

using ChildVectorMap = eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>;

} // namespace GameCore::ObjectPairing

namespace GameCore::Player { class ComponentID; }

namespace GameCore::ObjectPairing {

using ParentMap = eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>;

} // namespace GameCore::ObjectPairing

class AutoVariableString;
namespace GameCore::Cache::ObjectPairing { class Manager; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::ObjectPairing { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::ObjectPairing::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::ObjectPairing::Manager &);
}

namespace GameCore::ObjectPairing {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::ObjectPairing::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::ObjectPairing::Manager &);
    friend class GameCore::Cache::ObjectPairing::Manager;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::ObjectPairing::Manager> m_syncArchive;
    FAutoVariable<eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager> m_ChildLists;
    FAutoVariable<eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager> m_Parents;
public:
    // XP2 declaration 0x2696440
    static const GameCore::ObjectPairing::Manager & Get();
    // XP2 declaration 0x2696460
    static GameCore::ObjectPairing::Manager & Edit();
    // XP2 declaration 0x2696480
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2696500
    static GameCore::ObjectPairing::Manager * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2696570
    Manager();
    // XP2 declaration 0x26966e0
    // XP2 declaration 0x2696720
    virtual ~Manager();
    // XP2 declaration 0x2696740
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2696750
    virtual void Uninitialize();
    // XP2 declaration 0x2696760
    virtual void Reset();
    // XP2 declaration 0x2696790
    virtual void DoTurn();
    // XP2 declaration 0x26967b0
    bool AddChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x26969d0
    bool RemoveChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x2696b40
    bool MoveChild(const GameCore::Player::ComponentID & kNewParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x2696bb0
    const GameCore::Player::ComponentID & GetParent(const GameCore::Player::ComponentID & kChild) const;
    // XP2 declaration 0x2696c70
    const GameCore::ObjectPairing::IDArray & GetChildren(const GameCore::Player::ComponentID & kParent) const;
    // XP2 declaration 0x2696d60
    int GetNumChildren(const GameCore::Player::ComponentID & kParent) const;
    // XP2 declaration 0x26967a0
    static GameCore::ObjectPairing::Manager & GetInstance();
    // XP2 declaration 0x2696df0
    AutoVariableString toString() const;
};

} // namespace GameCore::ObjectPairing

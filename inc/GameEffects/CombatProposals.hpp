#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class Instance; }
namespace GameEffects { struct ProposedCombat; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/ModifierReferenceList.hpp"
#include "uint.hpp"

namespace GameEffects {

class CombatProposals {
public:
    using Handle = uint32_t;
private:
    using CombatProposedEvent = GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >;
    GameEffects::Instance & m_GameEffects;
    uint m_Counter;
    GameEffects::CombatProposals::CombatProposedEvent m_CombatProposedEvent;
    std::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::less<GameCore::PlayerTypes>, std::allocator<std::pair<const GameCore::PlayerTypes, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > > > > m_PlayerCombatProposedSignals;
    std::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::less<GameCore::Player::ComponentID>, std::allocator<std::pair<const GameCore::Player::ComponentID, GameCore::Message::Signal<void (const std::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > > > > m_UnitCombatProposedSignals;
    GameCore::Message::Handle m_PlayerCombatProposedRouterHandle;
    GameCore::Message::Handle m_UnitCombatProposedRouterHandle;
    std::vector<unsigned int, std::allocator<unsigned int> > m_Handles;
    GameEffects::ModifierObjectReferenceList m_Objects;
public:
    // XP2 declaration 0x23ca1a0
    CombatProposals(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x23ca3a0
    ~CombatProposals();
    CombatProposals(const GameEffects::CombatProposals &);
    CombatProposals(GameEffects::CombatProposals &&);
    GameEffects::CombatProposals & operator=(const GameEffects::CombatProposals &);
    GameEffects::CombatProposals & operator=(GameEffects::CombatProposals &&);
    // XP2 declaration 0x23ca480
    GameEffects::CombatProposals::Handle ProposeCombat(const GameEffects::ProposedCombat & combatToCopy);
    // XP2 declaration 0x23ca5d0
    void ForgetCombat(GameEffects::CombatProposals::Handle handle);
    // XP2 declaration 0x2328730
    void ForgetAllCombat();
    // XP2 declaration 0x23ca7c0
    GameEffects::ModifierReferenceList GetModifiers(GameEffects::CombatProposals::Handle handle) const;
    // XP2 declaration 0x23ca8a0
    const GameEffects::ProposedCombat * GetCombatInfo(GameEffects::CombatProposals::Handle handle) const;
    // XP2 declaration 0x2341480
    const GameEffects::ModifierObjectReferenceList & GetCollection() const;
    // XP2 declaration 0x2399890
    GameEffects::CombatProposals::CombatProposedEvent & GetCombatProposedEvent();
    // XP2 declaration 0x2341590
    GameCore::Message::Handle WhenPlayerCombatProposed(GameCore::PlayerTypes ePlayer, std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func);
    // XP2 declaration 0x2343600
    GameCore::Message::Handle WhenUnitCombatProposed(GameCore::Player::ComponentID unitId, std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func);
};

} // namespace GameEffects

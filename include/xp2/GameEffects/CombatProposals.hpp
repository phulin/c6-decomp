#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class CombatProposals {
public:
    // XP2 declaration 0x23ca3a0
    ~CombatProposals();
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x0
    unsigned int m_Counter;  // 0x8
    xp2::Type<"GameEffects::CombatProposals::CombatProposedEvent"> m_CombatProposedEvent;  // 0x10
    xp2::Type<"std::__1::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::PlayerTypes>, std::__1::allocator<std::__1::pair<const GameCore::PlayerTypes, GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > > > >"> m_PlayerCombatProposedSignals;  // 0x28
    xp2::Type<"std::__1::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::less<GameCore::Player::ComponentID>, std::__1::allocator<std::__1::pair<const GameCore::Player::ComponentID, GameCore::Message::Signal<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &), GameCore::Message::SignalBase::CollectorDefault<void> > > > >"> m_UnitCombatProposedSignals;  // 0x40
    xp2::Type<"GameCore::Message::Handle"> m_PlayerCombatProposedRouterHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_UnitCombatProposedRouterHandle;  // 0x68
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> m_Handles;  // 0x78
    GameEffects::ModifierObjectReferenceList m_Objects;  // 0x90
};

} // namespace xp2::GameEffects

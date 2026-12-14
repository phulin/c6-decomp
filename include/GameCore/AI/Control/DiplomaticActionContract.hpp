#pragma once

#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"
#include "c6/ai_cities/ai_cities.hpp"

namespace GameCore::AI::Control {

class DiplomaticActionContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200cf40
    DiplomaticActionContract();
    // XP2 declaration 0x200d030
    GameCore::AI::Control::Handle Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200d0a0
    virtual bool Execute(GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200d0f0
    virtual bool Update(const GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200d250
    virtual bool Validate(const GameCore::AI::Diplomatic & controller) const;
protected:
    // XP2 declaration 0x200d2a0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x200d330
    virtual void Write(Serialization::OStream & stream) const;
public:
    // XP2 declaration 0x200e810
    // XP2 declaration 0x200e850
    virtual ~DiplomaticActionContract();
private:
    ::c6::FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> m_enemy;  // 0x170
    ::c6::FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> m_action;  // 0x188
};

} // namespace GameCore::AI::Control

#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Diplomatic; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::AI::Control {

class DiplomaticActionContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> m_enemy;
    FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> m_action;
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
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200d330
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control

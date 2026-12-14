#pragma once

#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class DiplomaticActionContract : public GameCore::AI::Control::Contract {
public:
    DiplomaticActionContract();
    // XP2 declaration 0x200d030
    GameCore::AI::Control::Handle Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200d0a0
    bool Execute(GameCore::AI::Diplomatic & controller) override;
    // XP2 declaration 0x200d0f0
    bool Update(const GameCore::AI::Diplomatic & controller) override;
    // XP2 declaration 0x200d250
    bool Validate(const GameCore::AI::Diplomatic & controller) const override;
protected:
    // XP2 declaration 0x200d2a0
    void Read(Serialization::IStream & stream) override;
    // XP2 declaration 0x200d330
    void Write(Serialization::OStream & stream) const override;
public:
    ~DiplomaticActionContract() override;
private:
    ::FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> m_enemy;  // 0x170
    ::FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> m_action;  // 0x188
};

} // namespace GameCore::AI::Control

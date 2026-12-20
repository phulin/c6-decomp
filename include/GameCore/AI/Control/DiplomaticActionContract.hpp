#pragma once

#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class DiplomaticActionContract : public GameCore::AI::Control::Contract {
public:
    DiplomaticActionContract();
    GameCore::AI::Control::Handle Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority);
    bool Execute(GameCore::AI::Diplomatic & controller) override;
    bool Update(const GameCore::AI::Diplomatic & controller) override;
    bool Validate(const GameCore::AI::Diplomatic & controller) const override;
protected:
    void loadArchiveFields(Serialization::IStream&) override;
    void readPayload(std::istream&);
    void Read(Serialization::IStream & stream) override;
    void Write(Serialization::OStream & stream) const override;
public:
    ~DiplomaticActionContract() override;
private:
    ::FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> m_enemy;  // 0x170
    ::FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> m_action;  // 0x188
};

} // namespace GameCore::AI::Control

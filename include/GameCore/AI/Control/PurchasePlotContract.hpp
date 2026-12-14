#pragma once

#include "XP2/Types.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class PurchasePlotContract : public GameCore::AI::Control::Contract {
public:
    PurchasePlotContract();
    // XP2 declaration 0x200ce00
    GameCore::AI::Control::Handle Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200ce50
    bool Execute(GameCore::AI::Economic & controller) override;
    // XP2 declaration 0x200ce70
    bool Update(const GameCore::AI::Economic & controller) override;
    // XP2 declaration 0x200cea0
    bool Validate(const GameCore::AI::Economic & controller) const override;
protected:
    // XP2 declaration 0x200cec0
    void Read(Serialization::IStream & stream) override;
    // XP2 declaration 0x200cf00
    void Write(Serialization::OStream & stream) const override;
public:
    ~PurchasePlotContract() override;
private:
    FAutoVariable<GameCore::PlotCoord, PurchasePlotContract> m_purchasePlot;  // 0x170
};

} // namespace GameCore::AI::Control

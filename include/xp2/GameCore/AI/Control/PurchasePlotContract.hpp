#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/Contract.hpp"

namespace xp2::GameCore::AI::Control {

class PurchasePlotContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200cd80
    PurchasePlotContract();
    // XP2 declaration 0x200ce00
    GameCore::AI::Control::Handle Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200ce50
    virtual bool Execute(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200ce70
    virtual bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200cea0
    virtual bool Validate(const GameCore::AI::Economic & controller) const;
protected:
    // XP2 declaration 0x200cec0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x200cf00
    virtual void Write(Serialization::OStream & stream) const;
public:
    // XP2 declaration 0x200e7c0
    // XP2 declaration 0x200e7f0
    virtual ~PurchasePlotContract();
private:
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>"> m_purchasePlot;  // 0x170
};

} // namespace xp2::GameCore::AI::Control

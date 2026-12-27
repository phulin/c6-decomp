#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Economic; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI::Control {

class PurchasePlotContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> m_purchasePlot;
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
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200cf00
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control

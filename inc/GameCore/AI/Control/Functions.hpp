#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/Control/Contract.hpp"
#include "uint64.hpp"

namespace GameCore::AI::Control {

// XP2 declaration 0x1fc9510
uint64 GetAccumulatedTurnTime();
// XP2 declaration 0x1fc9520
void ResetAccumulatedTurnTime();
// XP2 declaration 0x1fc94a0
void SetStartTurnTime();
// XP2 declaration 0x1fc94b0
void TurnComplete();
// XP2 declaration 0x2018d60
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::Control::Contract::ContractProgress & readFrom);
// XP2 declaration 0x2018d90
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::Control::Contract::ContractProgress & writeTo);

} // namespace GameCore::AI::Control

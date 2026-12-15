#pragma once

namespace GameCore::AI {
class UnitInfo;
class ArmyKnowledge;
class BarbarianKnowledge;
class PlayerKnowledge;
class WarKnowledge;
class TradeKnowledge;
}

namespace Serialization {
class IStream;
class OStream;

OStream& operator<<(OStream&, const GameCore::AI::UnitInfo&);
IStream& operator>>(IStream&, GameCore::AI::UnitInfo&);
OStream& operator<<(OStream&, const GameCore::AI::ArmyKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::ArmyKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::BarbarianKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::BarbarianKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::PlayerKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::PlayerKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::WarKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::WarKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::TradeKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::TradeKnowledge&);

} // namespace Serialization

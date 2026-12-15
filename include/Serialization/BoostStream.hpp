#pragma once

namespace GameCore::AI { class BoostManager; }

namespace Serialization {
class OStream;
class IStream;

OStream& operator<<(OStream&, const GameCore::AI::BoostManager&);
IStream& operator>>(IStream&, GameCore::AI::BoostManager&);
} // namespace Serialization

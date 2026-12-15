#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::Trade { struct Route; }
namespace GameCore::AI::Trade { class City; class CityTradeConnection; }

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Trade::Route&);
IStream& operator>>(IStream&, GameCore::Trade::Route&);

OStream& operator<<(OStream&, const GameCore::AI::Trade::CityTradeConnection&);
IStream& operator>>(IStream&, GameCore::AI::Trade::CityTradeConnection&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::City&);
IStream& operator>>(IStream&, GameCore::AI::Trade::City&);

} // namespace Serialization

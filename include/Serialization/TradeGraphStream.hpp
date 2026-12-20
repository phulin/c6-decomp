#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::Trade { struct Vertex; struct Route; struct Graph; struct Manager; }
namespace GameCore::AI::Trade { class City; class CityTradeConnection; }

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Trade::Vertex&);
IStream& operator>>(IStream&, GameCore::Trade::Vertex&);

OStream& operator<<(OStream&, const GameCore::Trade::Manager&);
IStream& operator>>(IStream&, GameCore::Trade::Manager&);
OStream& operator<<(OStream&, const GameCore::Trade::Graph&);
IStream& operator>>(IStream&, GameCore::Trade::Graph&);

OStream& operator<<(OStream&, const GameCore::Trade::Route&);
IStream& operator>>(IStream&, GameCore::Trade::Route&);

OStream& operator<<(OStream&, const GameCore::AI::Trade::CityTradeConnection&);
IStream& operator>>(IStream&, GameCore::AI::Trade::CityTradeConnection&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::City&);
IStream& operator>>(IStream&, GameCore::AI::Trade::City&);

} // namespace Serialization

#pragma once

#include <cstdint>
#include <iosfwd>
#include <span>

namespace GameCore::Trade { struct Route; }
namespace GameCore::AI { struct ValueManager; }

namespace Simulation::CityTransfer { struct World; }
namespace GameCore::AI::Trade { class City; class CityTradeConnection; }

namespace Serialization {

// Borrow the simulator's message stream and the definition tables used by
// trade route operators. Archive input starts at the first variable payload.
class IStream {
public:
    std::istream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
    const Simulation::CityTransfer::World* cities = nullptr;
};

class OStream {
public:
    std::ostream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
};

OStream& operator<<(OStream&, const GameCore::Trade::Route&);
IStream& operator>>(IStream&, GameCore::Trade::Route&);

OStream& operator<<(OStream&, const GameCore::AI::Trade::CityTradeConnection&);
IStream& operator>>(IStream&, GameCore::AI::Trade::CityTradeConnection&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::City&);
IStream& operator>>(IStream&, GameCore::AI::Trade::City&);

} // namespace Serialization

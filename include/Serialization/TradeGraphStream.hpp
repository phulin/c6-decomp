#pragma once

#include <cstdint>
#include <iosfwd>
#include <span>

namespace GameCore::Trade { struct Route; }
namespace GameCore::AI { struct ValueManager; }

namespace Serialization {

// Borrow the simulator's message stream and the definition tables used by
// trade route operators. Archive input starts at the first variable payload.
class IStream {
public:
    std::istream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
};

class OStream {
public:
    std::ostream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
};

OStream& operator<<(OStream&, const GameCore::Trade::Route&);
IStream& operator>>(IStream&, GameCore::Trade::Route&);

} // namespace Serialization

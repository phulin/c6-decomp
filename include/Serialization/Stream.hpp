#pragma once

#include <cstdint>
#include <iosfwd>
#include <span>

namespace GameCore::Reporting::Notification { struct Manager; }
namespace Simulation::Modifiers::Events { struct ObjectStream; }
namespace GameCore::AI { struct ValueManager; }
namespace Simulation::CityTransfer { struct World; }
namespace Simulation::Map { struct Stream; }

namespace Serialization {

// Definition tables and live owners are borrowed throughout each record.
class IStream {
public:
    std::istream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
    const Simulation::CityTransfer::World* cities = nullptr;
    const Simulation::Map::Stream* map = nullptr;
    GameCore::Reporting::Notification::Manager* notifications = nullptr;
    const Simulation::Modifiers::Events::ObjectStream* objects = nullptr;
};

class OStream {
public:
    std::ostream& bytes;
    const GameCore::AI::ValueManager& definitions;
    std::span<const std::uint32_t> yields;
    const Simulation::Map::Stream* map = nullptr;
    const Simulation::Modifiers::Events::ObjectStream* objects = nullptr;
};

} // namespace Serialization

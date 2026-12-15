#include "Serialization/MessageStream.hpp"

namespace Simulation::MessageStream {

// Linux XP2 RVA 0x2c9ac60
std::ostream& Write(std::ostream& output, const GameCore::Player::ComponentID& component) {
    Write(output, component.owner);
    Write(output, component.type);
    return Write(output, component.id);
}

// Linux XP2 RVA 0x2c9acc0
std::istream& Read(std::istream& input, GameCore::Player::ComponentID& component) {
    GameCore::Player::ComponentID next;
    Read(input, next.owner);
    Read(input, next.type);
    Read(input, next.id);
    component = next;
    return input;
}

// Linux XP2 RVA 0x2c9af20
std::ostream& Write(std::ostream& output, const PlotCoord& plot) {
    Write(output, plot.x);
    return Write(output, plot.y);
}

// Linux XP2 RVA 0x2c9af50
std::istream& Read(std::istream& input, PlotCoord& plot) {
    Read(input, plot.x);
    return Read(input, plot.y);
}

} // namespace Simulation::MessageStream

#include "Serialization/MessageStream.hpp"

namespace Simulation::MessageStream {

// Linux XP2 RVA 0x2c9ac60
std::ostream& Write(std::ostream& output, const GameCore::Player::ComponentID& component) {
    Write(output, static_cast<std::int16_t>(component.GetOwner()));
    Write(output, static_cast<std::int16_t>(component.GetType()));
    return Write(output, component.GetID());
}

// Linux XP2 RVA 0x2c9acc0
std::istream& Read(std::istream& input, GameCore::Player::ComponentID& component) {
    std::int16_t owner, type;
    std::uint32_t id;
    Read(input, owner);
    Read(input, type);
    Read(input, id);
    component.Set(GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::Type(type));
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

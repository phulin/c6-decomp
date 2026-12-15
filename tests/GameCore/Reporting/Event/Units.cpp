#include "GameCore/Reporting/Event/Units.hpp"

#include <stdexcept>

int main() {
    using namespace Simulation;
    const GameCore::Player::ComponentID unit{GameCore::PlayerTypes(3), 0xfedc1234, GameCore::Player::ComponentID::UNIT}, parent{GameCore::PlayerTypes(2), 65539, GameCore::Player::ComponentID::DISTRICT};
    const PlotCoord place{12, -3};
    const GameCore::Reporting::Event::UnitMoved move{unit, place, true, false, 0xabcdef01, parent};
    const auto& values = move.Get();
    if (&values != &move.Get() || values.size() != 6 ||
        std::get<GameCore::Player::ComponentID>(values.at(0xf0548bb7)) != unit ||
        std::get<PlotCoord>(values.at(0x8c468e3c)) != place ||
        !std::get<bool>(values.at(0x476bda03)) || std::get<bool>(values.at(0xc6a27b74)) ||
        std::get<std::uint32_t>(values.at(0x15808e44)) != 0xabcdef01 ||
        std::get<GameCore::Player::ComponentID>(values.at(0xc02eac8a)) != parent)
        throw std::runtime_error("typed movement payload and stable parameter reference");
    for (auto absent : {GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 7, GameCore::Player::ComponentID::UNIT}, GameCore::Player::ComponentID{GameCore::PlayerTypes(0), UINT32_MAX, GameCore::Player::ComponentID::UNIT}}) {
        const GameCore::Reporting::Event::UnitMoved other{unit, place, false, true, 0, absent};
        if (other.Get().size() != 5 || other.Get().contains(0xc02eac8a))
            throw std::runtime_error("invalid parent omitted");
    }
}

// XP2 test 0x2c439e0 UnitMoved::~UnitMoved

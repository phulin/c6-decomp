#include "GameCore/Cache/Dispatcher.hpp"
#include <cstring>
#include "GameCore/Reporting/Event/Units.hpp"

#include <stdexcept>

int main() {
    using namespace Simulation;
    const GameCore::Player::UnitID unit{GameCore::PlayerTypes(3), 0xfedc1234};
    const GameCore::Player::ComponentID parent{GameCore::PlayerTypes(2), 65539, GameCore::Player::ComponentID::DISTRICT};
    const PlotCoord place{12, -3};
    const GameCore::Reporting::Event::UnitMoved move{unit, place, true, false, 0xabcdef01, parent};
    const auto& values = move.Get();
    GameCore::Events::EventData1 decoded;
    GameCore::Cache::GetEventData(values, decoded);
    if (&values != &move.Get() || values.size() != 6 ||
        decoded.kUnit1 != unit ||
        decoded.kLocation != place ||
        !bool(values.at(0x476bda03)) || bool(values.at(0xc6a27b74)) ||
        values.at(0x15808e44).AsUnsigned() != 0xabcdef01 ||
        values.at(0xc02eac8a).type != 1024 || values.at(0xc02eac8a).bytes.size() != sizeof(parent) ||
        std::memcmp(values.at(0xc02eac8a).bytes.data(), &parent, sizeof(parent)) != 0)
        throw std::runtime_error("typed movement payload and stable parameter reference");
    for (auto absent : {GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 7, GameCore::Player::ComponentID::UNIT}, GameCore::Player::ComponentID{GameCore::PlayerTypes(0), UINT32_MAX, GameCore::Player::ComponentID::UNIT}}) {
        const GameCore::Reporting::Event::UnitMoved other{unit, place, false, true, 0, absent};
        if (other.Get().size() != 5 || other.Get().contains(0xc02eac8a))
            throw std::runtime_error("invalid parent omitted");
    }
    std::weak_ptr<Data::TypedVariantMap> lifetime;
    {
        GameCore::Reporting::Event::UnitMoved copy = move;
        auto& owned = const_cast<Data::TypedVariantMap&>(copy.Get())[1];
        owned.entries = std::make_shared<Data::TypedVariantMap>();
        lifetime = owned.entries;
        if (lifetime.expired() || values.contains(1)) throw std::runtime_error("independent movement map");
    }
    if (!lifetime.expired()) throw std::runtime_error("movement destructor retained payload");
}

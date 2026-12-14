#pragma once

#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Message/Handle.hpp"

namespace GameCore::Unit { struct Manager; }
namespace GameCore::Game { struct Eras; }

namespace Simulation::GreatPeople {

struct SpawnCity {
    const City& city;
    const PlotYield::CityState& plots;
};

struct SpawnLocations {
    std::vector<SpawnCity> cities{};
    std::vector<const Simulation::Movement::Plot*> plots{}; // Domain masks by map plot index.
};

// Borrow the shared unit and era managers. City and district lists have
// independent player-manager order. Keep units alive through synchronous signals.
struct GreatGrants {
    using Unit = GameCore::Unit::Instance;
    Initialization::StartingGrants& units;
    const GameCore::Game::Eras& eras;
    const GameCore::AI::ValueManager& defs;
    std::span<const ZoningDefinition> zoning{};
    std::array<SpawnLocations, 64> locations{};
    bool obsolete_religion = false; // StartEra lookup
    std::function<void(const Unit&)> report_unit{}; // 0x9c3482f5
    std::function<void(Unit&)> created{}; // Unit creation signal, null city
    std::function<void(Unit&, Int person, Int yield, Int percent)> granted{};
    std::function<void(Int player, Simulation::Movement::Id unit)> manage_person{};
    std::function<void(const Unit&, Int type, Int person)> report_grant{}; // 0x8dfa08b7

    // Direct creation uses this or the registered manager for immediate removal.
    GameCore::Unit::Manager* lifetime = nullptr;

    void Set(Unit&, Int person, Int type, Int charges) const;
    void ChangeActionCharges(Unit&, Int delta) const;
    [[nodiscard]] bool HasUsedActionCharges(const Unit&) const;
    [[nodiscard]] bool HasPassiveEffect(const Unit&) const;
    [[nodiscard]] Int GetGreatPersonEra(const Unit&) const;
    [[nodiscard]] Int GetGreatPersonEraChronologyIndex(const Unit&) const;
};

} // namespace Simulation::GreatPeople

namespace Simulation::History {

// Borrow the same unit roster, era state and yield definitions as the grant.
struct OnGreatPersonCreated {
    using Hash = std::uint32_t;
    using Id = std::int32_t;
    const GreatPeople::GreatGrants& grants;
    std::function<void(Hash type, Id actor, PlotCoord location, Hash key, Id value)> handle_moment;

    [[nodiscard]] GameCore::Message::Handle SubscribeToSignal() const;
    void HandleSignal(const GameCore::Unit::Instance*, Id person, Id yield, Id percent) const;
    void UnsubscribeFromSignal(GameCore::Message::Handle handle) const;
};

} // namespace Simulation::History

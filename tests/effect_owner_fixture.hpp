#pragma once

#include "c6/modifiers/events/effect_owners.hpp"
#include "terrain_fixture.hpp"

namespace {
namespace ev = modifiers::events;

struct OwnerFixture : Fixture {
    religion::PlayerReligion religion{0};
    const WorkerCityID key{0, 0x10000};
    found_city::Record& city = cities.players[0].cities.try_emplace(key.id, key, religion).first->second;
    py::DistrictState state{5};
    DistrictWork district{state, p.index};
    init::StartingUnit& unit = grants.State(0).units.try_emplace(42, 0, 3, 42).first->second;
    ev::Objects objects{cities, yields, [this](NotificationTarget target) {
        return target == district.GetComponentID(yields) ? &district : nullptr;
    }};

    OwnerFixture() {
        processor.players[0].valid = true;
        game.players[0].id = 0;
        tile.owner = 0;
        district.id = 77;
        district.city_id = key.id;
        cities.plots[p.index].purchased = key;
        cities.plots[p.index].improvement_owner = 3;
    }
};

} // namespace

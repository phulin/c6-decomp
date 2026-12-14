#pragma once

#include "GameEffects/Objects/EffectOwners.hpp"
#include "TerrainFixture.hpp"

namespace {
namespace ev = Modifiers::Events;

struct OwnerFixture : Fixture {
    GameCore::Player::Religion religion{0};
    const WorkerCityID key{0, 0x10000};
    GameCore::City::Instance& city = cities.players[0].cities.try_emplace(key.id, key, religion).first->second;
    py::DistrictState state{5};
    DistrictWork district{state, p.index};
    GameCore::Unit::Instance& unit = grants.State(0).units.try_emplace(42, 0, 3, 42).first->second;
    ev::Objects objects{cities, yields, [this](GameCore::Player::ComponentID target) {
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

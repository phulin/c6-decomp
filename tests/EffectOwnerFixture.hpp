#pragma once

#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "TerrainFixture.hpp"
#include "GameCore/City/Districts.hpp"

namespace {
namespace ev = Modifiers::Events;

struct OwnerFixture : Fixture {
    GameCore::Player::Religion religion{0};
    const WorkerCityID key{0, 0x10000};
    GameCore::City::Instance& city = cities.players[0].cities.try_emplace(key.id, key, religion).first->second;
    DistrictConstruction::Placed placement{yields, p, 0};
    py::DistrictState& state = placement.state;
    DistrictWork& district = placement.work;
    GameCore::Unit::Instance& unit = grants.State(0).units.try_emplace(42, 0, 3, 42).first->second;
    ev::Objects objects{cities, yields, [this](GameCore::Player::ComponentID target) {
        return target == district.GetComponentID(yields) ? district.native : nullptr;
    }};

    OwnerFixture() {
        processor.players[0].valid = true;
        game.players[0].id = 0;
        tile.owner = 0;
        district.SetType(5);
        district.SetLocation(map, p.location.x, p.location.y);
        district.id = 77;
        district.city_id = key.id;
        cities.plots[p.index].purchased = key;
        cities.plots[p.index].improvement_owner = 3;
    }
};

} // namespace

#pragma once

#include "XP2/Types.hpp"

namespace Simulation { struct CaptureDistrict; }
namespace Simulation::TeleportOperations { struct World; }

namespace GameCore::Map::Plot {

class ICityAttributes {
public:
    // XP2 declaration 0x243be60
    ICityAttributes(const ICityAttributes&);
    // XP2 declaration 0x27bbb20
    ICityAttributes(ICityAttributes&&);
    // XP2 declaration 0x27bbc10
    ICityAttributes();
    ICityAttributes& operator=(const ICityAttributes&) = default;
    ICityAttributes& operator=(ICityAttributes&&) = default;

    virtual const GameCore::City::Instance* GetCity(const Simulation::TeleportOperations::World&, GameCore::Player::CityID) const = 0;
    virtual const Simulation::CaptureDistrict* GetDistrict(const Simulation::TeleportOperations::World&, GameCore::Player::DistrictID) const = 0;
};

} // namespace GameCore::Map::Plot

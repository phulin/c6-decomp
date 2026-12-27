#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }

namespace GameCore::Map::Plot {

class ICityAttributes {
protected:
    virtual const GameCore::City::Instance * GetCity(GameCore::Player::CityID) const = 0;
    virtual const GameCore::District::Instance * GetDistrict(GameCore::Player::DistrictID) const = 0;
};

} // namespace GameCore::Map::Plot

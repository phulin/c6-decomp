#pragma once
#include "GameCore/WorldBuilder/City/CommandCreateDistrict.hpp"
namespace GameCore::WorldBuilder::City {
inline uint CommandCreateDistrict::GetType() const {
    return 0x8d82feb7;
}
}

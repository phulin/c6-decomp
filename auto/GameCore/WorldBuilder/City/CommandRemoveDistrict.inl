#pragma once
#include "GameCore/WorldBuilder/City/CommandRemoveDistrict.hpp"
namespace GameCore::WorldBuilder::City {
inline uint CommandRemoveDistrict::GetType() const {
    return 0xefc40eea;
}
}

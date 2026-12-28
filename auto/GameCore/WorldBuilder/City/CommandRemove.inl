#pragma once
#include "GameCore/WorldBuilder/City/CommandRemove.hpp"
namespace GameCore::WorldBuilder::City {
inline uint CommandRemove::GetType() const {
    return 0xde59ec7f;
}
}

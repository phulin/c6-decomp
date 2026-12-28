#pragma once
#include "GameCore/WorldBuilder/Player/CommandInitialize.hpp"
namespace GameCore::WorldBuilder::Player {
inline uint CommandInitialize::GetType() const {
    return 0xc65235f6;
}
}

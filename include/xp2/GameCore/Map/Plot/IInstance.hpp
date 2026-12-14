#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Plot {

class IInstance {
public:
    // XP2 declaration 0x2a49e70
    IInstance(const GameCore::Map::Plot::IInstance &);
    // XP2 declaration 0x2a49e80
    // XP2 declaration 0x2a49e90
    virtual ~IInstance();
    // XP2 declaration 0x2a4a070
    GameCore::Map::Plot::IInstance & operator=(const GameCore::Map::Plot::IInstance &);
    // XP2 declaration 0x2bcaaf0
    IInstance();
};

} // namespace xp2::GameCore::Map::Plot

#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map::Plot {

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

} // namespace GameCore::Map::Plot

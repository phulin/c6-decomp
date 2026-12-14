#pragma once

#include "xp2/types.hpp"
#include "c6/production.hpp"

namespace GameCore::City::Operations::XP2 {

class Build : public GameCore::City::Operations::Build {
public:
    // XP2 declaration 0x2824330
    static GameCore::City::Operations::XP2::Build * Create();
    // XP2 declaration 0x28243a0
    Build();
    // XP2 declaration 0x2824720
    virtual ~Build();
};

} // namespace GameCore::City::Operations::XP2

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Operations/Build.hpp"

namespace xp2::GameCore::City {

class BuildQueueNode : public GameCore::City::Operations::Build::ClassParameters {
public:
    // XP2 declaration 0x28608a0
    virtual ~BuildQueueNode();
private:
    GameCore::OrderTypes eDirective;  // 0x2c
    int iFlags;  // 0x30
};

} // namespace xp2::GameCore::City

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/DistrictProduction.hpp"

namespace xp2::GameCore::Unit::Commands::XP2 {

class DistrictProduction : public GameCore::Unit::Commands::DistrictProduction {
public:
    // XP2 declaration 0x2d93750
    virtual ~DistrictProduction();
};

} // namespace xp2::GameCore::Unit::Commands::XP2

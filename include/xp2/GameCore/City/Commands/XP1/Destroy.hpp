#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Commands/Destroy.hpp"

namespace xp2::GameCore::City::Commands::XP1 {

class Destroy : public GameCore::City::Commands::Destroy {
public:
    // XP2 declaration 0x281ff30
    static GameCore::City::Commands::XP1::Destroy * Create();
    // XP2 declaration 0x281ffa0
    Destroy();
    // XP2 declaration 0x2820640
    virtual ~Destroy();
};

} // namespace xp2::GameCore::City::Commands::XP1

#include "xp2/GameCore/City/Commands/Command.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x1fe4bf0
Command::~Command() {
    /* XP2 assembly
    0x1fe4bf0: add    rdi,0x8
    0x1fe4bf4: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x1fe4bf0);
}

} // namespace xp2::GameCore::City::Commands

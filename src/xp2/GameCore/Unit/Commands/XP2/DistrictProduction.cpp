#include "xp2/GameCore/Unit/Commands/XP2/DistrictProduction.hpp"

namespace xp2::GameCore::Unit::Commands::XP2 {

// XP2 pending 0x2d93750
DistrictProduction::~DistrictProduction() {
    /* XP2 assembly
    0x2d93750: push   rbx
    0x2d93751: mov    rbx,rdi
    0x2d93754: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d93759: mov    rdi,rbx
    0x2d9375c: pop    rbx
    0x2d9375d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d93750);
}

} // namespace xp2::GameCore::Unit::Commands::XP2

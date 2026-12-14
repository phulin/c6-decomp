#include "xp2/GameCore/Unit/Operations/SpyTravelNewCity.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db6370
SpyTravelNewCity::~SpyTravelNewCity() {
    /* XP2 assembly
    0x2db6370: push   rbx
    0x2db6371: mov    rbx,rdi
    0x2db6374: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db6379: mov    rdi,rbx
    0x2db637c: pop    rbx
    0x2db637d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db6370);
}

} // namespace xp2::GameCore::Unit::Operations

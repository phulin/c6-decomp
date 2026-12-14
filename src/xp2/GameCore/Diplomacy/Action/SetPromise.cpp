#include "xp2/GameCore/Diplomacy/Action/SetPromise.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x2910580
SetPromise::~SetPromise() {
    /* XP2 assembly
    0x2910580: push   rbx
    0x2910581: mov    rbx,rdi
    0x2910584: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x2910589: mov    rdi,rbx
    0x291058c: pop    rbx
    0x291058d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2910580);
}

} // namespace xp2::GameCore::Diplomacy::Action

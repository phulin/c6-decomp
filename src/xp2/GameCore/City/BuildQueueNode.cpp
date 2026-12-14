#include "xp2/GameCore/City/BuildQueueNode.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28608a0
BuildQueueNode::~BuildQueueNode() {
    /* XP2 assembly
    0x28608a0: push   rbx
    0x28608a1: mov    rbx,rdi
    0x28608a4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28608a9: mov    rdi,rbx
    0x28608ac: pop    rbx
    0x28608ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x28608a0);
}

} // namespace xp2::GameCore::City

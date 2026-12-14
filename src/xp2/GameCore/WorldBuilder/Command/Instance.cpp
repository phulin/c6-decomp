#include "xp2/GameCore/WorldBuilder/Command/Instance.hpp"

namespace xp2::GameCore::WorldBuilder::Command {

// XP2 pending 0x2d5a810
bool Instance::IsValid() const {
    /* XP2 assembly
    0x2d5a810: mov    al,0x1
    0x2d5a812: ret
    */
    xp2::unimplemented(0x2d5a810);
}

// XP2 pending 0x2d5cd10
Instance::Instance() {
    /* XP2 assembly
    0x2d5cd10: mov    rax,QWORD PTR [rip+0xdb3359]        # 3b10070 <vtable for GameCore::WorldBuilder::Command::Instance+0x18850>
    0x2d5cd17: add    rax,0x10
    0x2d5cd1b: mov    QWORD PTR [rdi],rax
    0x2d5cd1e: ret
    */
    xp2::unimplemented(0x2d5cd10);
}

// XP2 pending 0x2d5cd20
// XP2 pending 0x2d5cd30
Instance::~Instance() {
    /* XP2 assembly
    0x2d5cd20: ret
    */
    /* XP2 assembly
    0x2d5cd30: ud2
    */
    xp2::unimplemented(0x2d5cd20);
}

} // namespace xp2::GameCore::WorldBuilder::Command

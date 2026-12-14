#include "xp2/GameCore/City/Commands/BaseHandler.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x2705d00
// XP2 pending 0x2819470
BaseHandler::~BaseHandler() {
    /* XP2 assembly
    0x2705d00: ret
    */
    /* XP2 assembly
    0x2819470: ud2
    */
    xp2::unimplemented(0x2705d00);
}

// XP2 pending 0x28198c0
BaseHandler::BaseHandler() {
    /* XP2 assembly
    0x28198c0: mov    rax,QWORD PTR [rip+0x12f39a1]        # 3b0d268 <vtable for GameCore::City::Commands::BaseHandler+0x53c40>
    0x28198c7: add    rax,0x10
    0x28198cb: mov    QWORD PTR [rdi],rax
    0x28198ce: ret
    */
    xp2::unimplemented(0x28198c0);
}

} // namespace xp2::GameCore::City::Commands

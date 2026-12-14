#include "xp2/GameCore/Interfaces/ICalendar1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c79220
ICalendar1::ICalendar1() {
    /* XP2 assembly
    0x2c79220: push   rbx
    0x2c79221: mov    rbx,rdi
    0x2c79224: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c79229: mov    rax,QWORD PTR [rip+0xea53d8]        # 3b1e608 <vtable for GameCore::Interfaces::ICalendar1+0x33a00>
    0x2c79230: add    rax,0x10
    0x2c79234: mov    QWORD PTR [rbx],rax
    0x2c79237: pop    rbx
    0x2c79238: ret
    */
    xp2::unimplemented(0x2c79220);
}

// XP2 pending 0x2c79240
Types::GUID ICalendar1::GetInterfaceId() {
    /* XP2 assembly
    0x2c79240: movabs rax,0x401c954726f489c6
    0x2c7924a: movabs rdx,0x26a1a92f1a3fc1b4
    0x2c79254: ret
    */
    xp2::unimplemented(0x2c79240);
}

} // namespace xp2::GameCore::Interfaces

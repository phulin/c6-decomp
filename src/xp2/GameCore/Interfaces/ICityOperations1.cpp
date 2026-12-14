#include "xp2/GameCore/Interfaces/ICityOperations1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7c100
ICityOperations1::ICityOperations1() {
    /* XP2 assembly
    0x2c7c100: push   rbx
    0x2c7c101: mov    rbx,rdi
    0x2c7c104: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7c109: mov    rax,QWORD PTR [rip+0xe94b70]        # 3b10c80 <vtable for GameCore::Interfaces::ICityOperations1+0x254b8>
    0x2c7c110: add    rax,0x10
    0x2c7c114: mov    QWORD PTR [rbx],rax
    0x2c7c117: pop    rbx
    0x2c7c118: ret
    */
    xp2::unimplemented(0x2c7c100);
}

// XP2 pending 0x2c7c120
Types::GUID ICityOperations1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7c120: movabs rax,0x4918382dfc304958
    0x2c7c12a: movabs rdx,0x71b8509478d76c81
    0x2c7c134: ret
    */
    xp2::unimplemented(0x2c7c120);
}

} // namespace xp2::GameCore::Interfaces

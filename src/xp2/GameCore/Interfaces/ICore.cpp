#include "xp2/GameCore/Interfaces/ICore.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x288cf20
ICore::ICore() {
    /* XP2 assembly
    0x288cf20: mov    rax,QWORD PTR [rip+0x1281da1]        # 3b0ecc8 <vtable for GameCore::Interfaces::ICore+0x4fd30>
    0x288cf27: add    rax,0x10
    0x288cf2b: mov    QWORD PTR [rdi],rax
    0x288cf2e: ret
    */
    xp2::unimplemented(0x288cf20);
}

// XP2 pending 0x288d2e0
// XP2 pending 0x288d2f0
ICore::~ICore() {
    /* XP2 assembly
    0x288d2e0: ret
    */
    /* XP2 assembly
    0x288d2f0: ud2
    */
    xp2::unimplemented(0x288d2e0);
}

} // namespace xp2::GameCore::Interfaces

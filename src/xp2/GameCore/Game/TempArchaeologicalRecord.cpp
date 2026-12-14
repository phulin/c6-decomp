#include "xp2/GameCore/Game/TempArchaeologicalRecord.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x29611a0
TempArchaeologicalRecord::TempArchaeologicalRecord(int iPriority, int iMomentIndex) {
    /* XP2 assembly
    0x29611a0: mov    DWORD PTR [rdi],esi
    0x29611a2: mov    DWORD PTR [rdi+0x4],edx
    0x29611a5: ret
    */
    xp2::unimplemented(0x29611a0);
}

// XP2 pending 0x2963860
TempArchaeologicalRecord::TempArchaeologicalRecord() {
    /* XP2 assembly
    0x2963860: movabs rax,0xffffffff00000000
    0x296386a: mov    QWORD PTR [rdi],rax
    0x296386d: ret
    */
    xp2::unimplemented(0x2963860);
}

} // namespace xp2::GameCore::Game

#include "xp2/GameEffects/IDistrictInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fcb0
IDistrictInterface::IDistrictInterface() {
    /* XP2 assembly
    0x242fcb0: mov    rax,QWORD PTR [rip+0x16da239]        # 3b09ef0 <vtable for GameEffects::IDistrictInterface+0x99330>
    0x242fcb7: add    rax,0x10
    0x242fcbb: mov    QWORD PTR [rdi],rax
    0x242fcbe: ret
    */
    xp2::unimplemented(0x242fcb0);
}

} // namespace xp2::GameEffects

#include "xp2/GameCore/Diplomacy/Statement/ProposeAction.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291b980
// XP2 pending 0x291b9c0
ProposeAction::~ProposeAction() {
    /* XP2 assembly
    0x291b980: push   rbx
    0x291b981: mov    rbx,rdi
    0x291b984: mov    rax,QWORD PTR [rip+0x11fb735]        # 3b170c0 <vtable for GameCore::Diplomacy::Statement::ProposeAction+0x524b0>
    0x291b98b: add    rax,0x10
    0x291b98f: mov    QWORD PTR [rbx],rax
    0x291b992: mov    rdi,QWORD PTR [rbx+0x38]
    0x291b996: test   rdi,rdi
    0x291b999: je     291b9a1
    0x291b99b: mov    rax,QWORD PTR [rdi]
    0x291b99e: call   QWORD PTR [rax+0x8]
    0x291b9a1: mov    rdi,QWORD PTR [rbx+0x40]
    0x291b9a5: test   rdi,rdi
    0x291b9a8: je     291b9b0
    0x291b9aa: mov    rax,QWORD PTR [rdi]
    0x291b9ad: call   QWORD PTR [rax+0x8]
    0x291b9b0: mov    rdi,rbx
    0x291b9b3: pop    rbx
    0x291b9b4: jmp    1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x291b9c0: ud2
    */
    xp2::unimplemented(0x291b980);
}

} // namespace xp2::GameCore::Diplomacy::Statement

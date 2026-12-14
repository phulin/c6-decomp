#include "xp2/GameCore/Diplomacy/Deal/Manager.hpp"

namespace xp2::GameCore::Diplomacy::Deal {

// XP2 pending 0x2c75ae0
void Manager::Log(const char * pszMessage) {
    /* XP2 assembly
    0x2c75ae0: push   r14
    0x2c75ae2: push   rbx
    0x2c75ae3: push   rax
    0x2c75ae4: mov    r14,rdi
    0x2c75ae7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c75aec: mov    rcx,QWORD PTR [rax]
    0x2c75aef: mov    esi,0x76893986
    0x2c75af4: mov    rdi,rax
    0x2c75af7: call   QWORD PTR [rcx+0x48]
    0x2c75afa: mov    rbx,rax
    0x2c75afd: test   rbx,rbx
    0x2c75b00: je     2c75b28
    0x2c75b02: mov    rax,QWORD PTR [rbx]
    0x2c75b05: mov    rdi,rbx
    0x2c75b08: call   QWORD PTR [rax+0x38]
    0x2c75b0b: test   al,al
    0x2c75b0d: je     2c75b28
    0x2c75b0f: mov    rax,QWORD PTR [rbx]
    0x2c75b12: mov    rax,QWORD PTR [rax+0x90]
    0x2c75b19: mov    rdi,rbx
    0x2c75b1c: mov    rsi,r14
    0x2c75b1f: add    rsp,0x8
    0x2c75b23: pop    rbx
    0x2c75b24: pop    r14
    0x2c75b26: jmp    rax
    0x2c75b28: add    rsp,0x8
    0x2c75b2c: pop    rbx
    0x2c75b2d: pop    r14
    0x2c75b2f: ret
    */
    xp2::unimplemented(0x2c75ae0);
}

// XP2 pending 0x2c75b30
bool Manager::IsLoggingEnabledA() {
    /* XP2 assembly
    0x2c75b30: push   rax
    0x2c75b31: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c75b36: mov    rcx,QWORD PTR [rax]
    0x2c75b39: mov    esi,0x76893986
    0x2c75b3e: mov    rdi,rax
    0x2c75b41: call   QWORD PTR [rcx+0x48]
    0x2c75b44: test   rax,rax
    0x2c75b47: je     2c75b53
    0x2c75b49: mov    rcx,QWORD PTR [rax]
    0x2c75b4c: mov    rdi,rax
    0x2c75b4f: pop    rax
    0x2c75b50: jmp    QWORD PTR [rcx+0x38]
    0x2c75b53: xor    eax,eax
    0x2c75b55: pop    rcx
    0x2c75b56: ret
    */
    xp2::unimplemented(0x2c75b30);
}

// XP2 pending 0x2c75b60
xp2::Type<"GameCore::Diplomacy::Deal::Manager::ILogFile"> * Manager::GetLogFile() {
    /* XP2 assembly
    0x2c75b60: push   rbx
    0x2c75b61: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c75b66: mov    rcx,QWORD PTR [rax]
    0x2c75b69: mov    esi,0x76893986
    0x2c75b6e: mov    rdi,rax
    0x2c75b71: call   QWORD PTR [rcx+0x48]
    0x2c75b74: mov    rbx,rax
    0x2c75b77: test   rbx,rbx
    0x2c75b7a: je     2c75b89
    0x2c75b7c: mov    rax,QWORD PTR [rbx]
    0x2c75b7f: mov    rdi,rbx
    0x2c75b82: call   QWORD PTR [rax+0x38]
    0x2c75b85: test   al,al
    0x2c75b87: jne    2c75b8b
    0x2c75b89: xor    ebx,ebx
    0x2c75b8b: mov    rax,rbx
    0x2c75b8e: pop    rbx
    0x2c75b8f: ret
    */
    xp2::unimplemented(0x2c75b60);
}

} // namespace xp2::GameCore::Diplomacy::Deal

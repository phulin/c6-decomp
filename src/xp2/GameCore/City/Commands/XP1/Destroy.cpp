#include "xp2/GameCore/City/Commands/XP1/Destroy.hpp"

namespace xp2::GameCore::City::Commands::XP1 {

// XP2 pending 0x281ff30
GameCore::City::Commands::XP1::Destroy * Destroy::Create() {
    /* XP2 assembly
    0x281ff30: push   rbp
    0x281ff31: push   r14
    0x281ff33: push   rbx
    0x281ff34: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281ff39: mov    ebp,eax
    0x281ff3b: lea    rdx,[rip+0x6f8ba4]        # 2f18ae6 <typeinfo name for GameCore::City::Commands::XP1::Destroy+0x26>
    0x281ff42: mov    edi,0x10
    0x281ff47: mov    ecx,0x1b
    0x281ff4c: mov    r8d,0x33
    0x281ff52: xor    r9d,r9d
    0x281ff55: mov    esi,ebp
    0x281ff57: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281ff5c: mov    rbx,rax
    0x281ff5f: mov    rdi,rbx
    0x281ff62: call   1f35bc0 <GameCore::City::Commands::XP1::Destroy::Destroy()@plt>
    0x281ff67: mov    rax,rbx
    0x281ff6a: pop    rbx
    0x281ff6b: pop    r14
    0x281ff6d: pop    rbp
    0x281ff6e: ret
    0x281ff6f: mov    r14,rax
    0x281ff72: lea    rdx,[rip+0x6f8b6d]        # 2f18ae6 <typeinfo name for GameCore::City::Commands::XP1::Destroy+0x26>
    0x281ff79: mov    ecx,0x1b
    0x281ff7e: mov    r8d,0x33
    0x281ff84: xor    r9d,r9d
    0x281ff87: mov    rdi,rbx
    0x281ff8a: mov    esi,ebp
    0x281ff8c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x281ff91: mov    rdi,r14
    0x281ff94: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281ff30);
}

// XP2 pending 0x281ffa0
Destroy::Destroy() {
    /* XP2 assembly
    0x281ffa0: push   rbx
    0x281ffa1: mov    rbx,rdi
    0x281ffa4: call   1f702a0 <GameCore::City::Commands::Destroy::Destroy()@plt>
    0x281ffa9: mov    rax,QWORD PTR [rip+0x12fdc88]        # 3b1dc38 <vtable for GameCore::City::Commands::XP1::Destroy+0x638c8>
    0x281ffb0: add    rax,0x10
    0x281ffb4: mov    QWORD PTR [rbx],rax
    0x281ffb7: pop    rbx
    0x281ffb8: ret
    */
    xp2::unimplemented(0x281ffa0);
}

// XP2 pending 0x2820640
Destroy::~Destroy() {
    /* XP2 assembly
    0x2820640: push   rbx
    0x2820641: mov    rbx,rdi
    0x2820644: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x2820649: mov    rdi,rbx
    0x282064c: pop    rbx
    0x282064d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2820640);
}

} // namespace xp2::GameCore::City::Commands::XP1

#include "xp2/GameCore/City/Operations/XP2/Build.hpp"

namespace xp2::GameCore::City::Operations::XP2 {

// XP2 pending 0x2824330
GameCore::City::Operations::XP2::Build * Build::Create() {
    /* XP2 assembly
    0x2824330: push   rbp
    0x2824331: push   r14
    0x2824333: push   rbx
    0x2824334: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2824339: mov    ebp,eax
    0x282433b: lea    rdx,[rip+0x6f4e75]        # 2f191b7 <typeinfo name for GameCore::City::Operations::XP2::Build+0x27>
    0x2824342: mov    edi,0x10
    0x2824347: mov    ecx,0x1d
    0x282434c: mov    r8d,0x33
    0x2824352: xor    r9d,r9d
    0x2824355: mov    esi,ebp
    0x2824357: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x282435c: mov    rbx,rax
    0x282435f: mov    rdi,rbx
    0x2824362: call   1e7c8a0 <GameCore::City::Operations::XP2::Build::Build()@plt>
    0x2824367: mov    rax,rbx
    0x282436a: pop    rbx
    0x282436b: pop    r14
    0x282436d: pop    rbp
    0x282436e: ret
    0x282436f: mov    r14,rax
    0x2824372: lea    rdx,[rip+0x6f4e3e]        # 2f191b7 <typeinfo name for GameCore::City::Operations::XP2::Build+0x27>
    0x2824379: mov    ecx,0x1d
    0x282437e: mov    r8d,0x33
    0x2824384: xor    r9d,r9d
    0x2824387: mov    rdi,rbx
    0x282438a: mov    esi,ebp
    0x282438c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2824391: mov    rdi,r14
    0x2824394: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2824330);
}

// XP2 pending 0x28243a0
Build::Build() {
    /* XP2 assembly
    0x28243a0: push   rbx
    0x28243a1: mov    rbx,rdi
    0x28243a4: call   1f7c3b0 <GameCore::City::Operations::Build::Build()@plt>
    0x28243a9: mov    rax,QWORD PTR [rip+0x12fc438]        # 3b207e8 <vtable for GameCore::City::Operations::XP2::Build+0x65fa8>
    0x28243b0: add    rax,0x10
    0x28243b4: mov    QWORD PTR [rbx],rax
    0x28243b7: mov    DWORD PTR [rbx+0xc],0x2c0f4a46
    0x28243be: pop    rbx
    0x28243bf: ret
    */
    xp2::unimplemented(0x28243a0);
}

// XP2 pending 0x2824720
Build::~Build() {
    /* XP2 assembly
    0x2824720: push   rbx
    0x2824721: mov    rbx,rdi
    0x2824724: call   1e00830 <GameCore::City::Operations::BaseHandler::~BaseHandler()@plt>
    0x2824729: mov    rdi,rbx
    0x282472c: pop    rbx
    0x282472d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2824720);
}

} // namespace xp2::GameCore::City::Operations::XP2

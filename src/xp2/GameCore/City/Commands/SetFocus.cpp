#include "xp2/GameCore/City/Commands/SetFocus.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x28194b0
GameCore::City::Commands::SetFocus * SetFocus::Create() {
    /* XP2 assembly
    0x28194b0: push   rbx
    0x28194b1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28194b6: lea    rdx,[rip+0x6fe27a]        # 2f17737 <typeinfo name for GameCore::City::Commands::BaseHandler+0x27>
    0x28194bd: mov    edi,0x10
    0x28194c2: mov    ecx,0x11
    0x28194c7: mov    r8d,0x33
    0x28194cd: xor    r9d,r9d
    0x28194d0: mov    esi,eax
    0x28194d2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28194d7: mov    rbx,rax
    0x28194da: mov    rdi,rbx
    0x28194dd: call   1fb85a0 <GameCore::City::Commands::SetFocus::SetFocus()@plt>
    0x28194e2: mov    rax,rbx
    0x28194e5: pop    rbx
    0x28194e6: ret
    */
    xp2::unimplemented(0x28194b0);
}

// XP2 pending 0x28194f0
SetFocus::SetFocus() {
    /* XP2 assembly
    0x28194f0: push   rbx
    0x28194f1: mov    rbx,rdi
    0x28194f4: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x28194f9: mov    rax,QWORD PTR [rip+0x12fdd60]        # 3b17260 <vtable for GameCore::City::Commands::SetFocus+0x5dbc0>
    0x2819500: add    rax,0x10
    0x2819504: mov    QWORD PTR [rbx],rax
    0x2819507: mov    DWORD PTR [rbx+0xc],0x8d20552a
    0x281950e: pop    rbx
    0x281950f: ret
    */
    xp2::unimplemented(0x28194f0);
}

// XP2 pending 0x28199f0
SetFocus::~SetFocus() {
    /* XP2 assembly
    0x28199f0: push   rbx
    0x28199f1: mov    rbx,rdi
    0x28199f4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x28199f9: mov    rdi,rbx
    0x28199fc: pop    rbx
    0x28199fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x28199f0);
}

// XP2 pending 0x2819660
xp2::Type<"AutoVariableString"> SetFocus::ClassParameters::toString() const {
    /* XP2 assembly
    0x2819660: push   r14
    0x2819662: push   rbx
    0x2819663: push   rax
    0x2819664: mov    rbx,rsi
    0x2819667: mov    r14,rdi
    0x281966a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281966f: mov    esi,0x80
    0x2819674: mov    rdi,r14
    0x2819677: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281967c: mov    edx,DWORD PTR [rbx+0x8]
    0x281967f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2819682: mov    r8d,DWORD PTR [rbx+0x10]
    0x2819686: movzx  r9d,BYTE PTR [rbx+0x14]
    0x281968b: lea    rsi,[rip+0x6fe106]        # 2f17798 <typeinfo name for GameCore::City::Commands::BaseHandler+0x88>
    0x2819692: xor    eax,eax
    0x2819694: mov    rdi,r14
    0x2819697: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281969c: mov    rax,r14
    0x281969f: add    rsp,0x8
    0x28196a3: pop    rbx
    0x28196a4: pop    r14
    0x28196a6: ret
    0x28196a7: mov    rbx,rax
    0x28196aa: mov    rdi,r14
    0x28196ad: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28196b2: mov    rdi,rbx
    0x28196b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2819660);
}

// XP2 pending 0x28199c0
SetFocus::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x28199c0: push   rbx
    0x28199c1: mov    rbx,rdi
    0x28199c4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28199c9: mov    rdi,rbx
    0x28199cc: pop    rbx
    0x28199cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x28199c0);
}

} // namespace xp2::GameCore::City::Commands

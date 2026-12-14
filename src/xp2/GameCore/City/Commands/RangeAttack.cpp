#include "xp2/GameCore/City/Commands/RangeAttack.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x281ddd0
GameCore::City::Commands::RangeAttack * RangeAttack::Create() {
    /* XP2 assembly
    0x281ddd0: push   rbx
    0x281ddd1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281ddd6: lea    rdx,[rip+0x6fa531]        # 2f1830e <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Purchase::ClassParameters>+0x4e>
    0x281dddd: mov    edi,0x10
    0x281dde2: mov    ecx,0x19
    0x281dde7: mov    r8d,0x33
    0x281dded: xor    r9d,r9d
    0x281ddf0: mov    esi,eax
    0x281ddf2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281ddf7: mov    rbx,rax
    0x281ddfa: mov    rdi,rbx
    0x281ddfd: call   1e9dc70 <GameCore::City::Commands::RangeAttack::RangeAttack()@plt>
    0x281de02: mov    rax,rbx
    0x281de05: pop    rbx
    0x281de06: ret
    */
    xp2::unimplemented(0x281ddd0);
}

// XP2 pending 0x281de10
RangeAttack::RangeAttack() {
    /* XP2 assembly
    0x281de10: push   rbx
    0x281de11: mov    rbx,rdi
    0x281de14: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281de19: mov    rax,QWORD PTR [rip+0x1301738]        # 3b1f558 <vtable for GameCore::City::Commands::RangeAttack+0x656d8>
    0x281de20: add    rax,0x10
    0x281de24: mov    QWORD PTR [rbx],rax
    0x281de27: mov    DWORD PTR [rbx+0xc],0x8abcccc1
    0x281de2e: pop    rbx
    0x281de2f: ret
    */
    xp2::unimplemented(0x281de10);
}

// XP2 pending 0x281e7e0
RangeAttack::~RangeAttack() {
    /* XP2 assembly
    0x281e7e0: push   rbx
    0x281e7e1: mov    rbx,rdi
    0x281e7e4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281e7e9: mov    rdi,rbx
    0x281e7ec: pop    rbx
    0x281e7ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281e7e0);
}

// XP2 pending 0x281ded0
xp2::Type<"AutoVariableString"> RangeAttack::ClassParameters::toString() const {
    /* XP2 assembly
    0x281ded0: push   r14
    0x281ded2: push   rbx
    0x281ded3: push   rax
    0x281ded4: mov    rbx,rsi
    0x281ded7: mov    r14,rdi
    0x281deda: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281dedf: mov    esi,0x80
    0x281dee4: mov    rdi,r14
    0x281dee7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281deec: mov    edx,DWORD PTR [rbx+0x8]
    0x281deef: mov    ecx,DWORD PTR [rbx+0xc]
    0x281def2: mov    r8d,DWORD PTR [rbx+0x10]
    0x281def6: lea    rsi,[rip+0x6fa474]        # 2f18371 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Purchase::ClassParameters>+0xb1>
    0x281defd: xor    eax,eax
    0x281deff: mov    rdi,r14
    0x281df02: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281df07: mov    rax,r14
    0x281df0a: add    rsp,0x8
    0x281df0e: pop    rbx
    0x281df0f: pop    r14
    0x281df11: ret
    0x281df12: mov    rbx,rax
    0x281df15: mov    rdi,r14
    0x281df18: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281df1d: mov    rdi,rbx
    0x281df20: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281ded0);
}

// XP2 pending 0x281e7c0
RangeAttack::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281e7c0: push   rbx
    0x281e7c1: mov    rbx,rdi
    0x281e7c4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281e7c9: mov    rdi,rbx
    0x281e7cc: pop    rbx
    0x281e7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281e7c0);
}

} // namespace xp2::GameCore::City::Commands

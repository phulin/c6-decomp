#include "xp2/GameCore/City/Commands/SwapTileOwner.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x281ead0
GameCore::City::Commands::SwapTileOwner * SwapTileOwner::Create() {
    /* XP2 assembly
    0x281ead0: push   rbx
    0x281ead1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281ead6: lea    rdx,[rip+0x6f9a15]        # 2f184f2 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::RangeAttack::ClassParameters>+0x52>
    0x281eadd: mov    edi,0x10
    0x281eae2: mov    ecx,0x15
    0x281eae7: mov    r8d,0x33
    0x281eaed: xor    r9d,r9d
    0x281eaf0: mov    esi,eax
    0x281eaf2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281eaf7: mov    rbx,rax
    0x281eafa: mov    rdi,rbx
    0x281eafd: call   1ee4040 <GameCore::City::Commands::SwapTileOwner::SwapTileOwner()@plt>
    0x281eb02: mov    rax,rbx
    0x281eb05: pop    rbx
    0x281eb06: ret
    */
    xp2::unimplemented(0x281ead0);
}

// XP2 pending 0x281eb10
SwapTileOwner::SwapTileOwner() {
    /* XP2 assembly
    0x281eb10: push   rbx
    0x281eb11: mov    rbx,rdi
    0x281eb14: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281eb19: mov    rax,QWORD PTR [rip+0x12feab0]        # 3b1d5d0 <vtable for GameCore::City::Commands::SwapTileOwner+0x635e0>
    0x281eb20: add    rax,0x10
    0x281eb24: mov    QWORD PTR [rbx],rax
    0x281eb27: mov    DWORD PTR [rbx+0xc],0xb894d3b7
    0x281eb2e: pop    rbx
    0x281eb2f: ret
    */
    xp2::unimplemented(0x281eb10);
}

// XP2 pending 0x281f0d0
SwapTileOwner::~SwapTileOwner() {
    /* XP2 assembly
    0x281f0d0: push   rbx
    0x281f0d1: mov    rbx,rdi
    0x281f0d4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281f0d9: mov    rdi,rbx
    0x281f0dc: pop    rbx
    0x281f0dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281f0d0);
}

// XP2 pending 0x281ec20
xp2::Type<"AutoVariableString"> SwapTileOwner::ClassParameters::toString() const {
    /* XP2 assembly
    0x281ec20: push   r14
    0x281ec22: push   rbx
    0x281ec23: push   rax
    0x281ec24: mov    rbx,rsi
    0x281ec27: mov    r14,rdi
    0x281ec2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281ec2f: mov    esi,0x80
    0x281ec34: mov    rdi,r14
    0x281ec37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281ec3c: mov    ecx,DWORD PTR [rbx+0x14]
    0x281ec3f: mov    edx,DWORD PTR [rbx+0x8]
    0x281ec42: mov    r8d,DWORD PTR [rbx+0xc]
    0x281ec46: mov    r9d,DWORD PTR [rbx+0x10]
    0x281ec4a: lea    rsi,[rip+0x6f8f31]        # 2f17b82 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0xb2>
    0x281ec51: xor    eax,eax
    0x281ec53: mov    rdi,r14
    0x281ec56: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281ec5b: mov    rax,r14
    0x281ec5e: add    rsp,0x8
    0x281ec62: pop    rbx
    0x281ec63: pop    r14
    0x281ec65: ret
    0x281ec66: mov    rbx,rax
    0x281ec69: mov    rdi,r14
    0x281ec6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281ec71: mov    rdi,rbx
    0x281ec74: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281ec20);
}

// XP2 pending 0x281f0b0
SwapTileOwner::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281f0b0: push   rbx
    0x281f0b1: mov    rbx,rdi
    0x281f0b4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281f0b9: mov    rdi,rbx
    0x281f0bc: pop    rbx
    0x281f0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281f0b0);
}

} // namespace xp2::GameCore::City::Commands

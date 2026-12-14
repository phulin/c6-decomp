#include "xp2/GameCore/City/Commands/Destroy.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x2819af0
void Destroy::Register() {
    /* XP2 assembly
    0x2819af0: push   r14
    0x2819af2: push   rbx
    0x2819af3: push   rax
    0x2819af4: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x2819af9: mov    rbx,rax
    0x2819afc: mov    rax,QWORD PTR [rbx]
    0x2819aff: mov    r14,QWORD PTR [rax+0xb0]
    0x2819b06: call   1ef9cf0 <GameCore::City::Commands::Destroy::Create()@plt>
    0x2819b0b: mov    rdi,rbx
    0x2819b0e: mov    rsi,rax
    0x2819b11: mov    rax,r14
    0x2819b14: add    rsp,0x8
    0x2819b18: pop    rbx
    0x2819b19: pop    r14
    0x2819b1b: jmp    rax
    */
    xp2::unimplemented(0x2819af0);
}

// XP2 pending 0x2819b20
GameCore::City::Commands::Destroy * Destroy::Create() {
    /* XP2 assembly
    0x2819b20: push   rbx
    0x2819b21: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2819b26: lea    rdx,[rip+0x6fde95]        # 2f179c2 <typeinfo name for GameCore::City::Commands::Destroy+0x22>
    0x2819b2d: mov    edi,0x10
    0x2819b32: mov    ecx,0x19
    0x2819b37: mov    r8d,0x33
    0x2819b3d: xor    r9d,r9d
    0x2819b40: mov    esi,eax
    0x2819b42: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2819b47: mov    rbx,rax
    0x2819b4a: mov    rdi,rbx
    0x2819b4d: call   1f702a0 <GameCore::City::Commands::Destroy::Destroy()@plt>
    0x2819b52: mov    rax,rbx
    0x2819b55: pop    rbx
    0x2819b56: ret
    */
    xp2::unimplemented(0x2819b20);
}

// XP2 pending 0x2819b60
Destroy::Destroy() {
    /* XP2 assembly
    0x2819b60: push   rbx
    0x2819b61: mov    rbx,rdi
    0x2819b64: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x2819b69: mov    rax,QWORD PTR [rip+0x12f5bb8]        # 3b0f728 <vtable for GameCore::City::Commands::Destroy+0x55f38>
    0x2819b70: add    rax,0x10
    0x2819b74: mov    QWORD PTR [rbx],rax
    0x2819b77: mov    DWORD PTR [rbx+0xc],0x7b72d9ea
    0x2819b7e: pop    rbx
    0x2819b7f: ret
    */
    xp2::unimplemented(0x2819b60);
}

// XP2 pending 0x281a550
Destroy::~Destroy() {
    /* XP2 assembly
    0x281a550: push   rbx
    0x281a551: mov    rbx,rdi
    0x281a554: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281a559: mov    rdi,rbx
    0x281a55c: pop    rbx
    0x281a55d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281a550);
}

// XP2 pending 0x2819c60
xp2::Type<"AutoVariableString"> Destroy::ClassParameters::toString() const {
    /* XP2 assembly
    0x2819c60: push   r14
    0x2819c62: push   rbx
    0x2819c63: push   rax
    0x2819c64: mov    r14,rsi
    0x2819c67: mov    rbx,rdi
    0x2819c6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2819c6f: mov    esi,0x80
    0x2819c74: mov    rdi,rbx
    0x2819c77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2819c7c: mov    edx,DWORD PTR [r14+0x8]
    0x2819c80: mov    ecx,DWORD PTR [r14+0xc]
    0x2819c84: lea    rsi,[rip+0x6fdd96]        # 2f17a21 <typeinfo name for GameCore::City::Commands::Destroy+0x81>
    0x2819c8b: xor    eax,eax
    0x2819c8d: mov    rdi,rbx
    0x2819c90: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2819c95: mov    rax,rbx
    0x2819c98: add    rsp,0x8
    0x2819c9c: pop    rbx
    0x2819c9d: pop    r14
    0x2819c9f: ret
    0x2819ca0: mov    r14,rax
    0x2819ca3: mov    rdi,rbx
    0x2819ca6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2819cab: mov    rdi,r14
    0x2819cae: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2819c60);
}

// XP2 pending 0x281a530
Destroy::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281a530: push   rbx
    0x281a531: mov    rbx,rdi
    0x281a534: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281a539: mov    rdi,rbx
    0x281a53c: pop    rbx
    0x281a53d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281a530);
}

} // namespace xp2::GameCore::City::Commands

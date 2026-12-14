#include "xp2/GameCore/City/Commands/ManageCitizen.hpp"

namespace xp2::GameCore::City::Commands {

// XP2 pending 0x281a7c0
GameCore::City::Commands::ManageCitizen * ManageCitizen::Create() {
    /* XP2 assembly
    0x281a7c0: push   rbx
    0x281a7c1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281a7c6: lea    rdx,[rip+0x6fd350]        # 2f17b1d <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0x4d>
    0x281a7cd: mov    edi,0x10
    0x281a7d2: mov    ecx,0x19
    0x281a7d7: mov    r8d,0x33
    0x281a7dd: xor    r9d,r9d
    0x281a7e0: mov    esi,eax
    0x281a7e2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281a7e7: mov    rbx,rax
    0x281a7ea: mov    rdi,rbx
    0x281a7ed: call   1ea9390 <GameCore::City::Commands::ManageCitizen::ManageCitizen()@plt>
    0x281a7f2: mov    rax,rbx
    0x281a7f5: pop    rbx
    0x281a7f6: ret
    */
    xp2::unimplemented(0x281a7c0);
}

// XP2 pending 0x281a800
ManageCitizen::ManageCitizen() {
    /* XP2 assembly
    0x281a800: push   rbx
    0x281a801: mov    rbx,rdi
    0x281a804: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281a809: mov    rax,QWORD PTR [rip+0x12f3960]        # 3b0e170 <vtable for GameCore::City::Commands::ManageCitizen+0x54830>
    0x281a810: add    rax,0x10
    0x281a814: mov    QWORD PTR [rbx],rax
    0x281a817: mov    DWORD PTR [rbx+0xc],0x2b759233
    0x281a81e: pop    rbx
    0x281a81f: ret
    */
    xp2::unimplemented(0x281a800);
}

// XP2 pending 0x281ace0
ManageCitizen::~ManageCitizen() {
    /* XP2 assembly
    0x281ace0: push   rbx
    0x281ace1: mov    rbx,rdi
    0x281ace4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281ace9: mov    rdi,rbx
    0x281acec: pop    rbx
    0x281aced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281ace0);
}

// XP2 pending 0x281a930
xp2::Type<"AutoVariableString"> ManageCitizen::ClassParameters::toString() const {
    /* XP2 assembly
    0x281a930: push   r14
    0x281a932: push   rbx
    0x281a933: push   rax
    0x281a934: mov    rbx,rsi
    0x281a937: mov    r14,rdi
    0x281a93a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281a93f: mov    esi,0x80
    0x281a944: mov    rdi,r14
    0x281a947: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281a94c: mov    ecx,DWORD PTR [rbx+0x14]
    0x281a94f: mov    edx,DWORD PTR [rbx+0x8]
    0x281a952: mov    r8d,DWORD PTR [rbx+0xc]
    0x281a956: mov    r9d,DWORD PTR [rbx+0x10]
    0x281a95a: lea    rsi,[rip+0x6fd221]        # 2f17b82 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0xb2>
    0x281a961: xor    eax,eax
    0x281a963: mov    rdi,r14
    0x281a966: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281a96b: mov    rax,r14
    0x281a96e: add    rsp,0x8
    0x281a972: pop    rbx
    0x281a973: pop    r14
    0x281a975: ret
    0x281a976: mov    rbx,rax
    0x281a979: mov    rdi,r14
    0x281a97c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281a981: mov    rdi,rbx
    0x281a984: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281a930);
}

// XP2 pending 0x281acc0
ManageCitizen::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281acc0: push   rbx
    0x281acc1: mov    rbx,rdi
    0x281acc4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281acc9: mov    rdi,rbx
    0x281accc: pop    rbx
    0x281accd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x281acc0);
}

} // namespace xp2::GameCore::City::Commands

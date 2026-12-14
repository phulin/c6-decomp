#include "xp2/GameCore/Game/GrievanceLogItem.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2988a30
xp2::Type<"AutoVariableString"> GrievanceLogItem::toString() const {
    /* XP2 assembly
    0x2988a30: push   rbp
    0x2988a31: push   r15
    0x2988a33: push   r14
    0x2988a35: push   r13
    0x2988a37: push   r12
    0x2988a39: push   rbx
    0x2988a3a: push   rax
    0x2988a3b: mov    r14,rsi
    0x2988a3e: mov    rbx,rdi
    0x2988a41: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2988a46: mov    eax,DWORD PTR [r14]
    0x2988a49: mov    DWORD PTR [rsp+0x4],eax
    0x2988a4d: mov    eax,DWORD PTR [r14+0x4]
    0x2988a51: mov    DWORD PTR [rsp],eax
    0x2988a54: mov    r12d,DWORD PTR [r14+0x8]
    0x2988a58: mov    r13d,DWORD PTR [r14+0xc]
    0x2988a5c: lea    rdi,[r14+0x10]
    0x2988a60: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2988a65: mov    r15,rax
    0x2988a68: add    r14,0x18
    0x2988a6c: mov    rdi,r14
    0x2988a6f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2988a74: mov    rbp,rax
    0x2988a77: lea    rsi,[rip+0x5afa31]        # 2f384af <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x90f>
    0x2988a7e: mov    eax,0x0
    0x2988a83: mov    rdi,rbx
    0x2988a86: mov    edx,DWORD PTR [rsp+0x4]
    0x2988a8a: mov    ecx,DWORD PTR [rsp]
    0x2988a8d: mov    r8d,r12d
    0x2988a90: mov    r9d,r13d
    0x2988a93: push   rbp
    0x2988a94: push   r15
    0x2988a96: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2988a9b: add    rsp,0x10
    0x2988a9f: mov    rax,rbx
    0x2988aa2: add    rsp,0x8
    0x2988aa6: pop    rbx
    0x2988aa7: pop    r12
    0x2988aa9: pop    r13
    0x2988aab: pop    r14
    0x2988aad: pop    r15
    0x2988aaf: pop    rbp
    0x2988ab0: ret
    0x2988ab1: mov    rbp,rax
    0x2988ab4: mov    rdi,rbx
    0x2988ab7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2988abc: mov    rdi,rbp
    0x2988abf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2988a30);
}

// XP2 pending 0x298a660
GrievanceLogItem::~GrievanceLogItem() {
    /* XP2 assembly
    0x298a660: push   rbx
    0x298a661: mov    rbx,rdi
    0x298a664: lea    rdi,[rbx+0x18]
    0x298a668: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298a66d: add    rbx,0x10
    0x298a671: mov    rdi,rbx
    0x298a674: pop    rbx
    0x298a675: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x298a660);
}

} // namespace xp2::GameCore::Game

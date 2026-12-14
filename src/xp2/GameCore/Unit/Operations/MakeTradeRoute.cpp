#include "xp2/GameCore/Unit/Operations/MakeTradeRoute.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da11a0
MakeTradeRoute::~MakeTradeRoute() {
    /* XP2 assembly
    0x2da11a0: push   rbx
    0x2da11a1: mov    rbx,rdi
    0x2da11a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da11a9: mov    rdi,rbx
    0x2da11ac: pop    rbx
    0x2da11ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da11a0);
}

// XP2 pending 0x2da05f0
xp2::Type<"AutoVariableString"> MakeTradeRoute::ClassParameters::toString() const {
    /* XP2 assembly
    0x2da05f0: push   rbp
    0x2da05f1: push   r14
    0x2da05f3: push   rbx
    0x2da05f4: mov    rbx,rsi
    0x2da05f7: mov    r14,rdi
    0x2da05fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da05ff: mov    esi,0x80
    0x2da0604: mov    rdi,r14
    0x2da0607: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da060c: mov    ebp,DWORD PTR [rbx+0x1c]
    0x2da060f: mov    edi,ebp
    0x2da0611: call   1e3bf90 <GameCore::Types::GetName(GameCore::ResourceTypes)@plt>
    0x2da0616: mov    rcx,rax
    0x2da0619: mov    r10d,DWORD PTR [rbx+0x8]
    0x2da061d: mov    r8d,DWORD PTR [rbx+0xc]
    0x2da0621: mov    r9d,DWORD PTR [rbx+0x10]
    0x2da0625: mov    r11d,DWORD PTR [rbx+0x14]
    0x2da0629: mov    ebx,DWORD PTR [rbx+0x18]
    0x2da062c: sub    rsp,0x8
    0x2da0630: lea    rsi,[rip+0x1f5e13]        # 2f9644a <typeinfo name for GameCore::Unit::Operations::LaunchInquisition+0x9a>
    0x2da0637: mov    eax,0x0
    0x2da063c: mov    rdi,r14
    0x2da063f: mov    edx,ebp
    0x2da0641: push   r10
    0x2da0643: push   rbx
    0x2da0644: push   r11
    0x2da0646: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da064b: add    rsp,0x20
    0x2da064f: mov    rax,r14
    0x2da0652: pop    rbx
    0x2da0653: pop    r14
    0x2da0655: pop    rbp
    0x2da0656: ret
    0x2da0657: mov    rbx,rax
    0x2da065a: mov    rdi,r14
    0x2da065d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da0662: mov    rdi,rbx
    0x2da0665: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da05f0);
}

// XP2 pending 0x2da1180
MakeTradeRoute::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2da1180: push   rbx
    0x2da1181: mov    rbx,rdi
    0x2da1184: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2da1189: mov    rdi,rbx
    0x2da118c: pop    rbx
    0x2da118d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da1180);
}

} // namespace xp2::GameCore::Unit::Operations

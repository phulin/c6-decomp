#include "xp2/GameEffects/Requirements/PlotImprovedResourceClassTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2641530
void PlotImprovedResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2641530: ret
    */
    xp2::unimplemented(0x2641530);
}

// XP2 pending 0x2641a90
// XP2 pending 0x2641bc0
PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    /* XP2 assembly
    0x2641a90: push   rbp
    0x2641a91: push   r15
    0x2641a93: push   r14
    0x2641a95: push   r13
    0x2641a97: push   r12
    0x2641a99: push   rbx
    0x2641a9a: push   rax
    0x2641a9b: mov    rbx,rdi
    0x2641a9e: mov    rax,QWORD PTR [rip+0x14c9dbb]        # 3b0b860 <vtable for GameEffects::Requirements::PlotImprovedResourceClassTypeMatches+0x624c0>
    0x2641aa5: add    rax,0x10
    0x2641aa9: mov    QWORD PTR [rbx],rax
    0x2641aac: lea    rdi,[rbx+0xb8]
    0x2641ab3: mov    QWORD PTR [rsp],rdi
    0x2641ab7: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641abc: lea    r15,[rbx+0xc8]
    0x2641ac3: mov    rdi,r15
    0x2641ac6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641acb: lea    r12,[rbx+0xd8]
    0x2641ad2: mov    rdi,r12
    0x2641ad5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641ada: lea    r13,[rbx+0xe8]
    0x2641ae1: mov    rdi,r13
    0x2641ae4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641ae9: lea    rbp,[rbx+0xf8]
    0x2641af0: mov    rdi,rbp
    0x2641af3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641af8: lea    r14,[rbx+0x108]
    0x2641aff: mov    rdi,r14
    0x2641b02: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641b07: mov    rdi,r14
    0x2641b0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b0f: mov    rdi,rbp
    0x2641b12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b17: mov    rdi,r13
    0x2641b1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b1f: mov    rdi,r12
    0x2641b22: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b27: mov    rdi,r15
    0x2641b2a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b2f: mov    rdi,QWORD PTR [rsp]
    0x2641b33: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b38: lea    rdi,[rbx+0xa0]
    0x2641b3f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2641b44: mov    rdi,rbx
    0x2641b47: add    rsp,0x8
    0x2641b4b: pop    rbx
    0x2641b4c: pop    r12
    0x2641b4e: pop    r13
    0x2641b50: pop    r14
    0x2641b52: pop    r15
    0x2641b54: pop    rbp
    0x2641b55: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2641b5a: mov    r15,rax
    0x2641b5d: lea    rdi,[rbx+0x108]
    0x2641b64: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b69: lea    rdi,[rbx+0xf8]
    0x2641b70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b75: lea    rdi,[rbx+0xe8]
    0x2641b7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b81: lea    rdi,[rbx+0xd8]
    0x2641b88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b8d: lea    rdi,[rbx+0xc8]
    0x2641b94: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b99: mov    rdi,QWORD PTR [rsp]
    0x2641b9d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641ba2: lea    rdi,[rbx+0xa0]
    0x2641ba9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2641bae: mov    rdi,rbx
    0x2641bb1: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2641bb6: mov    rdi,r15
    0x2641bb9: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2641bc0: push   rbx
    0x2641bc1: mov    rbx,rdi
    0x2641bc4: call   1f64da0 <GameEffects::Requirements::PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches()@plt>
    0x2641bc9: mov    rdi,rbx
    0x2641bcc: pop    rbx
    0x2641bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2641a90);
}

} // namespace xp2::GameEffects::Requirements

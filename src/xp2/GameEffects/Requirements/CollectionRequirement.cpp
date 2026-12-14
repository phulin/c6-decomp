#include "xp2/GameEffects/Requirements/CollectionRequirement.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2339540
// XP2 pending 0x23f8980
CollectionRequirement::~CollectionRequirement() {
    /* XP2 assembly
    0x2339540: ud2
    */
    /* XP2 assembly
    0x23f8980: push   r15
    0x23f8982: push   r14
    0x23f8984: push   r12
    0x23f8986: push   rbx
    0x23f8987: push   rax
    0x23f8988: mov    r12,rdi
    0x23f898b: mov    rax,QWORD PTR [rip+0x17102ce]        # 3b08c60 <vtable for GameEffects::Requirements::CollectionRequirement+0xe03e0>
    0x23f8992: add    rax,0x10
    0x23f8996: mov    QWORD PTR [r12],rax
    0x23f899a: lea    r14,[r12+0xe0]
    0x23f89a2: mov    rbx,QWORD PTR [r12+0xe0]
    0x23f89aa: mov    r15,QWORD PTR [r12+0xe8]
    0x23f89b2: cmp    rbx,r15
    0x23f89b5: je     23f89e4
    0x23f89b7: sub    r15,rbx
    0x23f89ba: add    rbx,0x20
    0x23f89be: xchg   ax,ax
    0x23f89c0: mov    rdi,QWORD PTR [rbx-0x10]
    0x23f89c4: test   rdi,rdi
    0x23f89c7: je     23f89da
    0x23f89c9: mov    rax,QWORD PTR [rdi]
    0x23f89cc: call   QWORD PTR [rax+0x78]
    0x23f89cf: mov    rcx,QWORD PTR [rax]
    0x23f89d2: mov    rdi,rax
    0x23f89d5: mov    rsi,rbx
    0x23f89d8: call   QWORD PTR [rcx]
    0x23f89da: add    rbx,0x30
    0x23f89de: add    r15,0xffffffffffffffd0
    0x23f89e2: jne    23f89c0
    0x23f89e4: lea    r15,[r12+0xd0]
    0x23f89ec: mov    rdi,QWORD PTR [r12+0xd0]
    0x23f89f4: test   rdi,rdi
    0x23f89f7: je     23f8a28
    0x23f89f9: mov    rax,QWORD PTR [rdi]
    0x23f89fc: call   QWORD PTR [rax+0x18]
    0x23f89ff: mov    rcx,QWORD PTR [rax]
    0x23f8a02: lea    rsi,[r12+0x88]
    0x23f8a0a: mov    rdi,rax
    0x23f8a0d: call   QWORD PTR [rcx]
    0x23f8a0f: mov    rdi,QWORD PTR [r15]
    0x23f8a12: mov    rax,QWORD PTR [rdi]
    0x23f8a15: call   QWORD PTR [rax+0x20]
    0x23f8a18: mov    rcx,QWORD PTR [rax]
    0x23f8a1b: lea    rsi,[r12+0x98]
    0x23f8a23: mov    rdi,rax
    0x23f8a26: call   QWORD PTR [rcx]
    0x23f8a28: mov    rdi,r14
    0x23f8a2b: call   1f040a0 <std::__1::__vector_base<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > >::~__vector_base()@plt>
    0x23f8a30: mov    rdi,r15
    0x23f8a33: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x23f8a38: lea    rdi,[r12+0xb8]
    0x23f8a40: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f8a45: lea    rdi,[r12+0x98]
    0x23f8a4d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8a52: lea    rdi,[r12+0x88]
    0x23f8a5a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8a5f: mov    rdi,r12
    0x23f8a62: add    rsp,0x8
    0x23f8a66: pop    rbx
    0x23f8a67: pop    r12
    0x23f8a69: pop    r14
    0x23f8a6b: pop    r15
    0x23f8a6d: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8a72: jmp    23f8a74
    0x23f8a74: mov    rbx,rax
    0x23f8a77: mov    rdi,r14
    0x23f8a7a: call   1f040a0 <std::__1::__vector_base<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > >::~__vector_base()@plt>
    0x23f8a7f: lea    rdi,[r12+0xd0]
    0x23f8a87: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x23f8a8c: lea    rdi,[r12+0xb8]
    0x23f8a94: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f8a99: lea    rdi,[r12+0x98]
    0x23f8aa1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8aa6: lea    rdi,[r12+0x88]
    0x23f8aae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8ab3: mov    rdi,r12
    0x23f8ab6: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8abb: mov    rdi,rbx
    0x23f8abe: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2339540);
}

} // namespace xp2::GameEffects::Requirements

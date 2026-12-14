#include "xp2/GameEffects/Requirements/PlayerHasGoldenAge.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23bd540
const char * PlayerHasGoldenAge::GetTypeName() {
    /* XP2 assembly
    0x23bd540: lea    rax,[rip+0xa56d89]        # 2e142d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2820>
    0x23bd547: ret
    */
    xp2::unimplemented(0x23bd540);
}

// XP2 pending 0x23bd550
void PlayerHasGoldenAge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd550: ret
    */
    xp2::unimplemented(0x23bd550);
}

// XP2 pending 0x23bd610
// XP2 pending 0x23bd670
PlayerHasGoldenAge::~PlayerHasGoldenAge() {
    /* XP2 assembly
    0x23bd610: push   r15
    0x23bd612: push   r14
    0x23bd614: push   rbx
    0x23bd615: mov    rbx,rdi
    0x23bd618: mov    rax,QWORD PTR [rip+0x1756eb9]        # 3b144d8 <vtable for GameEffects::Requirements::PlayerHasGoldenAge+0xe0768>
    0x23bd61f: add    rax,0x10
    0x23bd623: mov    QWORD PTR [rbx],rax
    0x23bd626: lea    r14,[rbx+0x88]
    0x23bd62d: mov    rdi,r14
    0x23bd630: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bd635: mov    rdi,r14
    0x23bd638: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd63d: mov    rdi,rbx
    0x23bd640: pop    rbx
    0x23bd641: pop    r14
    0x23bd643: pop    r15
    0x23bd645: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd64a: mov    r15,rax
    0x23bd64d: mov    rdi,r14
    0x23bd650: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd655: mov    rdi,rbx
    0x23bd658: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd65d: mov    rdi,r15
    0x23bd660: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bd670: push   rbx
    0x23bd671: mov    rbx,rdi
    0x23bd674: call   1efa980 <GameEffects::Requirements::PlayerHasGoldenAge::~PlayerHasGoldenAge()@plt>
    0x23bd679: mov    rdi,rbx
    0x23bd67c: pop    rbx
    0x23bd67d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bd610);
}

} // namespace xp2::GameEffects::Requirements

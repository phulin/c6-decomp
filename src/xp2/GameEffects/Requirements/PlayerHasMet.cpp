#include "xp2/GameEffects/Requirements/PlayerHasMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2383580
const char * PlayerHasMet::GetTypeName() {
    /* XP2 assembly
    0x2383580: lea    rax,[rip+0xb1927e]        # 2e9c805 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x70d5>
    0x2383587: ret
    */
    xp2::unimplemented(0x2383580);
}

// XP2 pending 0x2383590
void PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2383590: ret
    */
    xp2::unimplemented(0x2383590);
}

// XP2 pending 0x2383650
// XP2 pending 0x23836b0
PlayerHasMet::~PlayerHasMet() {
    /* XP2 assembly
    0x2383650: push   r15
    0x2383652: push   r14
    0x2383654: push   rbx
    0x2383655: mov    rbx,rdi
    0x2383658: mov    rax,QWORD PTR [rip+0x1789d29]        # 3b0d388 <vtable for GameEffects::Requirements::PlayerHasMet+0xe0768>
    0x238365f: add    rax,0x10
    0x2383663: mov    QWORD PTR [rbx],rax
    0x2383666: lea    r14,[rbx+0x88]
    0x238366d: mov    rdi,r14
    0x2383670: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2383675: mov    rdi,r14
    0x2383678: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238367d: mov    rdi,rbx
    0x2383680: pop    rbx
    0x2383681: pop    r14
    0x2383683: pop    r15
    0x2383685: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238368a: mov    r15,rax
    0x238368d: mov    rdi,r14
    0x2383690: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383695: mov    rdi,rbx
    0x2383698: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238369d: mov    rdi,r15
    0x23836a0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23836b0: push   rbx
    0x23836b1: mov    rbx,rdi
    0x23836b4: call   1eccb50 <GameEffects::Requirements::PlayerHasMet::~PlayerHasMet()@plt>
    0x23836b9: mov    rdi,rbx
    0x23836bc: pop    rbx
    0x23836bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2383650);
}

} // namespace xp2::GameEffects::Requirements

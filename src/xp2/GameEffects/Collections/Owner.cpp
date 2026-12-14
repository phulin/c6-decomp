#include "xp2/GameEffects/Collections/Owner.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2326fa0
const char * Owner::GetTypeName() {
    /* XP2 assembly
    0x2326fa0: lea    rax,[rip+0xaecdaa]        # 2e13d51 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22a1>
    0x2326fa7: ret
    */
    xp2::unimplemented(0x2326fa0);
}

// XP2 pending 0x2326fb0
void Owner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2326fb0: ret
    */
    xp2::unimplemented(0x2326fb0);
}

// XP2 pending 0x24309c0
Owner::~Owner() {
    /* XP2 assembly
    0x24309c0: push   rbx
    0x24309c1: mov    rbx,rdi
    0x24309c4: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24309c9: mov    rdi,rbx
    0x24309cc: pop    rbx
    0x24309cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24309c0);
}

// XP2 pending 0x243e8c0
Owner::Owner() {
    /* XP2 assembly
    0x243e8c0: push   rbx
    0x243e8c1: mov    rbx,rdi
    0x243e8c4: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x243e8c9: mov    rax,QWORD PTR [rip+0x16ccd08]        # 3b0b5d8 <vtable for GameEffects::Collections::Owner+0xd3018>
    0x243e8d0: add    rax,0x10
    0x243e8d4: mov    QWORD PTR [rbx],rax
    0x243e8d7: pop    rbx
    0x243e8d8: ret
    */
    xp2::unimplemented(0x243e8c0);
}

} // namespace xp2::GameEffects::Collections

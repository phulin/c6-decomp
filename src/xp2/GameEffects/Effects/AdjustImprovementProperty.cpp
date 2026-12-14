#include "xp2/GameEffects/Effects/AdjustImprovementProperty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d810
const char * AdjustImprovementProperty::GetTypeName() {
    /* XP2 assembly
    0x234d810: lea    rax,[rip+0xac4f12]        # 2e12729 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc79>
    0x234d817: ret
    */
    xp2::unimplemented(0x234d810);
}

// XP2 pending 0x234d820
void AdjustImprovementProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d820: ret
    */
    xp2::unimplemented(0x234d820);
}

// XP2 pending 0x2431ee0
AdjustImprovementProperty::~AdjustImprovementProperty() {
    /* XP2 assembly
    0x2431ee0: push   rbx
    0x2431ee1: mov    rbx,rdi
    0x2431ee4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ee9: mov    rdi,rbx
    0x2431eec: pop    rbx
    0x2431eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ee0);
}

// XP2 pending 0x2490b80
AdjustImprovementProperty::AdjustImprovementProperty() {
    /* XP2 assembly
    0x2490b80: push   rbx
    0x2490b81: mov    rbx,rdi
    0x2490b84: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2490b89: mov    rax,QWORD PTR [rip+0x1685448]        # 3b15fd8 <vtable for GameEffects::Effects::AdjustImprovementProperty+0xd7cd0>
    0x2490b90: add    rax,0x10
    0x2490b94: mov    QWORD PTR [rbx],rax
    0x2490b97: pop    rbx
    0x2490b98: ret
    */
    xp2::unimplemented(0x2490b80);
}

} // namespace xp2::GameEffects::Effects

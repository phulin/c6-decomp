#include "xp2/GameEffects/Effects/TriggerGameMechanic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2371a70
void TriggerGameMechanic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2371a70: push   rax
    0x2371a71: lea    rsi,[rip+0xb29e5f]        # 2e9b8d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x61a7>
    0x2371a78: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2371a7d: lea    rsi,[rip+0xc0dfd9]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x2371a84: mov    rdi,rax
    0x2371a87: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2371a8c: mov    rdi,rax
    0x2371a8f: pop    rax
    0x2371a90: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x2371a70);
}

// XP2 pending 0x2434de0
// XP2 pending 0x2434e10
TriggerGameMechanic::~TriggerGameMechanic() {
    /* XP2 assembly
    0x2434de0: push   rbx
    0x2434de1: mov    rbx,rdi
    0x2434de4: mov    rax,QWORD PTR [rip+0x16d75d5]        # 3b0c3c0 <vtable for GameEffects::Effects::TriggerGameMechanic+0xc19e8>
    0x2434deb: add    rax,0x10
    0x2434def: mov    QWORD PTR [rbx],rax
    0x2434df2: lea    rdi,[rbx+0x8]
    0x2434df6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2434dfb: mov    rdi,rbx
    0x2434dfe: pop    rbx
    0x2434dff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2434e10: push   rbx
    0x2434e11: mov    rbx,rdi
    0x2434e14: call   1f910c0 <GameEffects::Effects::TriggerGameMechanic::~TriggerGameMechanic()@plt>
    0x2434e19: mov    rdi,rbx
    0x2434e1c: pop    rbx
    0x2434e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434de0);
}

// XP2 pending 0x24fb2f0
TriggerGameMechanic::TriggerGameMechanic() {
    /* XP2 assembly
    0x24fb2f0: push   r14
    0x24fb2f2: push   rbx
    0x24fb2f3: push   rax
    0x24fb2f4: mov    rbx,rdi
    0x24fb2f7: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x24fb2fc: mov    rax,QWORD PTR [rip+0x16110bd]        # 3b0c3c0 <vtable for GameEffects::Effects::TriggerGameMechanic+0xc19e8>
    0x24fb303: add    rax,0x10
    0x24fb307: mov    QWORD PTR [rbx],rax
    0x24fb30a: lea    rdi,[rbx+0x8]
    0x24fb30e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x24fb313: add    rsp,0x8
    0x24fb317: pop    rbx
    0x24fb318: pop    r14
    0x24fb31a: ret
    0x24fb31b: mov    r14,rax
    0x24fb31e: mov    rdi,rbx
    0x24fb321: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24fb326: mov    rdi,r14
    0x24fb329: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24fb2f0);
}

} // namespace xp2::GameEffects::Effects

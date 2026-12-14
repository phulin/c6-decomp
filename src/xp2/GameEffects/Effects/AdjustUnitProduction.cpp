#include "xp2/GameEffects/Effects/AdjustUnitProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235a210
const char * AdjustUnitProduction::GetTypeName() {
    /* XP2 assembly
    0x235a210: lea    rax,[rip+0xab9259]        # 2e13470 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19c0>
    0x235a217: ret
    */
    xp2::unimplemented(0x235a210);
}

// XP2 pending 0x235a220
void AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a220: ret
    */
    xp2::unimplemented(0x235a220);
}

// XP2 pending 0x235a810
void AdjustUnitProduction::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235a810: ret
    */
    xp2::unimplemented(0x235a810);
}

// XP2 pending 0x235a820
bool AdjustUnitProduction::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x235a820: xor    eax,eax
    0x235a822: ret
    */
    xp2::unimplemented(0x235a820);
}

// XP2 pending 0x235a830
bool AdjustUnitProduction::GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const {
    /* XP2 assembly
    0x235a830: xor    eax,eax
    0x235a832: ret
    */
    xp2::unimplemented(0x235a830);
}

// XP2 pending 0x2433520
// XP2 pending 0x2433550
AdjustUnitProduction::~AdjustUnitProduction() {
    /* XP2 assembly
    0x2433520: push   rbx
    0x2433521: mov    rbx,rdi
    0x2433524: mov    rax,QWORD PTR [rip+0x16d8d7d]        # 3b0c2a8 <vtable for GameEffects::Effects::AdjustUnitProduction+0xc7f10>
    0x243352b: add    rax,0x10
    0x243352f: mov    QWORD PTR [rbx],rax
    0x2433532: lea    rdi,[rbx+0x20]
    0x2433536: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243353b: add    rbx,0x8
    0x243353f: mov    rdi,rbx
    0x2433542: pop    rbx
    0x2433543: jmp    1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    /* XP2 assembly
    0x2433550: push   rbx
    0x2433551: mov    rbx,rdi
    0x2433554: call   1ec0030 <GameEffects::Effects::AdjustUnitProduction::~AdjustUnitProduction()@plt>
    0x2433559: mov    rdi,rbx
    0x243355c: pop    rbx
    0x243355d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433520);
}

// XP2 pending 0x24c59c0
AdjustUnitProduction::AdjustUnitProduction() {
    /* XP2 assembly
    0x24c59c0: push   r14
    0x24c59c2: push   rbx
    0x24c59c3: push   rax
    0x24c59c4: mov    rbx,rdi
    0x24c59c7: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24c59cc: mov    rax,QWORD PTR [rip+0x16468d5]        # 3b0c2a8 <vtable for GameEffects::Effects::AdjustUnitProduction+0xc7f10>
    0x24c59d3: add    rax,0x10
    0x24c59d7: mov    QWORD PTR [rbx],rax
    0x24c59da: lea    r14,[rbx+0x8]
    0x24c59de: mov    rdi,r14
    0x24c59e1: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c59e6: add    rbx,0x20
    0x24c59ea: mov    rdi,rbx
    0x24c59ed: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c59f2: add    rsp,0x8
    0x24c59f6: pop    rbx
    0x24c59f7: pop    r14
    0x24c59f9: ret
    0x24c59fa: mov    rbx,rax
    0x24c59fd: mov    rdi,r14
    0x24c5a00: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24c5a05: mov    rdi,rbx
    0x24c5a08: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24c59c0);
}

} // namespace xp2::GameEffects::Effects

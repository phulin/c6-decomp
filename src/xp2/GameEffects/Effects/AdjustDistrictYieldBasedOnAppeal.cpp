#include "xp2/GameEffects/Effects/AdjustDistrictYieldBasedOnAppeal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4c20
const char * AdjustDistrictYieldBasedOnAppeal::GetTypeName() {
    /* XP2 assembly
    0x23a4c20: lea    rax,[rip+0xa6d7db]        # 2e12402 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x952>
    0x23a4c27: ret
    */
    xp2::unimplemented(0x23a4c20);
}

// XP2 pending 0x23a4c30
void AdjustDistrictYieldBasedOnAppeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4c30: ret
    */
    xp2::unimplemented(0x23a4c30);
}

// XP2 pending 0x2435e00
// XP2 pending 0x2435e30
AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal() {
    /* XP2 assembly
    0x2435e00: push   rbx
    0x2435e01: mov    rbx,rdi
    0x2435e04: mov    rax,QWORD PTR [rip+0x16d10cd]        # 3b06ed8 <vtable for GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal+0xb55c0>
    0x2435e0b: add    rax,0x10
    0x2435e0f: mov    QWORD PTR [rbx],rax
    0x2435e12: lea    rdi,[rbx+0x20]
    0x2435e16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2435e1b: mov    rdi,rbx
    0x2435e1e: pop    rbx
    0x2435e1f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2435e30: push   rbx
    0x2435e31: mov    rbx,rdi
    0x2435e34: call   1e1d050 <GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal::~AdjustDistrictYieldBasedOnAppeal()@plt>
    0x2435e39: mov    rdi,rbx
    0x2435e3c: pop    rbx
    0x2435e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435e00);
}

// XP2 pending 0x2582490
AdjustDistrictYieldBasedOnAppeal::AdjustDistrictYieldBasedOnAppeal() {
    /* XP2 assembly
    0x2582490: push   r14
    0x2582492: push   rbx
    0x2582493: push   rax
    0x2582494: mov    rbx,rdi
    0x2582497: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x258249c: mov    rax,QWORD PTR [rip+0x1584a35]        # 3b06ed8 <vtable for GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal+0xb55c0>
    0x25824a3: add    rax,0x10
    0x25824a7: mov    QWORD PTR [rbx],rax
    0x25824aa: lea    rdi,[rbx+0x20]
    0x25824ae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x25824b3: add    rsp,0x8
    0x25824b7: pop    rbx
    0x25824b8: pop    r14
    0x25824ba: ret
    0x25824bb: mov    r14,rax
    0x25824be: mov    rdi,rbx
    0x25824c1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25824c6: mov    rdi,r14
    0x25824c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2582490);
}

} // namespace xp2::GameEffects::Effects

#include "xp2/GameEffects/Collections/OwnerCity.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2340c10
void OwnerCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2340c10: push   rbx
    0x2340c11: mov    rbx,rdi
    0x2340c14: lea    rsi,[rip+0xb56192]        # 2e96dad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x167d>
    0x2340c1b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2340c20: mov    rdi,rbx
    0x2340c23: pop    rbx
    0x2340c24: jmp    1e04f70 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::ICityInterface>()@plt>
    */
    xp2::unimplemented(0x2340c10);
}

// XP2 pending 0x2430d20
// XP2 pending 0x2430d50
OwnerCity::~OwnerCity() {
    /* XP2 assembly
    0x2430d20: push   rbx
    0x2430d21: mov    rbx,rdi
    0x2430d24: mov    rax,QWORD PTR [rip+0x16eae8d]        # 3b1bbb8 <vtable for GameEffects::Collections::OwnerCity+0xe2710>
    0x2430d2b: add    rax,0x10
    0x2430d2f: mov    QWORD PTR [rbx],rax
    0x2430d32: lea    rdi,[rbx+0x58]
    0x2430d36: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2430d3b: mov    rdi,rbx
    0x2430d3e: pop    rbx
    0x2430d3f: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    */
    /* XP2 assembly
    0x2430d50: push   rbx
    0x2430d51: mov    rbx,rdi
    0x2430d54: call   1f05990 <GameEffects::Collections::OwnerCity::~OwnerCity()@plt>
    0x2430d59: mov    rdi,rbx
    0x2430d5c: pop    rbx
    0x2430d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430d20);
}

// XP2 pending 0x2460600
OwnerCity::OwnerCity() {
    /* XP2 assembly
    0x2460600: push   rbx
    0x2460601: mov    rbx,rdi
    0x2460604: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2460609: mov    rax,QWORD PTR [rip+0x16bb5a8]        # 3b1bbb8 <vtable for GameEffects::Collections::OwnerCity+0xe2710>
    0x2460610: add    rax,0x10
    0x2460614: mov    QWORD PTR [rbx],rax
    0x2460617: xorps  xmm0,xmm0
    0x246061a: movups XMMWORD PTR [rbx+0x58],xmm0
    0x246061e: pop    rbx
    0x246061f: ret
    */
    xp2::unimplemented(0x2460600);
}

} // namespace xp2::GameEffects::Collections

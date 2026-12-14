#include "xp2/GameEffects/Effects/ImprovementAdjacency.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236f690
const char * ImprovementAdjacency::GetTypeName() {
    /* XP2 assembly
    0x236f690: lea    rax,[rip+0xb2be18]        # 2e9b4af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d7f>
    0x236f697: ret
    */
    xp2::unimplemented(0x236f690);
}

// XP2 pending 0x236f6a0
void ImprovementAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f6a0: ret
    */
    xp2::unimplemented(0x236f6a0);
}

// XP2 pending 0x2434af0
// XP2 pending 0x2434b20
ImprovementAdjacency::~ImprovementAdjacency() {
    /* XP2 assembly
    0x2434af0: push   rbx
    0x2434af1: mov    rbx,rdi
    0x2434af4: mov    rax,QWORD PTR [rip+0x16d1645]        # 3b06140 <vtable for GameEffects::Effects::ImprovementAdjacency+0xbc458>
    0x2434afb: add    rax,0x10
    0x2434aff: mov    QWORD PTR [rbx],rax
    0x2434b02: lea    rdi,[rbx+0x20]
    0x2434b06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2434b0b: mov    rdi,rbx
    0x2434b0e: pop    rbx
    0x2434b0f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2434b20: push   rbx
    0x2434b21: mov    rbx,rdi
    0x2434b24: call   1ea7b60 <GameEffects::Effects::ImprovementAdjacency::~ImprovementAdjacency()@plt>
    0x2434b29: mov    rdi,rbx
    0x2434b2c: pop    rbx
    0x2434b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434af0);
}

// XP2 pending 0x24f4630
ImprovementAdjacency::ImprovementAdjacency() {
    /* XP2 assembly
    0x24f4630: push   r14
    0x24f4632: push   rbx
    0x24f4633: push   rax
    0x24f4634: mov    rbx,rdi
    0x24f4637: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f463c: mov    rax,QWORD PTR [rip+0x1611afd]        # 3b06140 <vtable for GameEffects::Effects::ImprovementAdjacency+0xbc458>
    0x24f4643: add    rax,0x10
    0x24f4647: mov    QWORD PTR [rbx],rax
    0x24f464a: lea    rdi,[rbx+0x20]
    0x24f464e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x24f4653: add    rsp,0x8
    0x24f4657: pop    rbx
    0x24f4658: pop    r14
    0x24f465a: ret
    0x24f465b: mov    r14,rax
    0x24f465e: mov    rdi,rbx
    0x24f4661: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24f4666: mov    rdi,r14
    0x24f4669: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24f4630);
}

} // namespace xp2::GameEffects::Effects

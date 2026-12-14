#include "xp2/GameEffects/Effects/AdjustBuildingProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344f80
const char * AdjustBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x2344f80: lea    rax,[rip+0xaccca7]        # 2e11c2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17e>
    0x2344f87: ret
    */
    xp2::unimplemented(0x2344f80);
}

// XP2 pending 0x2344f90
void AdjustBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344f90: ret
    */
    xp2::unimplemented(0x2344f90);
}

// XP2 pending 0x2431050
// XP2 pending 0x2431080
AdjustBuildingProduction::~AdjustBuildingProduction() {
    /* XP2 assembly
    0x2431050: push   rbx
    0x2431051: mov    rbx,rdi
    0x2431054: mov    rax,QWORD PTR [rip+0x16ee975]        # 3b1f9d0 <vtable for GameEffects::Effects::AdjustBuildingProduction+0xe5618>
    0x243105b: add    rax,0x10
    0x243105f: mov    QWORD PTR [rbx],rax
    0x2431062: lea    rdi,[rbx+0x28]
    0x2431066: call   1fb8cb8 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243106b: lea    rdi,[rbx+0x8]
    0x243106f: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2431074: mov    rdi,rbx
    0x2431077: pop    rbx
    0x2431078: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2431080: push   rbx
    0x2431081: mov    rbx,rdi
    0x2431084: call   1e6ea20 <GameEffects::Effects::AdjustBuildingProduction::~AdjustBuildingProduction()@plt>
    0x2431089: mov    rdi,rbx
    0x243108c: pop    rbx
    0x243108d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431050);
}

// XP2 pending 0x246e630
AdjustBuildingProduction::AdjustBuildingProduction() {
    /* XP2 assembly
    0x246e630: push   r15
    0x246e632: push   r14
    0x246e634: push   rbx
    0x246e635: mov    rbx,rdi
    0x246e638: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246e63d: mov    rax,QWORD PTR [rip+0x16b138c]        # 3b1f9d0 <vtable for GameEffects::Effects::AdjustBuildingProduction+0xe5618>
    0x246e644: add    rax,0x10
    0x246e648: mov    QWORD PTR [rbx],rax
    0x246e64b: lea    r14,[rbx+0x8]
    0x246e64f: mov    rdi,r14
    0x246e652: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x246e657: lea    rdi,[rbx+0x28]
    0x246e65b: call   1f46780 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x246e660: pop    rbx
    0x246e661: pop    r14
    0x246e663: pop    r15
    0x246e665: ret
    0x246e666: mov    r15,rax
    0x246e669: mov    rdi,r14
    0x246e66c: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x246e671: jmp    246e676
    0x246e673: mov    r15,rax
    0x246e676: mov    rdi,rbx
    0x246e679: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x246e67e: mov    rdi,r15
    0x246e681: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x246e630);
}

} // namespace xp2::GameEffects::Effects

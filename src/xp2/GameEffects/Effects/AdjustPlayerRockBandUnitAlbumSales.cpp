#include "xp2/GameEffects/Effects/AdjustPlayerRockBandUnitAlbumSales.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d4a20
const char * AdjustPlayerRockBandUnitAlbumSales::GetTypeName() {
    /* XP2 assembly
    0x23d4a20: lea    rax,[rip+0xace9b0]        # 2ea33d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdca7>
    0x23d4a27: ret
    */
    xp2::unimplemented(0x23d4a20);
}

// XP2 pending 0x23d4a30
void AdjustPlayerRockBandUnitAlbumSales::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4a30: push   rbx
    0x23d4a31: mov    rbx,rdi
    0x23d4a34: lea    rsi,[rip+0xace9cc]        # 2ea3407 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdcd7>
    0x23d4a3b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d4a40: lea    rsi,[rip+0xac416f]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d4a47: mov    rdi,rbx
    0x23d4a4a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d4a4f: lea    rsi,[rip+0xbaba96]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d4a56: mov    rdi,rax
    0x23d4a59: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d4a5e: mov    rdi,rax
    0x23d4a61: pop    rbx
    0x23d4a62: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23d4a30);
}

// XP2 pending 0x2437fa0
AdjustPlayerRockBandUnitAlbumSales::~AdjustPlayerRockBandUnitAlbumSales() {
    /* XP2 assembly
    0x2437fa0: push   rbx
    0x2437fa1: mov    rbx,rdi
    0x2437fa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437fa9: mov    rdi,rbx
    0x2437fac: pop    rbx
    0x2437fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437fa0);
}

// XP2 pending 0x2603620
AdjustPlayerRockBandUnitAlbumSales::AdjustPlayerRockBandUnitAlbumSales() {
    /* XP2 assembly
    0x2603620: push   rbx
    0x2603621: mov    rbx,rdi
    0x2603624: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2603629: mov    rax,QWORD PTR [rip+0x15099a8]        # 3b0cfd8 <vtable for GameEffects::Effects::AdjustPlayerRockBandUnitAlbumSales+0xb1710>
    0x2603630: add    rax,0x10
    0x2603634: mov    QWORD PTR [rbx],rax
    0x2603637: pop    rbx
    0x2603638: ret
    */
    xp2::unimplemented(0x2603620);
}

} // namespace xp2::GameEffects::Effects

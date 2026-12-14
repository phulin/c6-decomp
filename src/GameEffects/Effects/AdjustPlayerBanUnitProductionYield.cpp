#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/type_info.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2bd0
const char* AdjustPlayerBanUnitProductionYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_UNIT_PRODUCTION_YIELD"; }

// Linux XP2 RVA 0x23d2be0
void AdjustPlayerBanUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerBanUnitProductionYield");
    info.Description("Game Effect for banning a specified unit production yield type (Production, Gold, or Faith)");
    info.Argument("YieldType")
        .Description("A text value indicating the YieldType to be banned from player use.")
        .ArgumentType("text")
        .DefaultValue("NO_YIELD");
}

// XP2 pending 0x23d2c40
bool AdjustPlayerBanUnitProductionYield::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d2c40: push   rbx
    0x23d2c41: sub    rsp,0x30
    0x23d2c45: mov    rbx,rdi
    0x23d2c48: lea    rdi,[rsp+0x10]
    0x23d2c4d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d2c52: lea    rsi,[rip+0xac44bb]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23d2c59: mov    rdi,rsp
    0x23d2c5c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d2c61: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x23d2c66: mov    rsi,QWORD PTR [rsp]
    0x23d2c6a: mov    rdx,QWORD PTR [rsp+0x8]
    0x23d2c6f: lea    rdi,[rsp+0x10]
    0x23d2c74: mov    r8d,0xffffffff
    0x23d2c7a: mov    rcx,rax
    0x23d2c7d: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x23d2c82: mov    DWORD PTR [rbx+0x8],eax
    0x23d2c85: lea    rdi,[rsp+0x10]
    0x23d2c8a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d2c8f: mov    al,0x1
    0x23d2c91: add    rsp,0x30
    0x23d2c95: pop    rbx
    0x23d2c96: ret
    0x23d2c97: mov    rbx,rax
    0x23d2c9a: lea    rdi,[rsp+0x10]
    0x23d2c9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d2ca4: mov    rdi,rbx
    0x23d2ca7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23d2c40);
}

// XP2 pending 0x23d2cb0
bool AdjustPlayerBanUnitProductionYield::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d2cb0: push   rbx
    0x23d2cb1: mov    rbx,rdi
    0x23d2cb4: mov    rdi,rsi
    0x23d2cb7: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23d2cbc: mov    esi,DWORD PTR [rbx+0x8]
    0x23d2cbf: mov    rdi,rax
    0x23d2cc2: call   1f3ea50 <GameCore::Player::Units::SetBannedProductionYield(GameCore::YieldTypes)@plt>
    0x23d2cc7: mov    al,0x1
    0x23d2cc9: pop    rbx
    0x23d2cca: ret
    */
    xp2::unimplemented(0x23d2cb0);
}

// XP2 pending 0x23d2cd0
bool AdjustPlayerBanUnitProductionYield::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d2cd0: push   rax
    0x23d2cd1: mov    rdi,rsi
    0x23d2cd4: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23d2cd9: mov    esi,0xffffffff
    0x23d2cde: mov    rdi,rax
    0x23d2ce1: call   1f3ea50 <GameCore::Player::Units::SetBannedProductionYield(GameCore::YieldTypes)@plt>
    0x23d2ce6: mov    al,0x1
    0x23d2ce8: pop    rcx
    0x23d2ce9: ret
    */
    xp2::unimplemented(0x23d2cd0);
}

// XP2 pending 0x23d2cf0
bool AdjustPlayerBanUnitProductionYield::SupportsRemove() const {
    /* XP2 assembly
    0x23d2cf0: mov    al,0x1
    0x23d2cf2: ret
    */
    xp2::unimplemented(0x23d2cf0);
}

// XP2 pending 0x2437ce0
AdjustPlayerBanUnitProductionYield::~AdjustPlayerBanUnitProductionYield() {
    /* XP2 assembly
    0x2437ce0: push   rbx
    0x2437ce1: mov    rbx,rdi
    0x2437ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ce9: mov    rdi,rbx
    0x2437cec: pop    rbx
    0x2437ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437ce0);
}

// XP2 pending 0x25fc450
void AdjustPlayerBanUnitProductionYield::Construct() {
    /* XP2 assembly
    0x25fc450: push   rbx
    0x25fc451: mov    rbx,rdi
    0x25fc454: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fc459: mov    rax,QWORD PTR [rip+0x1521848]        # 3b1dca8 <vtable for GameEffects::Effects::AdjustPlayerBanUnitProductionYield+0xc3120>
    0x25fc460: add    rax,0x10
    0x25fc464: mov    QWORD PTR [rbx],rax
    0x25fc467: pop    rbx
    0x25fc468: ret
    */
    xp2::unimplemented(0x25fc450);
}

} // namespace GameEffects::Effects

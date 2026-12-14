#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/type_info.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0f80
const char* AdjustGovernorUseFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR"; }

// Linux XP2 RVA 0x23d0f90
void AdjustGovernorUseFavor::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustGovernorUseFavor");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Game Effect for granting Favor through promoting the specified governor type OR neutralizing all governors of the specified type");
    info.Argument("GovernorType")
        .Description("A text value indicating the Governor type that grants favor when promoted.")
        .ArgumentType("text")
        .DefaultValue("NO_GOVERNOR");
    info.Argument("Neutralize")
        .Description("A boolean value determining if the Governor type should be neutralized.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("FavorAmount")
        .Description("An integer value indicating the amount of favor gained when the specified governor is promoted")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x23d1070
bool AdjustGovernorUseFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d1070: push   rbx
    0x23d1071: sub    rsp,0x60
    0x23d1075: mov    rbx,rdi
    0x23d1078: lea    rdi,[rsp+0x40]
    0x23d107d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d1082: lea    rsi,[rip+0xad19e3]        # 2ea2a6c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd33c>
    0x23d1089: lea    rdi,[rsp+0x30]
    0x23d108e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d1093: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x23d1098: mov    rsi,QWORD PTR [rsp+0x30]
    0x23d109d: mov    rdx,QWORD PTR [rsp+0x38]
    0x23d10a2: lea    rdi,[rsp+0x40]
    0x23d10a7: mov    r8d,0xffffffff
    0x23d10ad: mov    rcx,rax
    0x23d10b0: call   1e64400 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&, unsigned int) const@plt>
    0x23d10b5: mov    DWORD PTR [rbx+0x8],eax
    0x23d10b8: lea    rsi,[rip+0xacd33c]        # 2e9e3fb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ccb>
    0x23d10bf: lea    rdi,[rsp+0x20]
    0x23d10c4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d10c9: mov    rsi,QWORD PTR [rsp+0x20]
    0x23d10ce: mov    rdx,QWORD PTR [rsp+0x28]
    0x23d10d3: lea    rdi,[rsp+0x40]
    0x23d10d8: xor    ecx,ecx
    0x23d10da: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23d10df: mov    BYTE PTR [rbx+0xc],al
    0x23d10e2: lea    rsi,[rip+0xad1a2f]        # 2ea2b18 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd3e8>
    0x23d10e9: lea    rdi,[rsp+0x10]
    0x23d10ee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d10f3: mov    rdi,rsp
    0x23d10f6: xor    esi,esi
    0x23d10f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d10fd: mov    rdx,QWORD PTR [rsp+0x10]
    0x23d1102: mov    rcx,QWORD PTR [rsp+0x18]
    0x23d1107: lea    rdi,[rsp+0x8]
    0x23d110c: lea    rsi,[rsp+0x40]
    0x23d1111: mov    r8,rsp
    0x23d1114: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d1119: lea    rdi,[rsp+0x8]
    0x23d111e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d1123: mov    DWORD PTR [rbx+0x10],eax
    0x23d1126: lea    rdi,[rsp+0x40]
    0x23d112b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d1130: mov    al,0x1
    0x23d1132: add    rsp,0x60
    0x23d1136: pop    rbx
    0x23d1137: ret
    0x23d1138: jmp    23d113c
    0x23d113a: jmp    23d113c
    0x23d113c: mov    rbx,rax
    0x23d113f: lea    rdi,[rsp+0x40]
    0x23d1144: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d1149: mov    rdi,rbx
    0x23d114c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23d1070);
}

// XP2 pending 0x23d1160
bool AdjustGovernorUseFavor::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d1160: push   r15
    0x23d1162: push   r14
    0x23d1164: push   rbx
    0x23d1165: sub    rsp,0x10
    0x23d1169: mov    r15,rsi
    0x23d116c: mov    rbx,rdi
    0x23d116f: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x23d1173: je     23d1210
    0x23d1179: mov    rdi,r15
    0x23d117c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d1181: mov    edi,eax
    0x23d1183: call   1f02000 <GameCore::Player::Governors::Edit(GameCore::PlayerTypes)@plt>
    0x23d1188: mov    r14,rax
    0x23d118b: mov    esi,DWORD PTR [rbx+0x8]
    0x23d118e: mov    rdi,r14
    0x23d1191: call   1e0f3f0 <GameCore::Player::Governors::SetTargetGovernor(GameCore::GovernorTypes)@plt>
    0x23d1196: cmp    BYTE PTR [rbx+0xc],0x0
    0x23d119a: je     23d11da
    0x23d119c: mov    esi,DWORD PTR [rbx+0x8]
    0x23d119f: mov    rdi,r14
    0x23d11a2: call   1efa200 <GameCore::Player::Governors::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x23d11a7: test   al,al
    0x23d11a9: je     23d1210
    0x23d11ab: mov    esi,DWORD PTR [rbx+0x8]
    0x23d11ae: mov    rdi,r14
    0x23d11b1: call   1e594b0 <GameCore::Player::Governors::EditGovernor(GameCore::GovernorTypes)@plt>
    0x23d11b6: mov    rbx,rax
    0x23d11b9: test   rbx,rbx
    0x23d11bc: je     23d1210
    0x23d11be: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x23d11c3: mov    rdi,rax
    0x23d11c6: call   1f2b3b0 <GameCore::Game::GlobalParameters::ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS() const@plt>
    0x23d11cb: mov    rdi,r14
    0x23d11ce: mov    rsi,rbx
    0x23d11d1: mov    edx,eax
    0x23d11d3: call   1efec10 <GameCore::Player::Governors::NeutralizeGovernor(GameCore::Governor::Instance*, int)@plt>
    0x23d11d8: jmp    23d1210
    0x23d11da: mov    esi,DWORD PTR [rbx+0x10]
    0x23d11dd: mov    rdi,r14
    0x23d11e0: call   1f575c0 <GameCore::Player::Governors::ChangeDiplomaticFavor(int)@plt>
    0x23d11e5: lea    rdi,[rsp+0x8]
    0x23d11ea: mov    esi,0x68e7d3da
    0x23d11ef: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x23d11f4: mov    rdi,r15
    0x23d11f7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d11fc: mov    edx,DWORD PTR [rbx+0x10]
    0x23d11ff: mov    rdi,QWORD PTR [rsp+0x8]
    0x23d1204: mov    ecx,0x4
    0x23d1209: mov    esi,eax
    0x23d120b: call   1f26850 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int, int)@plt>
    0x23d1210: mov    al,0x1
    0x23d1212: add    rsp,0x10
    0x23d1216: pop    rbx
    0x23d1217: pop    r14
    0x23d1219: pop    r15
    0x23d121b: ret
    */
    xp2::unimplemented(0x23d1160);
}

// XP2 pending 0x23d1220
bool AdjustGovernorUseFavor::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d1220: push   r15
    0x23d1222: push   r14
    0x23d1224: push   rbx
    0x23d1225: sub    rsp,0x10
    0x23d1229: mov    r14,rsi
    0x23d122c: mov    r15,rdi
    0x23d122f: mov    rdi,r14
    0x23d1232: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d1237: mov    edi,eax
    0x23d1239: call   1f02000 <GameCore::Player::Governors::Edit(GameCore::PlayerTypes)@plt>
    0x23d123e: mov    rbx,rax
    0x23d1241: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x23d1246: je     23d1291
    0x23d1248: mov    esi,0xffffffff
    0x23d124d: mov    rdi,rbx
    0x23d1250: call   1e0f3f0 <GameCore::Player::Governors::SetTargetGovernor(GameCore::GovernorTypes)@plt>
    0x23d1255: mov    esi,DWORD PTR [r15+0x10]
    0x23d1259: neg    esi
    0x23d125b: mov    rdi,rbx
    0x23d125e: call   1f575c0 <GameCore::Player::Governors::ChangeDiplomaticFavor(int)@plt>
    0x23d1263: lea    rdi,[rsp+0x8]
    0x23d1268: mov    esi,0x68e7d3da
    0x23d126d: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x23d1272: mov    rdi,r14
    0x23d1275: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d127a: xor    edx,edx
    0x23d127c: sub    edx,DWORD PTR [r15+0x10]
    0x23d1280: mov    rdi,QWORD PTR [rsp+0x8]
    0x23d1285: mov    ecx,0x4
    0x23d128a: mov    esi,eax
    0x23d128c: call   1f26850 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int, int)@plt>
    0x23d1291: mov    al,0x1
    0x23d1293: add    rsp,0x10
    0x23d1297: pop    rbx
    0x23d1298: pop    r14
    0x23d129a: pop    r15
    0x23d129c: ret
    */
    xp2::unimplemented(0x23d1220);
}

// XP2 pending 0x2437a20
AdjustGovernorUseFavor::~AdjustGovernorUseFavor() {
    /* XP2 assembly
    0x2437a20: push   rbx
    0x2437a21: mov    rbx,rdi
    0x2437a24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a29: mov    rdi,rbx
    0x2437a2c: pop    rbx
    0x2437a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437a20);
}

// XP2 pending 0x25f4db0
void AdjustGovernorUseFavor::Construct() {
    /* XP2 assembly
    0x25f4db0: push   rbx
    0x25f4db1: mov    rbx,rdi
    0x25f4db4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f4db9: mov    rax,QWORD PTR [rip+0x15224a8]        # 3b17268 <vtable for GameEffects::Effects::AdjustGovernorUseFavor+0xbd4a0>
    0x25f4dc0: add    rax,0x10
    0x25f4dc4: mov    QWORD PTR [rbx],rax
    0x25f4dc7: pop    rbx
    0x25f4dc8: ret
    */
    xp2::unimplemented(0x25f4db0);
}

} // namespace GameEffects::Effects

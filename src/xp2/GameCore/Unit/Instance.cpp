#include "xp2/GameCore/Unit/Instance.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x1fe4f00
GameCore::IDType Instance::GetAiController() const {
    /* XP2 assembly
    0x1fe4f00: mov    eax,DWORD PTR [rdi+0x308]
    0x1fe4f06: ret
    */
    xp2::unimplemented(0x1fe4f00);
}

// XP2 pending 0x213ca00
const GameCore::AI::Planning::Instance * Instance::GetAiPlanner() const {
    /* XP2 assembly
    0x213ca00: mov    rax,QWORD PTR [rdi+0xbc8]
    0x213ca07: ret
    */
    xp2::unimplemented(0x213ca00);
}

// XP2 pending 0x24227f0
void Instance::ChangeEraStrengthModifier(int iDelta) {
    /* XP2 assembly
    0x24227f0: push   rax
    0x24227f1: add    esi,DWORD PTR [rdi+0x5e8]
    0x24227f7: add    rdi,0x5d8
    0x24227fe: mov    DWORD PTR [rsp+0x4],esi
    0x2422802: lea    rsi,[rsp+0x4]
    0x2422807: call   1f68960 <FAutoVariable<int, GameCore::Unit::Instance>::operator=(int&&)@plt>
    0x242280c: pop    rax
    0x242280d: ret
    */
    xp2::unimplemented(0x24227f0);
}

// XP2 pending 0x265ae30
const GameCore::Unit::Hero & Instance::GetHero() const {
    /* XP2 assembly
    0x265ae30: lea    rax,[rdi+0xce8]
    0x265ae37: ret
    */
    xp2::unimplemented(0x265ae30);
}

// XP2 pending 0x265ae50
GameCore::Unit::Hero & Instance::EditHero() {
    /* XP2 assembly
    0x265ae50: add    rdi,0xcd8
    0x265ae57: jmp    1f94a20 <FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>::edit()@plt>
    */
    xp2::unimplemented(0x265ae50);
}

// XP2 pending 0x265af30
bool Instance::IsHero() const {
    /* XP2 assembly
    0x265af30: add    rdi,0xce8
    0x265af37: jmp    1e947c0 <GameCore::Unit::Hero::IsHero() const@plt>
    */
    xp2::unimplemented(0x265af30);
}

// XP2 pending 0x26d74f0
void Instance::SetAiGoal(const GameCore::PlotCoord & goal) {
    /* XP2 assembly
    0x26d74f0: add    rdi,0x310
    0x26d74f7: jmp    1eb6380 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance> >(FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance>&, GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x26d74f0);
}

// XP2 pending 0x26d75c0
GameCore::PlotCoord Instance::GetAiGoal() const {
    /* XP2 assembly
    0x26d75c0: push   rbx
    0x26d75c1: mov    rbx,rdi
    0x26d75c4: add    rsi,0x320
    0x26d75cb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d75d0: mov    rax,rbx
    0x26d75d3: pop    rbx
    0x26d75d4: ret
    */
    xp2::unimplemented(0x26d75c0);
}

// XP2 pending 0x2805b90
GameCore::PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    /* XP2 assembly
    0x2805b90: mov    eax,DWORD PTR [rdi+0x618]
    0x2805b96: ret
    */
    xp2::unimplemented(0x2805b90);
}

// XP2 pending 0x2c26a70
Instance::~Instance() {
    /* XP2 assembly
    0x2c26a70: push   rbx
    0x2c26a71: mov    rbx,rdi
    0x2c26a74: call   1e0da80 <GameCore::Unit::Instance::~Instance()@plt>
    0x2c26a79: mov    rdi,rbx
    0x2c26a7c: pop    rbx
    0x2c26a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c26a70);
}

// XP2 pending 0x2c26a90
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2c26a90: test   esi,esi
    0x2c26a92: sete   al
    0x2c26a95: ret
    */
    xp2::unimplemented(0x2c26a90);
}

// XP2 pending 0x2c26aa0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2c26aa0: test   esi,esi
    0x2c26aa2: sete   al
    0x2c26aa5: ret
    */
    xp2::unimplemented(0x2c26aa0);
}

// XP2 pending 0x2c27370
void Instance::SetImmobile(bool bValue) {
    /* XP2 assembly
    0x2c27370: push   rax
    0x2c27371: mov    BYTE PTR [rsp+0x7],sil
    0x2c27376: add    rdi,0x2c8
    0x2c2737d: lea    rsi,[rsp+0x7]
    0x2c27382: call   1f2a340 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Unit::CInstance> >(FAutoVariable<bool, GameCore::Unit::CInstance>&, bool const&)@plt>
    0x2c27387: pop    rax
    0x2c27388: ret
    */
    xp2::unimplemented(0x2c27370);
}

// XP2 pending 0x2c283a0
int Instance::GetFormationID() const {
    /* XP2 assembly
    0x2c283a0: push   rax
    0x2c283a1: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2c283a6: test   rax,rax
    0x2c283a9: je     2c283b4
    0x2c283ab: mov    rdi,rax
    0x2c283ae: pop    rax
    0x2c283af: jmp    1ec3150 <GameCore::Formation::Instance::GetID() const@plt>
    0x2c283b4: mov    eax,0xffffffff
    0x2c283b9: pop    rcx
    0x2c283ba: ret
    */
    xp2::unimplemented(0x2c283a0);
}

// XP2 pending 0x2c28c90
void Instance::ChangeDisasterCharges(int iChange) {
    /* XP2 assembly
    0x2c28c90: push   r15
    0x2c28c92: push   r14
    0x2c28c94: push   r12
    0x2c28c96: push   rbx
    0x2c28c97: sub    rsp,0x18
    0x2c28c9b: mov    r15d,esi
    0x2c28c9e: mov    rbx,rdi
    0x2c28ca1: lea    r12,[rbx+0x5c0]
    0x2c28ca8: mov    r14d,DWORD PTR [rbx+0x5d0]
    0x2c28caf: mov    DWORD PTR [rsp+0x8],0x0
    0x2c28cb7: lea    eax,[r14+r15*1]
    0x2c28cbb: mov    DWORD PTR [rsp+0x4],eax
    0x2c28cbf: lea    rdi,[rsp+0x8]
    0x2c28cc4: lea    rsi,[rsp+0x4]
    0x2c28cc9: call   1f3f3a0 <int const& Platform::Max<int>(int const&, int const&)@plt>
    0x2c28cce: mov    rdi,r12
    0x2c28cd1: mov    rsi,rax
    0x2c28cd4: call   1f8eb20 <void CopyAssignment<int, FAutoVariable<int, GameCore::Unit::Instance> >(FAutoVariable<int, GameCore::Unit::Instance>&, int const&)@plt>
    0x2c28cd9: test   r15d,r15d
    0x2c28cdc: je     2c28d13
    0x2c28cde: lea    rdi,[rsp+0x10]
    0x2c28ce3: mov    esi,0xb2176dc4
    0x2c28ce8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2c28ced: lea    r15,[rsp+0x8]
    0x2c28cf2: mov    rdi,r15
    0x2c28cf5: mov    rsi,rbx
    0x2c28cf8: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c28cfd: mov    edx,DWORD PTR [rbx+0x5d0]
    0x2c28d03: mov    rdi,QWORD PTR [rsp+0x10]
    0x2c28d08: mov    rsi,r15
    0x2c28d0b: mov    ecx,r14d
    0x2c28d0e: call   1eea180 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int, int)@plt>
    0x2c28d13: add    rsp,0x18
    0x2c28d17: pop    rbx
    0x2c28d18: pop    r12
    0x2c28d1a: pop    r14
    0x2c28d1c: pop    r15
    0x2c28d1e: ret
    */
    xp2::unimplemented(0x2c28c90);
}

// XP2 pending 0x2c28d20
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2c28d20: push   r14
    0x2c28d22: push   rbx
    0x2c28d23: push   rax
    0x2c28d24: mov    rbx,rdi
    0x2c28d27: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2c28d2c: mov    r14,rax
    0x2c28d2f: test   r14,r14
    0x2c28d32: je     2c28d90
    0x2c28d34: mov    rdi,rbx
    0x2c28d37: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2c28d3c: test   al,al
    0x2c28d3e: je     2c28d64
    0x2c28d40: mov    rdi,rbx
    0x2c28d43: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x2c28d48: mov    rdi,rax
    0x2c28d4b: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x2c28d50: test   rax,rax
    0x2c28d53: je     2c28d64
    0x2c28d55: mov    rdi,rax
    0x2c28d58: add    rsp,0x8
    0x2c28d5c: pop    rbx
    0x2c28d5d: pop    r14
    0x2c28d5f: jmp    1f0fdc0 <GameCore::Definition::GreatPersonIndividual::GetName() const@plt>
    0x2c28d64: mov    rdi,rbx
    0x2c28d67: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2c28d6c: mov    rdi,rax
    0x2c28d6f: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2c28d74: mov    rdi,rax
    0x2c28d77: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2c28d7c: cmp    BYTE PTR [rax],0x0
    0x2c28d7f: jne    2c28d97
    0x2c28d81: mov    rdi,r14
    0x2c28d84: add    rsp,0x8
    0x2c28d88: pop    rbx
    0x2c28d89: pop    r14
    0x2c28d8b: jmp    1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x2c28d90: lea    rax,[rip+0x27c558]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x2c28d97: add    rsp,0x8
    0x2c28d9b: pop    rbx
    0x2c28d9c: pop    r14
    0x2c28d9e: ret
    */
    xp2::unimplemented(0x2c28d20);
}

// XP2 pending 0x2c28e00
int Instance::GetNoDefensiveBonusCount() const {
    /* XP2 assembly
    0x2c28e00: xor    eax,eax
    0x2c28e02: ret
    */
    xp2::unimplemented(0x2c28e00);
}

// XP2 pending 0x2c29040
void Instance::ChangeUpgradeDiscount(int iDiscount) {
    /* XP2 assembly
    0x2c29040: push   r14
    0x2c29042: push   rbx
    0x2c29043: push   rax
    0x2c29044: mov    rbx,rdi
    0x2c29047: lea    r14,[rbx+0x5a8]
    0x2c2904e: add    esi,DWORD PTR [rbx+0x5b8]
    0x2c29054: mov    DWORD PTR [rsp+0x4],esi
    0x2c29058: lea    rsi,[rsp+0x4]
    0x2c2905d: mov    rdi,r14
    0x2c29060: call   1f68960 <FAutoVariable<int, GameCore::Unit::Instance>::operator=(int&&)@plt>
    0x2c29065: cmp    DWORD PTR [rbx+0x5b8],0x0
    0x2c2906c: jns    2c29080
    0x2c2906e: mov    DWORD PTR [rsp],0x0
    0x2c29075: mov    rsi,rsp
    0x2c29078: mov    rdi,r14
    0x2c2907b: call   1f68960 <FAutoVariable<int, GameCore::Unit::Instance>::operator=(int&&)@plt>
    0x2c29080: add    rsp,0x8
    0x2c29084: pop    rbx
    0x2c29085: pop    r14
    0x2c29087: ret
    */
    xp2::unimplemented(0x2c29040);
}

// XP2 pending 0x2c295b0
int Instance::GetAbilityCount(GameCore::UnitAbilityTypes eAbility) const {
    /* XP2 assembly
    0x2c295b0: push   rbp
    0x2c295b1: push   r14
    0x2c295b3: push   rbx
    0x2c295b4: mov    rbx,rdi
    0x2c295b7: mov    edi,esi
    0x2c295b9: call   1ebae90 <GameCore::Types::GetIndex(GameCore::UnitAbilityTypes)@plt>
    0x2c295be: mov    ebp,eax
    0x2c295c0: xor    r14d,r14d
    0x2c295c3: cmp    ebp,0xffffffff
    0x2c295c6: je     2c295e9
    0x2c295c8: add    rbx,0x350
    0x2c295cf: mov    rdi,rbx
    0x2c295d2: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c295d7: cmp    ebp,eax
    0x2c295d9: jge    2c295e9
    0x2c295db: movsxd rsi,ebp
    0x2c295de: mov    rdi,rbx
    0x2c295e1: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c295e6: mov    r14d,DWORD PTR [rax]
    0x2c295e9: mov    eax,r14d
    0x2c295ec: pop    rbx
    0x2c295ed: pop    r14
    0x2c295ef: pop    rbp
    0x2c295f0: ret
    */
    xp2::unimplemented(0x2c295b0);
}

// XP2 pending 0x2c29880
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2c29880: push   r14
    0x2c29882: push   rbx
    0x2c29883: sub    rsp,0x78
    0x2c29887: mov    rbx,rdi
    0x2c2988a: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2c2988f: test   al,al
    0x2c29891: jne    2c29972
    0x2c29897: mov    rdi,rbx
    0x2c2989a: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2c2989f: test   al,al
    0x2c298a1: jne    2c29972
    0x2c298a7: mov    rdi,rbx
    0x2c298aa: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2c298af: mov    rdi,rax
    0x2c298b2: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2c298b7: test   al,al
    0x2c298b9: je     2c29972
    0x2c298bf: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2c298c4: mov    rdi,rax
    0x2c298c7: mov    rsi,rbx
    0x2c298ca: call   1e2d1b0 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::Unit::Instance const*) const@plt>
    0x2c298cf: lea    rdi,[rsp+0x8]
    0x2c298d4: mov    esi,0xb8515a41
    0x2c298d9: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2c298de: lea    r14,[rsp+0x50]
    0x2c298e3: mov    rdi,r14
    0x2c298e6: mov    rsi,rbx
    0x2c298e9: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2c298ee: lea    rdi,[rsp+0x58]
    0x2c298f3: mov    esi,0xf0548bb7
    0x2c298f8: mov    rdx,r14
    0x2c298fb: call   1e83070 <GameCore::Reporting::Value::Value(unsigned int, GameCore::Player::ComponentID const&)@plt>
    0x2c29900: mov    rdi,rbx
    0x2c29903: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2c29908: lea    rdi,[rsp+0x30]
    0x2c2990d: mov    esi,0x8c468e3c
    0x2c29912: mov    rdx,rax
    0x2c29915: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x2c2991a: mov    rdi,rbx
    0x2c2991d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2c29922: lea    rdi,[rsp+0x10]
    0x2c29927: mov    esi,0xd6fcf3e4
    0x2c2992c: mov    edx,eax
    0x2c2992e: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2c29933: mov    rdi,QWORD PTR [rsp+0x8]
    0x2c29938: lea    rsi,[rsp+0x58]
    0x2c2993d: lea    rdx,[rsp+0x30]
    0x2c29942: lea    rcx,[rsp+0x10]
    0x2c29947: call   1e8ec80 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2c2994c: lea    rdi,[rsp+0x10]
    0x2c29951: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29956: lea    rdi,[rsp+0x30]
    0x2c2995b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29960: lea    rdi,[rsp+0x58]
    0x2c29965: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c2996a: mov    rdi,rbx
    0x2c2996d: call   1f1ab10 <GameCore::Unit::Instance::RestoreVisibility()@plt>
    0x2c29972: mov    al,0x1
    0x2c29974: add    rsp,0x78
    0x2c29978: pop    rbx
    0x2c29979: pop    r14
    0x2c2997b: ret
    0x2c2997c: mov    rbx,rax
    0x2c2997f: lea    rdi,[rsp+0x10]
    0x2c29984: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29989: jmp    2c2998e
    0x2c2998b: mov    rbx,rax
    0x2c2998e: lea    rdi,[rsp+0x30]
    0x2c29993: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c29998: jmp    2c2999d
    0x2c2999a: mov    rbx,rax
    0x2c2999d: lea    rdi,[rsp+0x58]
    0x2c299a2: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2c299a7: mov    rdi,rbx
    0x2c299aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c29880);
}

} // namespace xp2::GameCore::Unit

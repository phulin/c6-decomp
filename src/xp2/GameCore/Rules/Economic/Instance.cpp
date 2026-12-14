#include "xp2/GameCore/Rules/Economic/Instance.hpp"

namespace xp2::GameCore::Rules::Economic {

// XP2 pending 0x2be2de0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2de0: mov    al,0x1
    0x2be2de2: cmp    esi,0xe2d56ff4
    0x2be2de8: je     2be2dee
    0x2be2dea: test   esi,esi
    0x2be2dec: jne    2be2def
    0x2be2dee: ret
    0x2be2def: xor    eax,eax
    0x2be2df1: ret
    */
    xp2::unimplemented(0x2be2de0);
}

// XP2 pending 0x2be2e00
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2e00: cmp    esi,0xe2d56ff4
    0x2be2e06: sete   al
    0x2be2e09: ret
    */
    xp2::unimplemented(0x2be2e00);
}

// XP2 pending 0x2be2e10
Instance::Instance() {
    /* XP2 assembly
    0x2be2e10: push   rbx
    0x2be2e11: mov    rbx,rdi
    0x2be2e14: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2be2e19: mov    rax,QWORD PTR [rip+0xf30018]        # 3b12e38 <vtable for GameCore::Rules::Economic::Instance+0x2fa18>
    0x2be2e20: add    rax,0x10
    0x2be2e24: mov    QWORD PTR [rbx],rax
    0x2be2e27: mov    DWORD PTR [rbx+0x8],0x0
    0x2be2e2e: pop    rbx
    0x2be2e2f: ret
    */
    xp2::unimplemented(0x2be2e10);
}

// XP2 pending 0x2be2e30
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2e30: lea    rax,[rdi+0x8]
    0x2be2e34: mov    rdi,rsi
    0x2be2e37: mov    rsi,rax
    0x2be2e3a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2be2e30);
}

// XP2 pending 0x2be2e40
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2e40: ret
    */
    xp2::unimplemented(0x2be2e40);
}

// XP2 pending 0x2be2e70
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2be2e70: mov    rdi,QWORD PTR [rip+0x1023901]        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2e77: test   rdi,rdi
    0x2be2e7a: je     2be2e87
    0x2be2e7c: push   rax
    0x2be2e7d: mov    rax,QWORD PTR [rdi]
    0x2be2e80: call   QWORD PTR [rax+0x8]
    0x2be2e83: add    rsp,0x8
    0x2be2e87: mov    QWORD PTR [rip+0x10238e6],0x0        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2e92: ret
    */
    xp2::unimplemented(0x2be2e70);
}

// XP2 pending 0x2be36f0
bool Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2be36f0: push   rbp
    0x2be36f1: push   rbx
    0x2be36f2: push   rax
    0x2be36f3: mov    ebx,esi
    0x2be36f5: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2be36fa: mov    rdi,rax
    0x2be36fd: mov    esi,ebx
    0x2be36ff: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2be3704: mov    rbx,rax
    0x2be3707: test   rbx,rbx
    0x2be370a: je     2be3735
    0x2be370c: mov    rdi,rbx
    0x2be370f: call   1f78540 <GameCore::Definition::District::GetHousing() const@plt>
    0x2be3714: mov    bpl,0x1
    0x2be3717: test   eax,eax
    0x2be3719: jg     2be3737
    0x2be371b: mov    rdi,rbx
    0x2be371e: call   1ee50e0 <GameCore::Definition::District::IsAqueduct() const@plt>
    0x2be3723: test   al,al
    0x2be3725: jne    2be3737
    0x2be3727: mov    rdi,rbx
    0x2be372a: add    rsp,0x8
    0x2be372e: pop    rbx
    0x2be372f: pop    rbp
    0x2be3730: jmp    1fa87a0 <GameCore::Definition::District::IsCityCenter() const@plt>
    0x2be3735: xor    ebp,ebp
    0x2be3737: mov    eax,ebp
    0x2be3739: add    rsp,0x8
    0x2be373d: pop    rbx
    0x2be373e: pop    rbp
    0x2be373f: ret
    */
    xp2::unimplemented(0x2be36f0);
}

// XP2 pending 0x2be3930
int Instance::AdjustForGameSpeedInverted(int iStandardSpeedValue) {
    /* XP2 assembly
    0x2be3930: push   rbp
    0x2be3931: push   rbx
    0x2be3932: push   rax
    0x2be3933: mov    ebx,esi
    0x2be3935: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2be393a: mov    rdi,rax
    0x2be393d: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x2be3942: mov    edi,eax
    0x2be3944: call   1f07ef0 <GameCore::Types::GetIndex(GameCore::GameSpeedTypes)@plt>
    0x2be3949: mov    ebp,eax
    0x2be394b: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2be3950: mov    rdi,rax
    0x2be3953: mov    esi,ebp
    0x2be3955: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2be395a: mov    rdi,rax
    0x2be395d: call   1e9aee0 <GameCore::Definition::GameSpeed::GetCostMultiplier() const@plt>
    0x2be3962: test   eax,eax
    0x2be3964: jle    2be3975
    0x2be3966: mov    edi,ebx
    0x2be3968: mov    esi,eax
    0x2be396a: add    rsp,0x8
    0x2be396e: pop    rbx
    0x2be396f: pop    rbp
    0x2be3970: jmp    1e91e00 <GameCore::Utilities::ScaleByPercentageInvertedClamped(int, int)@plt>
    0x2be3975: mov    eax,ebx
    0x2be3977: add    rsp,0x8
    0x2be397b: pop    rbx
    0x2be397c: pop    rbp
    0x2be397d: ret
    */
    xp2::unimplemented(0x2be3930);
}

// XP2 pending 0x2be52f0
int Instance::GetFavorForEmergency() {
    /* XP2 assembly
    0x2be52f0: push   rax
    0x2be52f1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be52f6: mov    rdi,rax
    0x2be52f9: pop    rax
    0x2be52fa: jmp    1e68c70 <GameCore::Game::GlobalParameters::EMERGENCY_FAVOR() const@plt>
    */
    xp2::unimplemented(0x2be52f0);
}

// XP2 pending 0x2be5300
int Instance::GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2be5300: push   rbp
    0x2be5301: push   rbx
    0x2be5302: push   rax
    0x2be5303: mov    ebp,esi
    0x2be5305: call   1f10820 <GameCore::Rules::Economic::Instance::GetFavorForEmergency()@plt>
    0x2be530a: mov    ebx,eax
    0x2be530c: call   1f32080 <GameCore::Player::Manager::HasInstance()@plt>
    0x2be5311: test   al,al
    0x2be5313: je     2be5340
    0x2be5315: mov    edi,ebp
    0x2be5317: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2be531c: mov    rdi,rax
    0x2be531f: call   1eb9ea0 <GameCore::Player::Congress::GetEmergencyMemberFavorModifier() const@plt>
    0x2be5324: add    eax,0x64
    0x2be5327: imul   eax,ebx
    0x2be532a: cdqe
    0x2be532c: imul   rbx,rax,0x51eb851f
    0x2be5333: mov    rax,rbx
    0x2be5336: shr    rax,0x3f
    0x2be533a: sar    rbx,0x25
    0x2be533e: add    ebx,eax
    0x2be5340: mov    eax,ebx
    0x2be5342: add    rsp,0x8
    0x2be5346: pop    rbx
    0x2be5347: pop    rbp
    0x2be5348: ret
    */
    xp2::unimplemented(0x2be5300);
}

// XP2 pending 0x2be5350
int Instance::GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2be5350: push   rbp
    0x2be5351: push   rbx
    0x2be5352: push   rax
    0x2be5353: mov    ebp,esi
    0x2be5355: cmp    ebp,0xffffffff
    0x2be5358: je     2be5397
    0x2be535a: call   1f10820 <GameCore::Rules::Economic::Instance::GetFavorForEmergency()@plt>
    0x2be535f: mov    ebx,eax
    0x2be5361: call   1f32080 <GameCore::Player::Manager::HasInstance()@plt>
    0x2be5366: test   al,al
    0x2be5368: je     2be5399
    0x2be536a: mov    edi,ebp
    0x2be536c: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2be5371: mov    rdi,rax
    0x2be5374: call   1f72480 <GameCore::Player::Congress::GetEmergencyTargetFavorModifier() const@plt>
    0x2be5379: add    eax,0x64
    0x2be537c: imul   eax,ebx
    0x2be537f: cdqe
    0x2be5381: imul   rbx,rax,0x51eb851f
    0x2be5388: mov    rax,rbx
    0x2be538b: shr    rax,0x3f
    0x2be538f: sar    rbx,0x25
    0x2be5393: add    ebx,eax
    0x2be5395: jmp    2be5399
    0x2be5397: xor    ebx,ebx
    0x2be5399: mov    eax,ebx
    0x2be539b: add    rsp,0x8
    0x2be539f: pop    rbx
    0x2be53a0: pop    rbp
    0x2be53a1: ret
    */
    xp2::unimplemented(0x2be5350);
}

// XP2 pending 0x2be5c70
Instance::~Instance() {
    /* XP2 assembly
    0x2be5c70: push   rbx
    0x2be5c71: mov    rbx,rdi
    0x2be5c74: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be5c79: mov    rdi,rbx
    0x2be5c7c: pop    rbx
    0x2be5c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2be5c70);
}

// XP2 pending 0x2be5c90
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2be5c90: mov    eax,0xe2d56ff4
    0x2be5c95: ret
    */
    xp2::unimplemented(0x2be5c90);
}

} // namespace xp2::GameCore::Rules::Economic

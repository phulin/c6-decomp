#include "xp2/GameEffects/Effects/DiplomacyBaseEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2366580
void DiplomacyBaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366580: push   rbp
    0x2366581: push   r15
    0x2366583: push   r14
    0x2366585: push   r12
    0x2366587: push   rbx
    0x2366588: sub    rsp,0x10
    0x236658c: mov    rbx,rcx
    0x236658f: mov    r14d,edx
    0x2366592: mov    r12,rsi
    0x2366595: mov    rbp,rdi
    0x2366598: mov    rdi,QWORD PTR [rbx]
    0x236659b: test   rdi,rdi
    0x236659e: je     2366615
    0x23665a0: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23665a5: test   rax,rax
    0x23665a8: je     2366615
    0x23665aa: mov    rdi,QWORD PTR [rbx]
    0x23665ad: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23665b2: mov    rcx,QWORD PTR [rax]
    0x23665b5: mov    rdi,rax
    0x23665b8: call   QWORD PTR [rcx+0x8]
    0x23665bb: mov    r15,rax
    0x23665be: mov    rdi,r15
    0x23665c1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23665c6: mov    rbx,rax
    0x23665c9: mov    rdi,QWORD PTR [rbp+0x28]
    0x23665cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23665d2: mov    rdi,rbx
    0x23665d5: mov    esi,eax
    0x23665d7: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x23665dc: cmp    eax,DWORD PTR [rbp+0xc]
    0x23665df: jge    2366641
    0x23665e1: mov    rdi,r15
    0x23665e4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23665e9: mov    rbx,rax
    0x23665ec: mov    rdi,QWORD PTR [rbp+0x28]
    0x23665f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23665f5: mov    rdi,rbx
    0x23665f8: mov    esi,eax
    0x23665fa: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x23665ff: cmp    eax,DWORD PTR [rbp+0x8]
    0x2366602: jge    2366668
    0x2366604: lea    rsi,[rip+0xb34258]        # 2e9a863 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5133>
    0x236660b: mov    rdi,r12
    0x236660e: call   1f27430 <Localization::String& operator<< <27u>(Localization::String&, char const (&) [27u])@plt>
    0x2366613: jmp    2366677
    0x2366615: mov    rax,QWORD PTR [rbp+0x0]
    0x2366619: mov    esi,0xffffffff
    0x236661e: mov    rdi,rbp
    0x2366621: call   QWORD PTR [rax+0x80]
    0x2366627: mov    rdi,r12
    0x236662a: mov    rsi,rax
    0x236662d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2366632: xor    esi,esi
    0x2366634: mov    rdi,rax
    0x2366637: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236663c: jmp    23666ef
    0x2366641: mov    rax,QWORD PTR [rbp+0x0]
    0x2366645: mov    rbx,QWORD PTR [rax+0x80]
    0x236664c: mov    rdi,r15
    0x236664f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366654: mov    rdi,rbp
    0x2366657: mov    esi,eax
    0x2366659: call   rbx
    0x236665b: mov    rdi,r12
    0x236665e: mov    rsi,rax
    0x2366661: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2366666: jmp    2366677
    0x2366668: lea    rsi,[rip+0xa9d9e8]        # 2e04057 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4b7>
    0x236666f: mov    rdi,r12
    0x2366672: call   1e6f460 <Localization::String& operator<< <37u>(Localization::String&, char const (&) [37u])@plt>
    0x2366677: mov    rdi,r12
    0x236667a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236667f: lea    rdx,[rip+0xb341f8]        # 2e9a87e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x514e>
    0x2366686: mov    rdi,r12
    0x2366689: mov    esi,eax
    0x236668b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2366690: mov    rdi,QWORD PTR [rbp+0x28]
    0x2366694: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2366699: mov    rdi,rax
    0x236669c: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x23666a1: mov    rbx,rax
    0x23666a4: mov    rdi,r15
    0x23666a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23666ac: mov    ecx,DWORD PTR [rbp+0x8]
    0x23666af: lea    rbp,[rsp+0x8]
    0x23666b4: mov    rdi,rbp
    0x23666b7: mov    rsi,rbx
    0x23666ba: mov    edx,eax
    0x23666bc: mov    r8d,r14d
    0x23666bf: call   1ee30f0 <GameCore::Player::DiplomacyBlackboard::GetDiplomaticModifierFrom(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes, unsigned int) const@plt>
    0x23666c4: mov    rdi,rbp
    0x23666c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23666cc: mov    rdi,r12
    0x23666cf: mov    esi,eax
    0x23666d1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23666d6: mov    rdi,r12
    0x23666d9: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23666de: lea    rdx,[rip+0xb341aa]        # 2e9a88f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x515f>
    0x23666e5: mov    rdi,r12
    0x23666e8: mov    esi,eax
    0x23666ea: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23666ef: add    rsp,0x10
    0x23666f3: pop    rbx
    0x23666f4: pop    r12
    0x23666f6: pop    r14
    0x23666f8: pop    r15
    0x23666fa: pop    rbp
    0x23666fb: ret
    */
    xp2::unimplemented(0x2366580);
}

// XP2 pending 0x2434050
// XP2 pending 0x2434060
DiplomacyBaseEffect::~DiplomacyBaseEffect() {
    /* XP2 assembly
    0x2434050: ret
    */
    /* XP2 assembly
    0x2434060: ud2
    */
    xp2::unimplemented(0x2434050);
}

} // namespace xp2::GameEffects::Effects

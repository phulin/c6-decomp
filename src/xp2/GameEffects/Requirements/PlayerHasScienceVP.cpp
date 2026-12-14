#include "xp2/GameEffects/Requirements/PlayerHasScienceVP.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f3390
void PlayerHasScienceVP::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3390: ret
    */
    xp2::unimplemented(0x23f3390);
}

// XP2 pending 0x23f3440
void PlayerHasScienceVP::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23f3440: push   rbp
    0x23f3441: push   r15
    0x23f3443: push   r14
    0x23f3445: push   rbx
    0x23f3446: sub    rsp,0x18
    0x23f344a: mov    r14,rsi
    0x23f344d: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23f3452: mov    rdi,QWORD PTR [rax]
    0x23f3455: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23f345a: mov    rbx,rax
    0x23f345d: test   rbx,rbx
    0x23f3460: je     23f3514
    0x23f3466: mov    rax,QWORD PTR [rbx]
    0x23f3469: mov    rdi,rbx
    0x23f346c: call   QWORD PTR [rax+0x8]
    0x23f346f: test   rax,rax
    0x23f3472: je     23f3514
    0x23f3478: mov    rax,QWORD PTR [rbx]
    0x23f347b: mov    rdi,rbx
    0x23f347e: call   QWORD PTR [rax+0x8]
    0x23f3481: mov    rdi,rax
    0x23f3484: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23f3489: lea    r15,[rsp+0x10]
    0x23f348e: mov    rdi,r15
    0x23f3491: mov    rsi,rax
    0x23f3494: call   1e01440 <GameCore::Player::Stats::GetScienceVictoryPoints() const@plt>
    0x23f3499: mov    rdi,r15
    0x23f349c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23f34a1: mov    ebp,eax
    0x23f34a3: mov    rax,QWORD PTR [rbx]
    0x23f34a6: mov    rdi,rbx
    0x23f34a9: call   QWORD PTR [rax+0x8]
    0x23f34ac: mov    rdi,rax
    0x23f34af: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23f34b4: lea    rbx,[rsp+0x8]
    0x23f34b9: mov    rdi,rbx
    0x23f34bc: mov    rsi,rax
    0x23f34bf: call   1e1c6a0 <GameCore::Player::Stats::GetScienceVictoryPointsTotalNeeded() const@plt>
    0x23f34c4: mov    rdi,rbx
    0x23f34c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23f34cc: mov    ebx,eax
    0x23f34ce: mov    rdi,r14
    0x23f34d1: mov    esi,ebp
    0x23f34d3: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f34d8: mov    rdi,r14
    0x23f34db: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f34e0: lea    rdx,[rip+0xab2064]        # 2ea554b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe1b>
    0x23f34e7: mov    rdi,r14
    0x23f34ea: mov    esi,eax
    0x23f34ec: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f34f1: mov    rdi,r14
    0x23f34f4: mov    esi,ebx
    0x23f34f6: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f34fb: mov    rdi,r14
    0x23f34fe: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f3503: lea    rdx,[rip+0xab2052]        # 2ea555c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe2c>
    0x23f350a: mov    rdi,r14
    0x23f350d: mov    esi,eax
    0x23f350f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f3514: add    rsp,0x18
    0x23f3518: pop    rbx
    0x23f3519: pop    r14
    0x23f351b: pop    r15
    0x23f351d: pop    rbp
    0x23f351e: ret
    */
    xp2::unimplemented(0x23f3440);
}

// XP2 pending 0x23f3600
// XP2 pending 0x23f3660
PlayerHasScienceVP::~PlayerHasScienceVP() {
    /* XP2 assembly
    0x23f3600: push   r15
    0x23f3602: push   r14
    0x23f3604: push   rbx
    0x23f3605: mov    rbx,rdi
    0x23f3608: mov    rax,QWORD PTR [rip+0x171cf59]        # 3b10568 <vtable for GameEffects::Requirements::PlayerHasScienceVP+0xd8498>
    0x23f360f: add    rax,0x10
    0x23f3613: mov    QWORD PTR [rbx],rax
    0x23f3616: lea    r14,[rbx+0x88]
    0x23f361d: mov    rdi,r14
    0x23f3620: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f3625: mov    rdi,r14
    0x23f3628: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f362d: mov    rdi,rbx
    0x23f3630: pop    rbx
    0x23f3631: pop    r14
    0x23f3633: pop    r15
    0x23f3635: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f363a: mov    r15,rax
    0x23f363d: mov    rdi,r14
    0x23f3640: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3645: mov    rdi,rbx
    0x23f3648: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f364d: mov    rdi,r15
    0x23f3650: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f3660: push   rbx
    0x23f3661: mov    rbx,rdi
    0x23f3664: call   1f63450 <GameEffects::Requirements::PlayerHasScienceVP::~PlayerHasScienceVP()@plt>
    0x23f3669: mov    rdi,rbx
    0x23f366c: pop    rbx
    0x23f366d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f3600);
}

} // namespace xp2::GameEffects::Requirements

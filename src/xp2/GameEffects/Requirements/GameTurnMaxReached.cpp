#include "xp2/GameEffects/Requirements/GameTurnMaxReached.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237a720
const char * GameTurnMaxReached::GetTypeName() {
    /* XP2 assembly
    0x237a720: lea    rax,[rip+0xb2182d]        # 2e9bf54 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6824>
    0x237a727: ret
    */
    xp2::unimplemented(0x237a720);
}

// XP2 pending 0x237a730
void GameTurnMaxReached::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237a730: ret
    */
    xp2::unimplemented(0x237a730);
}

// XP2 pending 0x237a740
void GameTurnMaxReached::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237a740: push   rbp
    0x237a741: push   r15
    0x237a743: push   r14
    0x237a745: push   rbx
    0x237a746: push   rax
    0x237a747: mov    r15,rsi
    0x237a74a: mov    r14,rdi
    0x237a74d: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x237a752: mov    rdi,QWORD PTR [rax]
    0x237a755: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x237a75a: mov    rbx,rax
    0x237a75d: test   rbx,rbx
    0x237a760: je     237a82f
    0x237a766: mov    rax,QWORD PTR [rbx]
    0x237a769: mov    rdi,rbx
    0x237a76c: call   QWORD PTR [rax+0x8]
    0x237a76f: mov    rdi,rax
    0x237a772: call   1ef4700 <GameCore::Game::Instance::GetMaxGameTurns() const@plt>
    0x237a777: mov    rdi,r15
    0x237a77a: mov    esi,eax
    0x237a77c: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237a781: mov    rdi,r15
    0x237a784: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a789: lea    rdx,[rip+0xb217e6]        # 2e9bf76 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6846>
    0x237a790: mov    rdi,r15
    0x237a793: mov    esi,eax
    0x237a795: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a79a: mov    rax,QWORD PTR [rbx]
    0x237a79d: mov    rdi,rbx
    0x237a7a0: call   QWORD PTR [rax+0x8]
    0x237a7a3: mov    rdi,rax
    0x237a7a6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x237a7ab: mov    ebp,eax
    0x237a7ad: mov    rax,QWORD PTR [rbx]
    0x237a7b0: mov    rdi,rbx
    0x237a7b3: call   QWORD PTR [rax+0x8]
    0x237a7b6: mov    rdi,rax
    0x237a7b9: call   1f0ad90 <GameCore::Game::Instance::GetGameStartTurn() const@plt>
    0x237a7be: sub    ebp,eax
    0x237a7c0: mov    rdi,r15
    0x237a7c3: mov    esi,ebp
    0x237a7c5: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237a7ca: mov    rdi,r15
    0x237a7cd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a7d2: lea    rdx,[rip+0xb2174f]        # 2e9bf28 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x67f8>
    0x237a7d9: mov    rdi,r15
    0x237a7dc: mov    esi,eax
    0x237a7de: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a7e3: mov    rdi,r14
    0x237a7e6: call   1e70ff0 <GameEffects::Requirements::GameTurnMaxReached::IsTurnLimitReached() const@plt>
    0x237a7eb: xor    edi,edi
    0x237a7ed: cmp    eax,0x2
    0x237a7f0: sete   dil
    0x237a7f4: add    edi,edi
    0x237a7f6: cmp    eax,0x3
    0x237a7f9: cmove  edi,eax
    0x237a7fc: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237a801: mov    rdi,r15
    0x237a804: mov    rsi,rax
    0x237a807: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237a80c: mov    rdi,r15
    0x237a80f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a814: lea    rdx,[rip+0xb22c54]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237a81b: mov    rdi,r15
    0x237a81e: mov    esi,eax
    0x237a820: add    rsp,0x8
    0x237a824: pop    rbx
    0x237a825: pop    r14
    0x237a827: pop    r15
    0x237a829: pop    rbp
    0x237a82a: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a82f: add    rsp,0x8
    0x237a833: pop    rbx
    0x237a834: pop    r14
    0x237a836: pop    r15
    0x237a838: pop    rbp
    0x237a839: ret
    */
    xp2::unimplemented(0x237a740);
}

// XP2 pending 0x237a9b0
GameTurnMaxReached::~GameTurnMaxReached() {
    /* XP2 assembly
    0x237a9b0: push   rbx
    0x237a9b1: mov    rbx,rdi
    0x237a9b4: call   1edbd90 <GameEffects::Requirements::GameTurnMaxReached::~GameTurnMaxReached()@plt>
    0x237a9b9: mov    rdi,rbx
    0x237a9bc: pop    rbx
    0x237a9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237a9b0);
}

} // namespace xp2::GameEffects::Requirements

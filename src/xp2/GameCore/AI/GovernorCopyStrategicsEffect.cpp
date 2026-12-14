#include "xp2/GameCore/AI/GovernorCopyStrategicsEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20d24b0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * GovernorCopyStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d24b0: xor    eax,eax
    0x20d24b2: ret
    */
    xp2::unimplemented(0x20d24b0);
}

// XP2 pending 0x20d24c0
bool GovernorCopyStrategicsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d24c0: push   rbp
    0x20d24c1: push   r15
    0x20d24c3: push   r14
    0x20d24c5: push   r13
    0x20d24c7: push   r12
    0x20d24c9: push   rbx
    0x20d24ca: sub    rsp,0x38
    0x20d24ce: mov    QWORD PTR [rsp+0x10],rsi
    0x20d24d3: cmp    QWORD PTR [rsi+0x70],0x0
    0x20d24d8: je     20d25f9
    0x20d24de: mov    rax,QWORD PTR [rsp+0x10]
    0x20d24e3: cmp    QWORD PTR [rax+0x80],0x0
    0x20d24eb: je     20d25f9
    0x20d24f1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d24f6: mov    rbx,rax
    0x20d24f9: mov    rax,QWORD PTR [rsp+0x10]
    0x20d24fe: mov    rdi,QWORD PTR [rax+0x70]
    0x20d2502: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20d2507: mov    rdi,rbx
    0x20d250a: mov    esi,eax
    0x20d250c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d2511: mov    rdi,rax
    0x20d2514: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20d2519: mov    QWORD PTR [rsp+0x18],rax
    0x20d251e: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d2523: mov    rbp,rax
    0x20d2526: mov    rdi,rbp
    0x20d2529: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20d252e: mov    rbx,rax
    0x20d2531: mov    rdi,rbp
    0x20d2534: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20d2539: mov    rbp,rax
    0x20d253c: cmp    rbx,rbp
    0x20d253f: je     20d25f9
    0x20d2545: mov    r13,QWORD PTR [rsp+0x10]
    0x20d254a: nop    WORD PTR [rax+rax*1+0x0]
    0x20d2550: mov    rdi,QWORD PTR [rbx]
    0x20d2553: call   1f86880 <GameCore::Definition::Resource::GetResourceTypeHash() const@plt>
    0x20d2558: cmp    eax,0xc163880a
    0x20d255d: jne    20d25ec
    0x20d2563: mov    rdi,QWORD PTR [rbx]
    0x20d2566: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d256b: xor    edx,edx
    0x20d256d: mov    ecx,0x1
    0x20d2572: mov    rdi,QWORD PTR [rsp+0x18]
    0x20d2577: mov    esi,eax
    0x20d2579: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x20d257e: test   eax,eax
    0x20d2580: jle    20d25ec
    0x20d2582: mov    rax,QWORD PTR [r13+0x80]
    0x20d2589: mov    QWORD PTR [rsp+0x20],rax
    0x20d258e: mov    rdi,QWORD PTR [rbx]
    0x20d2591: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d2596: mov    r15d,eax
    0x20d2599: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20d25a2: lea    r14,[rsp+0x28]
    0x20d25a7: mov    rdi,r14
    0x20d25aa: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d25af: mov    r9d,DWORD PTR [r13+0xb4]
    0x20d25b6: mov    eax,DWORD PTR [r13+0xb8]
    0x20d25bd: mov    DWORD PTR [rsp],eax
    0x20d25c0: mov    ecx,0x1
    0x20d25c5: lea    r12,[rsp+0x30]
    0x20d25ca: mov    rdi,r12
    0x20d25cd: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d25d2: mov    edx,r15d
    0x20d25d5: mov    r8,r14
    0x20d25d8: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20d25dd: mov    rdi,r12
    0x20d25e0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d25e5: add    DWORD PTR [r13+0xc0],eax
    0x20d25ec: add    rbx,0x8
    0x20d25f0: cmp    rbp,rbx
    0x20d25f3: jne    20d2550
    0x20d25f9: mov    al,0x1
    0x20d25fb: add    rsp,0x38
    0x20d25ff: pop    rbx
    0x20d2600: pop    r12
    0x20d2602: pop    r13
    0x20d2604: pop    r14
    0x20d2606: pop    r15
    0x20d2608: pop    rbp
    0x20d2609: ret
    */
    xp2::unimplemented(0x20d24c0);
}

} // namespace xp2::GameCore::AI

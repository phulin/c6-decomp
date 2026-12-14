#include "xp2/GameCore/AI/GovernorCopyLuxuriesEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20d2350
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * GovernorCopyLuxuriesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d2350: xor    eax,eax
    0x20d2352: ret
    */
    xp2::unimplemented(0x20d2350);
}

// XP2 pending 0x20d2360
bool GovernorCopyLuxuriesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d2360: push   rbp
    0x20d2361: push   r15
    0x20d2363: push   r14
    0x20d2365: push   r13
    0x20d2367: push   r12
    0x20d2369: push   rbx
    0x20d236a: sub    rsp,0x38
    0x20d236e: mov    QWORD PTR [rsp+0x10],rsi
    0x20d2373: cmp    QWORD PTR [rsi+0x70],0x0
    0x20d2378: je     20d2499
    0x20d237e: mov    rax,QWORD PTR [rsp+0x10]
    0x20d2383: cmp    QWORD PTR [rax+0x80],0x0
    0x20d238b: je     20d2499
    0x20d2391: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d2396: mov    rbx,rax
    0x20d2399: mov    rax,QWORD PTR [rsp+0x10]
    0x20d239e: mov    rdi,QWORD PTR [rax+0x70]
    0x20d23a2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20d23a7: mov    rdi,rbx
    0x20d23aa: mov    esi,eax
    0x20d23ac: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d23b1: mov    rdi,rax
    0x20d23b4: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20d23b9: mov    QWORD PTR [rsp+0x18],rax
    0x20d23be: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d23c3: mov    rbp,rax
    0x20d23c6: mov    rdi,rbp
    0x20d23c9: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20d23ce: mov    rbx,rax
    0x20d23d1: mov    rdi,rbp
    0x20d23d4: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20d23d9: mov    rbp,rax
    0x20d23dc: cmp    rbx,rbp
    0x20d23df: je     20d2499
    0x20d23e5: mov    r13,QWORD PTR [rsp+0x10]
    0x20d23ea: nop    WORD PTR [rax+rax*1+0x0]
    0x20d23f0: mov    rdi,QWORD PTR [rbx]
    0x20d23f3: call   1f86880 <GameCore::Definition::Resource::GetResourceTypeHash() const@plt>
    0x20d23f8: cmp    eax,0xa9f06a65
    0x20d23fd: jne    20d248c
    0x20d2403: mov    rdi,QWORD PTR [rbx]
    0x20d2406: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d240b: xor    edx,edx
    0x20d240d: mov    ecx,0x1
    0x20d2412: mov    rdi,QWORD PTR [rsp+0x18]
    0x20d2417: mov    esi,eax
    0x20d2419: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x20d241e: test   eax,eax
    0x20d2420: jle    20d248c
    0x20d2422: mov    rax,QWORD PTR [r13+0x80]
    0x20d2429: mov    QWORD PTR [rsp+0x20],rax
    0x20d242e: mov    rdi,QWORD PTR [rbx]
    0x20d2431: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d2436: mov    r15d,eax
    0x20d2439: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20d2442: lea    r14,[rsp+0x28]
    0x20d2447: mov    rdi,r14
    0x20d244a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d244f: mov    r9d,DWORD PTR [r13+0xb4]
    0x20d2456: mov    eax,DWORD PTR [r13+0xb8]
    0x20d245d: mov    DWORD PTR [rsp],eax
    0x20d2460: mov    ecx,0x1
    0x20d2465: lea    r12,[rsp+0x30]
    0x20d246a: mov    rdi,r12
    0x20d246d: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d2472: mov    edx,r15d
    0x20d2475: mov    r8,r14
    0x20d2478: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20d247d: mov    rdi,r12
    0x20d2480: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d2485: add    DWORD PTR [r13+0xc0],eax
    0x20d248c: add    rbx,0x8
    0x20d2490: cmp    rbp,rbx
    0x20d2493: jne    20d23f0
    0x20d2499: mov    al,0x1
    0x20d249b: add    rsp,0x38
    0x20d249f: pop    rbx
    0x20d24a0: pop    r12
    0x20d24a2: pop    r13
    0x20d24a4: pop    r14
    0x20d24a6: pop    r15
    0x20d24a8: pop    rbp
    0x20d24a9: ret
    */
    xp2::unimplemented(0x20d2360);
}

} // namespace xp2::GameCore::AI

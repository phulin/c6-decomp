#include "xp2/GameCore/AI/MountainTunnelEffect.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20d71a0
xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * MountainTunnelEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d71a0: xor    eax,eax
    0x20d71a2: ret
    */
    xp2::unimplemented(0x20d71a0);
}

// XP2 pending 0x20d71b0
bool MountainTunnelEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d71b0: push   r15
    0x20d71b2: push   r14
    0x20d71b4: push   r12
    0x20d71b6: push   rbx
    0x20d71b7: sub    rsp,0xb8
    0x20d71be: mov    rbx,rsi
    0x20d71c1: cmp    QWORD PTR [rbx+0x88],0x0
    0x20d71c9: je     20d7336
    0x20d71cf: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d71d7: je     20d7336
    0x20d71dd: mov    DWORD PTR [rsp+0x24],0x0
    0x20d71e5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20d71ea: mov    r14,rax
    0x20d71ed: mov    rdi,r14
    0x20d71f0: call   1e6b190 <GameCore::Map::Route::Manager::Get(GameCore::Map::IInstance const&)@plt>
    0x20d71f5: mov    BYTE PTR [rsp+0x23],0x0
    0x20d71fa: mov    BYTE PTR [rsp+0x22],0x0
    0x20d71ff: mov    r15,QWORD PTR [rbx+0x88]
    0x20d7206: lea    rcx,[rsp+0x24]
    0x20d720b: mov    QWORD PTR [rsp+0x60],rcx
    0x20d7210: mov    QWORD PTR [rsp+0x68],rax
    0x20d7215: lea    rax,[rsp+0x23]
    0x20d721a: mov    QWORD PTR [rsp+0x70],rax
    0x20d721f: lea    rax,[rsp+0x22]
    0x20d7224: mov    QWORD PTR [rsp+0x78],rax
    0x20d7229: movups xmm0,XMMWORD PTR [rsp+0x60]
    0x20d722e: movups xmm1,XMMWORD PTR [rsp+0x70]
    0x20d7233: movups XMMWORD PTR [rsp+0x10],xmm1
    0x20d7238: movups XMMWORD PTR [rsp],xmm0
    0x20d723c: lea    r12,[rsp+0x80]
    0x20d7244: mov    rdi,r12
    0x20d7247: call   20d7360 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::MountainTunnelEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3, void>(GameCore::AI::MountainTunnelEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3)>
    0x20d724c: mov    edx,0x1
    0x20d7251: mov    rdi,r14
    0x20d7254: mov    rsi,r15
    0x20d7257: mov    rcx,r12
    0x20d725a: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20d725f: lea    rdi,[rsp+0x80]
    0x20d7267: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20d726c: cmp    BYTE PTR [rsp+0x23],0x0
    0x20d7271: jne    20d7336
    0x20d7277: mov    al,BYTE PTR [rsp+0x22]
    0x20d727b: test   al,al
    0x20d727d: je     20d7336
    0x20d7283: mov    rsi,QWORD PTR [rbx+0x80]
    0x20d728a: lea    r14,[rsp+0x50]
    0x20d728f: mov    rdi,r14
    0x20d7292: call   1e4fb40 <GameCore::AI::ValueManager::GetBestTradeRouteValue(GameCore::Player::Instance const*)@plt>
    0x20d7297: mov    esi,DWORD PTR [rsp+0x24]
    0x20d729b: lea    r15,[rsp+0x28]
    0x20d72a0: mov    rdi,r15
    0x20d72a3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d72a8: lea    r12,[rsp+0x48]
    0x20d72ad: mov    rdi,r12
    0x20d72b0: mov    rsi,r14
    0x20d72b3: mov    rdx,r15
    0x20d72b6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d72bb: lea    r14,[rsp+0x40]
    0x20d72c0: movss  xmm0,DWORD PTR [rip+0xd2508c]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20d72c8: mov    rdi,r14
    0x20d72cb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d72d0: lea    r15,[rsp+0x58]
    0x20d72d5: mov    rdi,r15
    0x20d72d8: mov    rsi,r12
    0x20d72db: mov    rdx,r14
    0x20d72de: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d72e3: lea    r14,[rsp+0x38]
    0x20d72e8: mov    rdi,r14
    0x20d72eb: mov    rsi,r15
    0x20d72ee: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d72f3: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d72fb: lea    r15,[rsp+0x30]
    0x20d7300: mov    rdi,r15
    0x20d7303: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d7308: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d730e: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d7315: lea    r12,[rsp+0x28]
    0x20d731a: mov    rdi,r12
    0x20d731d: mov    rsi,r14
    0x20d7320: mov    rdx,r15
    0x20d7323: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d7328: mov    rdi,r12
    0x20d732b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7330: add    DWORD PTR [rbx+0xc0],eax
    0x20d7336: mov    al,0x1
    0x20d7338: add    rsp,0xb8
    0x20d733f: pop    rbx
    0x20d7340: pop    r12
    0x20d7342: pop    r14
    0x20d7344: pop    r15
    0x20d7346: ret
    0x20d7347: mov    rbx,rax
    0x20d734a: lea    rdi,[rsp+0x80]
    0x20d7352: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20d7357: mov    rdi,rbx
    0x20d735a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20d71b0);
}

} // namespace xp2::GameCore::AI

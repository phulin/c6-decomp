#include "xp2/GameCore/AI/UnitNearestCityAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bced0
void UnitNearestCityAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bced0: cmp    QWORD PTR [rsi+0x90],0x0
    0x20bced8: je     20bcee4
    0x20bceda: mov    DWORD PTR [rsi+0xd0],0x0
    0x20bcee4: ret
    */
    xp2::unimplemented(0x20bced0);
}

// XP2 pending 0x20bcef0
bool UnitNearestCityAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcef0: push   r15
    0x20bcef2: push   r14
    0x20bcef4: push   rbx
    0x20bcef5: mov    rbx,rsi
    0x20bcef8: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bceff: test   rdi,rdi
    0x20bcf02: je     20bcf0d
    0x20bcf04: cmp    DWORD PTR [rbx+0xd0],0x0
    0x20bcf0b: jle    20bcf11
    0x20bcf0d: xor    eax,eax
    0x20bcf0f: jmp    20bcf65
    0x20bcf11: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bcf16: mov    edi,eax
    0x20bcf18: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bcf1d: mov    rdi,rax
    0x20bcf20: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bcf25: mov    r14,rax
    0x20bcf28: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bcf2f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20bcf34: mov    r15,rax
    0x20bcf37: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bcf3e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bcf43: mov    edx,0x1
    0x20bcf48: mov    rdi,r14
    0x20bcf4b: mov    rsi,r15
    0x20bcf4e: mov    ecx,eax
    0x20bcf50: call   1ea3d40 <GameCore::Player::Cities::FindClosest(GameCore::Map::Plot::Instance const*, bool, GameCore::PlayerTypes) const@plt>
    0x20bcf55: mov    QWORD PTR [rbx+0x70],rax
    0x20bcf59: mov    DWORD PTR [rbx+0xd0],0x1
    0x20bcf63: mov    al,0x1
    0x20bcf65: pop    rbx
    0x20bcf66: pop    r14
    0x20bcf68: pop    r15
    0x20bcf6a: ret
    */
    xp2::unimplemented(0x20bcef0);
}

// XP2 pending 0x20bcf70
void UnitNearestCityAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcf70: mov    QWORD PTR [rsi+0x70],0x0
    0x20bcf78: ret
    */
    xp2::unimplemented(0x20bcf70);
}

} // namespace xp2::GameCore::AI

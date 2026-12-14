#include "xp2/GameCore/AI/PlotAdjacentToOwnerRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ee0b0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToOwnerRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee0b0: xor    eax,eax
    0x20ee0b2: ret
    */
    xp2::unimplemented(0x20ee0b0);
}

// XP2 pending 0x20ee0c0
bool PlotAdjacentToOwnerRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee0c0: push   r15
    0x20ee0c2: push   r14
    0x20ee0c4: push   r12
    0x20ee0c6: push   rbx
    0x20ee0c7: sub    rsp,0x18
    0x20ee0cb: mov    r14,rsi
    0x20ee0ce: mov    rdi,QWORD PTR [r14+0x80]
    0x20ee0d5: test   rdi,rdi
    0x20ee0d8: je     20ee1ca
    0x20ee0de: cmp    QWORD PTR [r14+0x90],0x0
    0x20ee0e6: je     20ee1ca
    0x20ee0ec: cmp    DWORD PTR [r14+0x5c],0xffffffff
    0x20ee0f1: je     20ee17d
    0x20ee0f7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ee0fc: mov    rbx,rax
    0x20ee0ff: mov    rdi,rbx
    0x20ee102: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x20ee107: mov    QWORD PTR [rsp+0x10],rax
    0x20ee10c: mov    rdi,rbx
    0x20ee10f: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x20ee114: mov    QWORD PTR [rsp+0x8],rax
    0x20ee119: lea    rdi,[rsp+0x10]
    0x20ee11e: lea    rsi,[rsp+0x8]
    0x20ee123: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ee128: test   al,al
    0x20ee12a: je     20ee17d
    0x20ee12c: lea    r12,[rsp+0x10]
    0x20ee131: lea    r15,[rsp+0x8]
    0x20ee136: cs nop WORD PTR [rax+rax*1+0x0]
    0x20ee140: mov    rdi,r12
    0x20ee143: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20ee148: mov    rbx,rax
    0x20ee14b: mov    rdi,rbx
    0x20ee14e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ee153: cmp    eax,DWORD PTR [r14+0x5c]
    0x20ee157: jne    20ee166
    0x20ee159: mov    rdi,rbx
    0x20ee15c: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20ee161: cmp    eax,0xffffffff
    0x20ee164: je     20ee1e1
    0x20ee166: mov    rdi,r12
    0x20ee169: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20ee16e: mov    rdi,r12
    0x20ee171: mov    rsi,r15
    0x20ee174: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ee179: test   al,al
    0x20ee17b: jne    20ee140
    0x20ee17d: mov    rdi,QWORD PTR [r14+0x90]
    0x20ee184: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20ee189: cmp    eax,0xffffffff
    0x20ee18c: je     20ee1ca
    0x20ee18e: mov    rdi,QWORD PTR [r14+0x80]
    0x20ee195: call   1e47750 <GameCore::Player::Instance::GetBehaviorTreeManager() const@plt>
    0x20ee19a: mov    rbx,rax
    0x20ee19d: mov    rdi,QWORD PTR [r14+0x90]
    0x20ee1a4: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20ee1a9: mov    rdi,rbx
    0x20ee1ac: mov    esi,eax
    0x20ee1ae: call   1f71d20 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int) const@plt>
    0x20ee1b3: test   rax,rax
    0x20ee1b6: je     20ee1ca
    0x20ee1b8: mov    rdi,rax
    0x20ee1bb: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x20ee1c0: mov    rcx,rax
    0x20ee1c3: mov    al,0x1
    0x20ee1c5: test   rcx,rcx
    0x20ee1c8: jne    20ee1d5
    0x20ee1ca: cmp    QWORD PTR [r14+0x80],0x0
    0x20ee1d2: setne  al
    0x20ee1d5: add    rsp,0x18
    0x20ee1d9: pop    rbx
    0x20ee1da: pop    r12
    0x20ee1dc: pop    r14
    0x20ee1de: pop    r15
    0x20ee1e0: ret
    0x20ee1e1: xor    eax,eax
    0x20ee1e3: jmp    20ee1d5
    */
    xp2::unimplemented(0x20ee0c0);
}

} // namespace xp2::GameCore::AI

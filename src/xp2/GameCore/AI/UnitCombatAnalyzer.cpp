#include "xp2/GameCore/AI/UnitCombatAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bcde0
void UnitCombatAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcde0: push   rbx
    0x20bcde1: mov    rbx,rsi
    0x20bcde4: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bcdec: jne    20bce0d
    0x20bcdee: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bcdf5: test   rdi,rdi
    0x20bcdf8: je     20bce0d
    0x20bcdfa: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bcdff: mov    edi,eax
    0x20bce01: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bce06: mov    QWORD PTR [rbx+0x80],rax
    0x20bce0d: mov    DWORD PTR [rbx+0xd0],0xffffffff
    0x20bce17: pop    rbx
    0x20bce18: ret
    */
    xp2::unimplemented(0x20bcde0);
}

// XP2 pending 0x20bce20
bool UnitCombatAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bce20: push   rbp
    0x20bce21: push   r14
    0x20bce23: push   rbx
    0x20bce24: mov    rbx,rsi
    0x20bce27: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bce2e: test   rdi,rdi
    0x20bce31: je     20bcea2
    0x20bce33: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bce38: mov    rdi,rax
    0x20bce3b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bce40: mov    r14,rax
    0x20bce43: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bce49: add    ebp,0x1
    0x20bce4c: mov    DWORD PTR [rbx+0xd0],ebp
    0x20bce52: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bce57: mov    rdi,rax
    0x20bce5a: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bce5f: cmp    ebp,eax
    0x20bce61: jge    20bcea2
    0x20bce63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bce70: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bce76: mov    rdi,r14
    0x20bce79: call   1f57bf0 <GameCore::AI::CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes) const@plt>
    0x20bce7e: mov    ebp,DWORD PTR [rbx+0xd0]
    0x20bce84: test   eax,eax
    0x20bce86: jne    20bcea9
    0x20bce88: add    ebp,0x1
    0x20bce8b: mov    DWORD PTR [rbx+0xd0],ebp
    0x20bce91: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bce96: mov    rdi,rax
    0x20bce99: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bce9e: cmp    ebp,eax
    0x20bcea0: jl     20bce70
    0x20bcea2: xor    eax,eax
    0x20bcea4: pop    rbx
    0x20bcea5: pop    r14
    0x20bcea7: pop    rbp
    0x20bcea8: ret
    0x20bcea9: mov    DWORD PTR [rbx+0x5c],ebp
    0x20bceac: mov    DWORD PTR [rbx+0x8],eax
    0x20bceaf: mov    al,0x1
    0x20bceb1: jmp    20bcea4
    */
    xp2::unimplemented(0x20bce20);
}

// XP2 pending 0x20bcec0
void UnitCombatAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bcec0: mov    DWORD PTR [rsi+0x5c],0xffffffff
    0x20bcec7: mov    DWORD PTR [rsi+0x8],0x0
    0x20bcece: ret
    */
    xp2::unimplemented(0x20bcec0);
}

} // namespace xp2::GameCore::AI

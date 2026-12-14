#include "xp2/GameCore/AI/AllUnitsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bbcb0
void AllUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbcb0: mov    QWORD PTR [rsi+0x90],0x0
    0x20bbcbb: mov    BYTE PTR [rsi+0xcc],0x0
    0x20bbcc2: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bbcca: je     20bbce1
    0x20bbccc: mov    QWORD PTR [rsi+0xd0],0x0
    0x20bbcd7: mov    DWORD PTR [rsi+0xd8],0x0
    0x20bbce1: ret
    */
    xp2::unimplemented(0x20bbcb0);
}

// XP2 pending 0x20bbcf0
bool AllUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbcf0: push   rbp
    0x20bbcf1: push   r15
    0x20bbcf3: push   r14
    0x20bbcf5: push   r13
    0x20bbcf7: push   r12
    0x20bbcf9: push   rbx
    0x20bbcfa: push   rax
    0x20bbcfb: mov    rbx,rsi
    0x20bbcfe: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bbd05: test   rdi,rdi
    0x20bbd08: je     20bbe16
    0x20bbd0e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bbd13: mov    rdi,rax
    0x20bbd16: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bbd1b: mov    r14,rax
    0x20bbd1e: mov    esi,DWORD PTR [rbx+0xd0]
    0x20bbd24: cmp    esi,0x3f
    0x20bbd27: jg     20bbe16
    0x20bbd2d: mov    r15,rsp
    0x20bbd30: mov    rdi,r14
    0x20bbd33: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x20bbd38: mov    r12,rax
    0x20bbd3b: mov    ebp,DWORD PTR [rbx+0xd4]
    0x20bbd41: jmp    20bbd69
    0x20bbd43: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbd50: mov    DWORD PTR [rbx+0xd8],0x0
    0x20bbd5a: mov    ebp,DWORD PTR [rbx+0xd4]
    0x20bbd60: add    ebp,0x1
    0x20bbd63: mov    DWORD PTR [rbx+0xd4],ebp
    0x20bbd69: mov    rdi,r12
    0x20bbd6c: call   1f620f0 <GameCore::AI::ArmyKnowledge::size() const@plt>
    0x20bbd71: cmp    ebp,eax
    0x20bbd73: jge    20bbdf0
    0x20bbd75: mov    r13d,DWORD PTR [rbx+0xd4]
    0x20bbd7c: nop    DWORD PTR [rax+0x0]
    0x20bbd80: mov    ebp,DWORD PTR [rbx+0xd8]
    0x20bbd86: add    ebp,0x1
    0x20bbd89: mov    DWORD PTR [rbx+0xd8],ebp
    0x20bbd8f: mov    rdi,r12
    0x20bbd92: mov    esi,r13d
    0x20bbd95: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x20bbd9a: cmp    ebp,eax
    0x20bbd9c: jge    20bbd50
    0x20bbd9e: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bbda5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bbdaa: mov    ebp,eax
    0x20bbdac: mov    edx,DWORD PTR [rbx+0xd8]
    0x20bbdb2: mov    rdi,r12
    0x20bbdb5: mov    esi,r13d
    0x20bbdb8: call   1e92bc0 <GameCore::AI::ArmyKnowledge::GetUnit(unsigned int, unsigned int) const@plt>
    0x20bbdbd: mov    rdi,r15
    0x20bbdc0: mov    esi,ebp
    0x20bbdc2: mov    edx,eax
    0x20bbdc4: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x20bbdc9: mov    rdi,r15
    0x20bbdcc: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x20bbdd1: mov    QWORD PTR [rbx+0x90],rax
    0x20bbdd8: test   rax,rax
    0x20bbddb: je     20bbd80
    0x20bbddd: mov    rdi,rax
    0x20bbde0: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x20bbde5: test   al,al
    0x20bbde7: jne    20bbd80
    0x20bbde9: jmp    20bbe1a
    0x20bbdeb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bbdf0: mov    DWORD PTR [rbx+0xd4],0x0
    0x20bbdfa: mov    ecx,DWORD PTR [rbx+0xd0]
    0x20bbe00: lea    esi,[rcx+0x1]
    0x20bbe03: mov    DWORD PTR [rbx+0xd0],esi
    0x20bbe09: xor    eax,eax
    0x20bbe0b: cmp    ecx,0x3f
    0x20bbe0e: jl     20bbd30
    0x20bbe14: jmp    20bbe1c
    0x20bbe16: xor    eax,eax
    0x20bbe18: jmp    20bbe1c
    0x20bbe1a: mov    al,0x1
    0x20bbe1c: add    rsp,0x8
    0x20bbe20: pop    rbx
    0x20bbe21: pop    r12
    0x20bbe23: pop    r13
    0x20bbe25: pop    r14
    0x20bbe27: pop    r15
    0x20bbe29: pop    rbp
    0x20bbe2a: ret
    */
    xp2::unimplemented(0x20bbcf0);
}

// XP2 pending 0x20bbe30
void AllUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbe30: mov    QWORD PTR [rsi+0x90],0x0
    0x20bbe3b: ret
    */
    xp2::unimplemented(0x20bbe30);
}

} // namespace xp2::GameCore::AI

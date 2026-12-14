#include "xp2/GameCore/AI/AllianceCombatsAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20bbf00
void AllianceCombatsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbf00: push   rbx
    0x20bbf01: mov    rbx,rsi
    0x20bbf04: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bbf0c: jne    20bbf2d
    0x20bbf0e: mov    rdi,QWORD PTR [rbx+0x90]
    0x20bbf15: test   rdi,rdi
    0x20bbf18: je     20bbf2d
    0x20bbf1a: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20bbf1f: mov    edi,eax
    0x20bbf21: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bbf26: mov    QWORD PTR [rbx+0x80],rax
    0x20bbf2d: mov    DWORD PTR [rbx+0xd0],0xffffffff
    0x20bbf37: pop    rbx
    0x20bbf38: ret
    */
    xp2::unimplemented(0x20bbf00);
}

// XP2 pending 0x20bbf40
bool AllianceCombatsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bbf40: push   rbp
    0x20bbf41: push   r15
    0x20bbf43: push   r14
    0x20bbf45: push   r13
    0x20bbf47: push   r12
    0x20bbf49: push   rbx
    0x20bbf4a: push   rax
    0x20bbf4b: mov    r15,rsi
    0x20bbf4e: mov    rdi,QWORD PTR [r15+0x80]
    0x20bbf55: test   rdi,rdi
    0x20bbf58: je     20bc04c
    0x20bbf5e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bbf63: mov    rdi,rax
    0x20bbf66: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bbf6b: mov    r14,rax
    0x20bbf6e: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bbf75: add    ebx,0x1
    0x20bbf78: mov    DWORD PTR [r15+0xd0],ebx
    0x20bbf7f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bbf84: mov    rdi,rax
    0x20bbf87: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bbf8c: cmp    ebx,eax
    0x20bbf8e: jge    20bc04c
    0x20bbf94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bbfa0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bbfa5: mov    rdi,rax
    0x20bbfa8: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x20bbfad: mov    r12,rax
    0x20bbfb0: mov    rdi,r12
    0x20bbfb3: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20bbfb8: mov    rbx,rax
    0x20bbfbb: mov    rdi,r12
    0x20bbfbe: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20bbfc3: mov    r12,rax
    0x20bbfc6: cmp    rbx,r12
    0x20bbfc9: je     20bc026
    0x20bbfcb: xor    r13d,r13d
    0x20bbfce: xchg   ax,ax
    0x20bbfd0: mov    ebp,DWORD PTR [rbx]
    0x20bbfd2: mov    rdi,QWORD PTR [r15+0x80]
    0x20bbfd9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20bbfde: cmp    ebp,eax
    0x20bbfe0: je     20bc018
    0x20bbfe2: mov    rdi,QWORD PTR [r15+0x80]
    0x20bbfe9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20bbfee: mov    esi,DWORD PTR [rbx]
    0x20bbff0: mov    rdi,rax
    0x20bbff3: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20bbff8: test   al,al
    0x20bbffa: je     20bc018
    0x20bbffc: mov    esi,DWORD PTR [rbx]
    0x20bbffe: mov    rdi,r14
    0x20bc001: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x20bc006: mov    esi,DWORD PTR [r15+0xd0]
    0x20bc00d: mov    rdi,rax
    0x20bc010: call   1e99970 <GameCore::AI::ArmyKnowledge::operator[](unsigned int) const@plt>
    0x20bc015: add    r13d,eax
    0x20bc018: add    rbx,0x4
    0x20bc01c: cmp    r12,rbx
    0x20bc01f: jne    20bbfd0
    0x20bc021: test   r13d,r13d
    0x20bc024: jne    20bc05d
    0x20bc026: mov    ebx,DWORD PTR [r15+0xd0]
    0x20bc02d: add    ebx,0x1
    0x20bc030: mov    DWORD PTR [r15+0xd0],ebx
    0x20bc037: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bc03c: mov    rdi,rax
    0x20bc03f: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x20bc044: cmp    ebx,eax
    0x20bc046: jl     20bbfa0
    0x20bc04c: xor    eax,eax
    0x20bc04e: add    rsp,0x8
    0x20bc052: pop    rbx
    0x20bc053: pop    r12
    0x20bc055: pop    r13
    0x20bc057: pop    r14
    0x20bc059: pop    r15
    0x20bc05b: pop    rbp
    0x20bc05c: ret
    0x20bc05d: mov    eax,DWORD PTR [r15+0xd0]
    0x20bc064: mov    DWORD PTR [r15+0x5c],eax
    0x20bc068: mov    DWORD PTR [r15+0x8],r13d
    0x20bc06c: mov    al,0x1
    0x20bc06e: jmp    20bc04e
    */
    xp2::unimplemented(0x20bbf40);
}

// XP2 pending 0x20bc070
void AllianceCombatsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    /* XP2 assembly
    0x20bc070: mov    DWORD PTR [rsi+0x5c],0xffffffff
    0x20bc077: mov    DWORD PTR [rsi+0x8],0x0
    0x20bc07e: ret
    */
    xp2::unimplemented(0x20bc070);
}

} // namespace xp2::GameCore::AI

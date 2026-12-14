#include "xp2/GameCore/Rules/Players/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Players::Shared {

// XP2 pending 0x26ae6b0
Instance::Instance() {
    /* XP2 assembly
    0x26ae6b0: ret
    */
    xp2::unimplemented(0x26ae6b0);
}

// XP2 pending 0x26ae740
const char * Instance::GetAgendaName(const char * szAgendaModifierID) {
    /* XP2 assembly
    0x26ae740: push   rbp
    0x26ae741: push   r15
    0x26ae743: push   r14
    0x26ae745: push   r13
    0x26ae747: push   r12
    0x26ae749: push   rbx
    0x26ae74a: push   rax
    0x26ae74b: mov    rbx,rsi
    0x26ae74e: test   rbx,rbx
    0x26ae751: je     26ae876
    0x26ae757: call   1e273b0 <GameCore::Context::Globals::GetGameplayDatabase()@plt>
    0x26ae75c: mov    r14,rax
    0x26ae75f: mov    rax,QWORD PTR [r14]
    0x26ae762: lea    rsi,[rip+0x855358]        # 2f03ac1 <typeinfo name for GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}+0x1b1>
    0x26ae769: mov    edx,0xffffffff
    0x26ae76e: mov    rdi,r14
    0x26ae771: call   QWORD PTR [rax+0x18]
    0x26ae774: mov    r15,rax
    0x26ae777: test   r15,r15
    0x26ae77a: je     26ae876
    0x26ae780: mov    rax,QWORD PTR [r15]
    0x26ae783: mov    esi,0x1
    0x26ae788: mov    ecx,0xffffffff
    0x26ae78d: mov    rdi,r15
    0x26ae790: mov    rdx,rbx
    0x26ae793: call   QWORD PTR [rax+0x90]
    0x26ae799: lea    r12,[rip+0x85535b]        # 2f03afb <typeinfo name for GameCore::Message::Slot<GameCore::Quests::Manager, void, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes>(GameCore::Quests::Manager*, void (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes))::{lambda(GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)#1}+0x1eb>
    0x26ae7a0: jmp    26ae7b0
    0x26ae7a2: mov    rdi,r13
    0x26ae7a5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26ae7aa: nop    WORD PTR [rax+rax*1+0x0]
    0x26ae7b0: mov    rax,QWORD PTR [r15]
    0x26ae7b3: mov    rdi,r15
    0x26ae7b6: call   QWORD PTR [rax+0x20]
    0x26ae7b9: test   al,al
    0x26ae7bb: je     26ae865
    0x26ae7c1: mov    rax,QWORD PTR [r15]
    0x26ae7c4: xor    esi,esi
    0x26ae7c6: mov    rdi,r15
    0x26ae7c9: call   QWORD PTR [rax+0xe8]
    0x26ae7cf: mov    rbx,rax
    0x26ae7d2: test   rbx,rbx
    0x26ae7d5: je     26ae7b0
    0x26ae7d7: mov    rax,QWORD PTR [r14]
    0x26ae7da: mov    edx,0xffffffff
    0x26ae7df: mov    rdi,r14
    0x26ae7e2: mov    rsi,r12
    0x26ae7e5: call   QWORD PTR [rax+0x18]
    0x26ae7e8: mov    r13,rax
    0x26ae7eb: test   r13,r13
    0x26ae7ee: je     26ae7b0
    0x26ae7f0: mov    rax,QWORD PTR [r13+0x0]
    0x26ae7f4: mov    esi,0x1
    0x26ae7f9: mov    ecx,0xffffffff
    0x26ae7fe: mov    rdi,r13
    0x26ae801: mov    rdx,rbx
    0x26ae804: call   QWORD PTR [rax+0x90]
    0x26ae80a: nop    WORD PTR [rax+rax*1+0x0]
    0x26ae810: mov    rax,QWORD PTR [r13+0x0]
    0x26ae814: mov    rdi,r13
    0x26ae817: call   QWORD PTR [rax+0x20]
    0x26ae81a: test   al,al
    0x26ae81c: je     26ae856
    0x26ae81e: mov    rax,QWORD PTR [r13+0x0]
    0x26ae822: xor    esi,esi
    0x26ae824: mov    rdi,r13
    0x26ae827: call   QWORD PTR [rax+0xe8]
    0x26ae82d: mov    rbx,rax
    0x26ae830: test   rbx,rbx
    0x26ae833: je     26ae810
    0x26ae835: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x26ae83a: mov    rbp,rax
    0x26ae83d: mov    rdi,rbx
    0x26ae840: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26ae845: mov    rdi,rbp
    0x26ae848: mov    esi,eax
    0x26ae84a: call   1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    0x26ae84f: test   rax,rax
    0x26ae852: je     26ae810
    0x26ae854: jmp    26ae88a
    0x26ae856: mov    rax,QWORD PTR [r13+0x0]
    0x26ae85a: mov    rdi,r13
    0x26ae85d: call   QWORD PTR [rax+0x38]
    0x26ae860: jmp    26ae7a2
    0x26ae865: mov    rax,QWORD PTR [r15]
    0x26ae868: mov    rdi,r15
    0x26ae86b: call   QWORD PTR [rax+0x38]
    0x26ae86e: mov    rdi,r15
    0x26ae871: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26ae876: xor    ebx,ebx
    0x26ae878: mov    rax,rbx
    0x26ae87b: add    rsp,0x8
    0x26ae87f: pop    rbx
    0x26ae880: pop    r12
    0x26ae882: pop    r13
    0x26ae884: pop    r14
    0x26ae886: pop    r15
    0x26ae888: pop    rbp
    0x26ae889: ret
    0x26ae88a: mov    rdi,rax
    0x26ae88d: call   1f660c0 <GameCore::Definition::Agenda::GetName() const@plt>
    0x26ae892: mov    rbx,rax
    0x26ae895: mov    rdi,r13
    0x26ae898: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26ae89d: mov    rdi,r15
    0x26ae8a0: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26ae8a5: jmp    26ae878
    0x26ae8a7: jmp    26ae8bc
    0x26ae8a9: jmp    26ae8b3
    0x26ae8ab: jmp    26ae8bc
    0x26ae8ad: jmp    26ae8b3
    0x26ae8af: jmp    26ae8bc
    0x26ae8b1: jmp    26ae8b3
    0x26ae8b3: mov    r14,rax
    0x26ae8b6: jmp    26ae8c7
    0x26ae8b8: jmp    26ae8bc
    0x26ae8ba: jmp    26ae8bc
    0x26ae8bc: mov    r14,rax
    0x26ae8bf: mov    rdi,r13
    0x26ae8c2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26ae8c7: mov    rdi,r15
    0x26ae8ca: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x26ae8cf: mov    rdi,r14
    0x26ae8d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ae740);
}

} // namespace xp2::GameCore::Rules::Players::Shared

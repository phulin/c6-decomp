#include "GameCore/Definition/random_agenda.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2207d80
void RandomAgenda::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x2207d80: push   r14
    0x2207d82: push   rbx
    0x2207d83: push   rax
    0x2207d84: mov    rbx,rsi
    0x2207d87: mov    r14,rdi
    0x2207d8a: lea    rdi,[r14+0x20]
    0x2207d8e: test   rbx,rbx
    0x2207d91: je     2207da5
    0x2207d93: mov    rsi,rbx
    0x2207d96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207d9b: mov    rdi,rbx
    0x2207d9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2207da3: jmp    2207dac
    0x2207da5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2207daa: xor    eax,eax
    0x2207dac: mov    DWORD PTR [r14+0x18],eax
    0x2207db0: add    rsp,0x8
    0x2207db4: pop    rbx
    0x2207db5: pop    r14
    0x2207db7: ret
    */
    ::xp2::unimplemented(0x2207d80);
}

// XP2 pending 0x2244340
void RandomAgenda::Construct() {
    /* XP2 assembly
    0x2244340: push   r14
    0x2244342: push   rbx
    0x2244343: push   rax
    0x2244344: mov    rbx,rdi
    0x2244347: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224434c: mov    rax,QWORD PTR [rip+0x18ca71d]        # 3b0ea70 <vtable for GameCore::Definition::RandomAgenda+0xe7f48>
    0x2244353: add    rax,0x10
    0x2244357: mov    QWORD PTR [rbx],rax
    0x224435a: lea    rdi,[rbx+0x20]
    0x224435e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244363: add    rbx,0x30
    0x2244367: mov    rdi,rbx
    0x224436a: add    rsp,0x8
    0x224436e: pop    rbx
    0x224436f: pop    r14
    0x2244371: jmp    1f16160 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::DefinitionReferenceCollection()@plt>
    0x2244376: mov    r14,rax
    0x2244379: mov    rdi,rbx
    0x224437c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244381: mov    rdi,r14
    0x2244384: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2244340);
}

// XP2 pending 0x2244390
void RandomAgenda::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2244390: mov    DWORD PTR [rdi+0x10],esi
    0x2244393: ret
    */
    ::xp2::unimplemented(0x2244390);
}

// XP2 pending 0x22443a0
void RandomAgenda::SetGameLimit(int32_t gameLimit) {
    /* XP2 assembly
    0x22443a0: mov    DWORD PTR [rdi+0x1c],esi
    0x22443a3: ret
    */
    ::xp2::unimplemented(0x22443a0);
}

// XP2 pending 0x227f0f0
// XP2 pending 0x227f120
void RandomAgenda::Destruct() {
    /* XP2 assembly
    0x227f0f0: push   rbx
    0x227f0f1: mov    rbx,rdi
    0x227f0f4: mov    rax,QWORD PTR [rip+0x188f975]        # 3b0ea70 <vtable for GameCore::Definition::RandomAgenda+0xe7f48>
    0x227f0fb: add    rax,0x10
    0x227f0ff: mov    QWORD PTR [rbx],rax
    0x227f102: lea    rdi,[rbx+0x30]
    0x227f106: call   1e06f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::~DefinitionReferenceCollection()@plt>
    0x227f10b: lea    rdi,[rbx+0x20]
    0x227f10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f114: mov    rdi,rbx
    0x227f117: pop    rbx
    0x227f118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f120: push   rbx
    0x227f121: mov    rbx,rdi
    0x227f124: call   1f920d0 <GameCore::Definition::RandomAgenda::~RandomAgenda()@plt>
    0x227f129: mov    rdi,rbx
    0x227f12c: pop    rbx
    0x227f12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f0f0);
}

// XP2 pending 0x2282650
int32_t RandomAgenda::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282650: mov    eax,DWORD PTR [rdi+0x10]
    0x2282653: ret
    */
    ::xp2::unimplemented(0x2282650);
}

// XP2 pending 0x229bee0
void RandomAgenda::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229bee0: mov    QWORD PTR [rdi+0x28],rsi
    0x229bee4: ret
    */
    ::xp2::unimplemented(0x229bee0);
}

// XP2 pending 0x229c170
void RandomAgenda::SetLeaderCollection(GameCore::Definition::LeaderReferenceCollection && leaderCollection) {
    /* XP2 assembly
    0x229c170: add    rdi,0x30
    0x229c174: jmp    1e086d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader>&&)@plt>
    */
    ::xp2::unimplemented(0x229c170);
}

// XP2 pending 0x22f6170
void RandomAgenda::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f6170: mov    DWORD PTR [rdi+0x14],esi
    0x22f6173: ret
    */
    ::xp2::unimplemented(0x22f6170);
}

// XP2 pending 0x22f66a0
uint32_t RandomAgenda::GetTypeHash() const {
    /* XP2 assembly
    0x22f66a0: mov    eax,DWORD PTR [rdi+0x18]
    0x22f66a3: ret
    */
    ::xp2::unimplemented(0x22f66a0);
}

// XP2 pending 0x231d880
void RandomAgenda::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d880: push   r14
    0x231d882: push   rbx
    0x231d883: push   rax
    0x231d884: mov    r14,rsi
    0x231d887: mov    rbx,rdi
    0x231d88a: call   1e95ef0 <GameCore::Definition::RandomAgenda::GetTypeName() const@plt>
    0x231d88f: mov    rdi,rbx
    0x231d892: mov    rsi,r14
    0x231d895: mov    rdx,rax
    0x231d898: add    rsp,0x8
    0x231d89c: pop    rbx
    0x231d89d: pop    r14
    0x231d89f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d880);
}

// XP2 pending 0x231d8b0
const char * RandomAgenda::GetTypeName() const {
    /* XP2 assembly
    0x231d8b0: add    rdi,0x20
    0x231d8b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d8b0);
}

} // namespace GameCore::Definition

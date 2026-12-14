#include "GameCore/Definition/random_agenda_for_civic.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22080b0
void RandomAgendaForCivic::SetCivicType(const char * civicType) {
    /* XP2 assembly
    0x22080b0: push   r14
    0x22080b2: push   rbx
    0x22080b3: push   rax
    0x22080b4: mov    rbx,rsi
    0x22080b7: mov    r14,rdi
    0x22080ba: lea    rdi,[r14+0x20]
    0x22080be: test   rbx,rbx
    0x22080c1: je     22080d5
    0x22080c3: mov    rsi,rbx
    0x22080c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22080cb: mov    rdi,rbx
    0x22080ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22080d3: jmp    22080dc
    0x22080d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22080da: xor    eax,eax
    0x22080dc: mov    DWORD PTR [r14+0x18],eax
    0x22080e0: add    rsp,0x8
    0x22080e4: pop    rbx
    0x22080e5: pop    r14
    0x22080e7: ret
    */
    ::xp2::unimplemented(0x22080b0);
}

// XP2 pending 0x22080f0
void RandomAgendaForCivic::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x22080f0: add    rdi,0x28
    0x22080f4: test   rsi,rsi
    0x22080f7: je     22080fe
    0x22080f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22080fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22080f0);
}

// XP2 pending 0x22446c0
void RandomAgendaForCivic::Construct() {
    /* XP2 assembly
    0x22446c0: push   r15
    0x22446c2: push   r14
    0x22446c4: push   rbx
    0x22446c5: mov    rbx,rdi
    0x22446c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22446cd: mov    rax,QWORD PTR [rip+0x18d69cc]        # 3b1b0a0 <vtable for GameCore::Definition::RandomAgendaForCivic+0xf44b8>
    0x22446d4: add    rax,0x10
    0x22446d8: mov    QWORD PTR [rbx],rax
    0x22446db: lea    r14,[rbx+0x20]
    0x22446df: mov    rdi,r14
    0x22446e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22446e7: lea    rdi,[rbx+0x28]
    0x22446eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22446f0: add    rbx,0x30
    0x22446f4: mov    rdi,rbx
    0x22446f7: pop    rbx
    0x22446f8: pop    r14
    0x22446fa: pop    r15
    0x22446fc: jmp    1f4a0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::DefinitionReferenceCollection()@plt>
    0x2244701: mov    r15,rax
    0x2244704: mov    rdi,r14
    0x2244707: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224470c: jmp    2244711
    0x224470e: mov    r15,rax
    0x2244711: mov    rdi,rbx
    0x2244714: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244719: mov    rdi,r15
    0x224471c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22446c0);
}

// XP2 pending 0x2244730
void RandomAgendaForCivic::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2244730: mov    DWORD PTR [rdi+0x10],esi
    0x2244733: ret
    */
    ::xp2::unimplemented(0x2244730);
}

// XP2 pending 0x2244740
void RandomAgendaForCivic::SetNumAgendas(int32_t numAgendas) {
    /* XP2 assembly
    0x2244740: mov    DWORD PTR [rdi+0x1c],esi
    0x2244743: ret
    */
    ::xp2::unimplemented(0x2244740);
}

// XP2 pending 0x227f220
// XP2 pending 0x227f260
void RandomAgendaForCivic::Destruct() {
    /* XP2 assembly
    0x227f220: push   rbx
    0x227f221: mov    rbx,rdi
    0x227f224: mov    rax,QWORD PTR [rip+0x189be75]        # 3b1b0a0 <vtable for GameCore::Definition::RandomAgendaForCivic+0xf44b8>
    0x227f22b: add    rax,0x10
    0x227f22f: mov    QWORD PTR [rbx],rax
    0x227f232: lea    rdi,[rbx+0x30]
    0x227f236: call   1f11930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::~DefinitionReferenceCollection()@plt>
    0x227f23b: lea    rdi,[rbx+0x28]
    0x227f23f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f244: lea    rdi,[rbx+0x20]
    0x227f248: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f24d: mov    rdi,rbx
    0x227f250: pop    rbx
    0x227f251: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f260: push   rbx
    0x227f261: mov    rbx,rdi
    0x227f264: call   1f49200 <GameCore::Definition::RandomAgendaForCivic::~RandomAgendaForCivic()@plt>
    0x227f269: mov    rdi,rbx
    0x227f26c: pop    rbx
    0x227f26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f220);
}

// XP2 pending 0x229c240
int32_t RandomAgendaForCivic::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c240: mov    eax,DWORD PTR [rdi+0x10]
    0x229c243: ret
    */
    ::xp2::unimplemented(0x229c240);
}

// XP2 pending 0x229c510
void RandomAgendaForCivic::SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection) {
    /* XP2 assembly
    0x229c510: add    rdi,0x30
    0x229c514: jmp    1f79970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>&&)@plt>
    */
    ::xp2::unimplemented(0x229c510);
}

// XP2 pending 0x229c5d0
void RandomAgendaForCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x229c5d0: mov    QWORD PTR [rdi+0x48],rsi
    0x229c5d4: ret
    */
    ::xp2::unimplemented(0x229c5d0);
}

// XP2 pending 0x229c660
void RandomAgendaForCivic::SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference) {
    /* XP2 assembly
    0x229c660: mov    QWORD PTR [rdi+0x50],rsi
    0x229c664: ret
    */
    ::xp2::unimplemented(0x229c660);
}

// XP2 pending 0x22f77d0
void RandomAgendaForCivic::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f77d0: mov    DWORD PTR [rdi+0x14],esi
    0x22f77d3: ret
    */
    ::xp2::unimplemented(0x22f77d0);
}

// XP2 pending 0x22f7d00
uint32_t RandomAgendaForCivic::GetTypeHash() const {
    /* XP2 assembly
    0x22f7d00: mov    eax,DWORD PTR [rdi+0x18]
    0x22f7d03: ret
    */
    ::xp2::unimplemented(0x22f7d00);
}

// XP2 pending 0x231d960
void RandomAgendaForCivic::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d960: push   r14
    0x231d962: push   rbx
    0x231d963: push   rax
    0x231d964: mov    r14,rsi
    0x231d967: mov    rbx,rdi
    0x231d96a: call   1ec06f0 <GameCore::Definition::RandomAgendaForCivic::GetTypeName() const@plt>
    0x231d96f: mov    rdi,rbx
    0x231d972: mov    rsi,r14
    0x231d975: mov    rdx,rax
    0x231d978: add    rsp,0x8
    0x231d97c: pop    rbx
    0x231d97d: pop    r14
    0x231d97f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d960);
}

// XP2 pending 0x231d990
const char * RandomAgendaForCivic::GetTypeName() const {
    /* XP2 assembly
    0x231d990: add    rdi,0x20
    0x231d994: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d990);
}

} // namespace GameCore::Definition

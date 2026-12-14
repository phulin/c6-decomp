#include "GameCore/Definition/random_agenda_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22083b0
void RandomAgenda_XP2::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x22083b0: add    rdi,0x20
    0x22083b4: test   rsi,rsi
    0x22083b7: je     22083be
    0x22083b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22083be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22083b0);
}

// XP2 pending 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x22083d0: push   r14
    0x22083d2: push   rbx
    0x22083d3: push   rax
    0x22083d4: mov    rbx,rsi
    0x22083d7: mov    r14,rdi
    0x22083da: lea    rdi,[r14+0x28]
    0x22083de: test   rbx,rbx
    0x22083e1: je     22083f5
    0x22083e3: mov    rsi,rbx
    0x22083e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22083eb: mov    rdi,rbx
    0x22083ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22083f3: jmp    22083fc
    0x22083f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22083fa: xor    eax,eax
    0x22083fc: mov    DWORD PTR [r14+0x18],eax
    0x2208400: add    rsp,0x8
    0x2208404: pop    rbx
    0x2208405: pop    r14
    0x2208407: ret
    */
    ::xp2::unimplemented(0x22083d0);
}

// XP2 pending 0x2244e40
void RandomAgenda_XP2::Construct() {
    /* XP2 assembly
    0x2244e40: push   r15
    0x2244e42: push   r14
    0x2244e44: push   rbx
    0x2244e45: mov    rbx,rdi
    0x2244e48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244e4d: mov    rax,QWORD PTR [rip+0x18cc4dc]        # 3b11330 <vtable for GameCore::Definition::RandomAgenda_XP2+0xea6c8>
    0x2244e54: add    rax,0x10
    0x2244e58: mov    QWORD PTR [rbx],rax
    0x2244e5b: lea    r14,[rbx+0x20]
    0x2244e5f: mov    rdi,r14
    0x2244e62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244e67: lea    rdi,[rbx+0x28]
    0x2244e6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244e70: add    rbx,0x40
    0x2244e74: mov    rdi,rbx
    0x2244e77: pop    rbx
    0x2244e78: pop    r14
    0x2244e7a: pop    r15
    0x2244e7c: jmp    1f32610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::DefinitionReferenceCollection()@plt>
    0x2244e81: mov    r15,rax
    0x2244e84: mov    rdi,r14
    0x2244e87: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244e8c: jmp    2244e91
    0x2244e8e: mov    r15,rax
    0x2244e91: mov    rdi,rbx
    0x2244e94: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2244e99: mov    rdi,r15
    0x2244e9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2244e40);
}

// XP2 pending 0x2244eb0
void RandomAgenda_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2244eb0: mov    DWORD PTR [rdi+0x10],esi
    0x2244eb3: ret
    */
    ::xp2::unimplemented(0x2244eb0);
}

// XP2 pending 0x2244ec0
void RandomAgenda_XP2::SetIsRequiresReligion(bool requiresReligion) {
    /* XP2 assembly
    0x2244ec0: mov    al,BYTE PTR [rdi+0x30]
    0x2244ec3: and    al,0xfe
    0x2244ec5: or     al,sil
    0x2244ec8: mov    BYTE PTR [rdi+0x30],al
    0x2244ecb: ret
    */
    ::xp2::unimplemented(0x2244ec0);
}

// XP2 pending 0x227f310
// XP2 pending 0x227f350
void RandomAgenda_XP2::Destruct() {
    /* XP2 assembly
    0x227f310: push   rbx
    0x227f311: mov    rbx,rdi
    0x227f314: mov    rax,QWORD PTR [rip+0x1892015]        # 3b11330 <vtable for GameCore::Definition::RandomAgenda_XP2+0xea6c8>
    0x227f31b: add    rax,0x10
    0x227f31f: mov    QWORD PTR [rbx],rax
    0x227f322: lea    rdi,[rbx+0x40]
    0x227f326: call   1ef9460 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::~DefinitionReferenceCollection()@plt>
    0x227f32b: lea    rdi,[rbx+0x28]
    0x227f32f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f334: lea    rdi,[rbx+0x20]
    0x227f338: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f33d: mov    rdi,rbx
    0x227f340: pop    rbx
    0x227f341: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f350: push   rbx
    0x227f351: mov    rbx,rdi
    0x227f354: call   1dff4e0 <GameCore::Definition::RandomAgenda_XP2::~RandomAgenda_XP2()@plt>
    0x227f359: mov    rdi,rbx
    0x227f35c: pop    rbx
    0x227f35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f310);
}

// XP2 pending 0x229c760
int32_t RandomAgenda_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c760: mov    eax,DWORD PTR [rdi+0x10]
    0x229c763: ret
    */
    ::xp2::unimplemented(0x229c760);
}

// XP2 pending 0x229c780
void RandomAgenda_XP2::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) {
    /* XP2 assembly
    0x229c780: mov    QWORD PTR [rdi+0x38],rsi
    0x229c784: ret
    */
    ::xp2::unimplemented(0x229c780);
}

// XP2 pending 0x229c7b0
void RandomAgenda_XP2::SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x229c7b0: add    rdi,0x40
    0x229c7b4: jmp    1e59c60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>&&)@plt>
    */
    ::xp2::unimplemented(0x229c7b0);
}

// XP2 pending 0x22f69a0
void RandomAgenda_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f69a0: mov    DWORD PTR [rdi+0x14],esi
    0x22f69a3: ret
    */
    ::xp2::unimplemented(0x22f69a0);
}

// XP2 pending 0x231d8c0
void RandomAgenda_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d8c0: push   r14
    0x231d8c2: push   rbx
    0x231d8c3: push   rax
    0x231d8c4: mov    r14,rsi
    0x231d8c7: mov    rbx,rdi
    0x231d8ca: call   1e49ce0 <GameCore::Definition::RandomAgenda_XP2::GetTypeName() const@plt>
    0x231d8cf: mov    rdi,rbx
    0x231d8d2: mov    rsi,r14
    0x231d8d5: mov    rdx,rax
    0x231d8d8: add    rsp,0x8
    0x231d8dc: pop    rbx
    0x231d8dd: pop    r14
    0x231d8df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d8c0);
}

// XP2 pending 0x231d8f0
const char * RandomAgenda_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231d8f0: add    rdi,0x28
    0x231d8f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d8f0);
}

} // namespace GameCore::Definition

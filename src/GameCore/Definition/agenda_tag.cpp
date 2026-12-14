#include "GameCore/Definition/agenda_tag.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e8320
void AgendaTag::SetAgendaTagType(const char * agendaTagType) {
    /* XP2 assembly
    0x21e8320: push   r14
    0x21e8322: push   rbx
    0x21e8323: push   rax
    0x21e8324: mov    rbx,rsi
    0x21e8327: mov    r14,rdi
    0x21e832a: lea    rdi,[r14+0x20]
    0x21e832e: test   rbx,rbx
    0x21e8331: je     21e8345
    0x21e8333: mov    rsi,rbx
    0x21e8336: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e833b: mov    rdi,rbx
    0x21e833e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e8343: jmp    21e834c
    0x21e8345: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e834a: xor    eax,eax
    0x21e834c: mov    DWORD PTR [r14+0x18],eax
    0x21e8350: add    rsp,0x8
    0x21e8354: pop    rbx
    0x21e8355: pop    r14
    0x21e8357: ret
    */
    ::xp2::unimplemented(0x21e8320);
}

// XP2 pending 0x2220fa0
void AgendaTag::Construct() {
    /* XP2 assembly
    0x2220fa0: push   r14
    0x2220fa2: push   rbx
    0x2220fa3: push   rax
    0x2220fa4: mov    rbx,rdi
    0x2220fa7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2220fac: mov    rax,QWORD PTR [rip+0x18f1aad]        # 3b12a60 <vtable for GameCore::Definition::AgendaTag+0xef5b8>
    0x2220fb3: add    rax,0x10
    0x2220fb7: mov    QWORD PTR [rbx],rax
    0x2220fba: lea    rdi,[rbx+0x20]
    0x2220fbe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2220fc3: add    rbx,0x28
    0x2220fc7: mov    rdi,rbx
    0x2220fca: add    rsp,0x8
    0x2220fce: pop    rbx
    0x2220fcf: pop    r14
    0x2220fd1: jmp    1f2ca00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::DefinitionReferenceCollection()@plt>
    0x2220fd6: mov    r14,rax
    0x2220fd9: mov    rdi,rbx
    0x2220fdc: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220fe1: mov    rdi,r14
    0x2220fe4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2220fa0);
}

// XP2 pending 0x2220ff0
void AgendaTag::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2220ff0: mov    DWORD PTR [rdi+0x10],esi
    0x2220ff3: ret
    */
    ::xp2::unimplemented(0x2220ff0);
}

// XP2 pending 0x22782f0
// XP2 pending 0x2278320
void AgendaTag::Destruct() {
    /* XP2 assembly
    0x22782f0: push   rbx
    0x22782f1: mov    rbx,rdi
    0x22782f4: mov    rax,QWORD PTR [rip+0x189a765]        # 3b12a60 <vtable for GameCore::Definition::AgendaTag+0xef5b8>
    0x22782fb: add    rax,0x10
    0x22782ff: mov    QWORD PTR [rbx],rax
    0x2278302: lea    rdi,[rbx+0x28]
    0x2278306: call   1fa2530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::~DefinitionReferenceCollection()@plt>
    0x227830b: lea    rdi,[rbx+0x20]
    0x227830f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278314: mov    rdi,rbx
    0x2278317: pop    rbx
    0x2278318: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278320: push   rbx
    0x2278321: mov    rbx,rdi
    0x2278324: call   1ef3d50 <GameCore::Definition::AgendaTag::~AgendaTag()@plt>
    0x2278329: mov    rdi,rbx
    0x227832c: pop    rbx
    0x227832d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22782f0);
}

// XP2 pending 0x2282e00
int32_t AgendaTag::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282e00: mov    eax,DWORD PTR [rdi+0x10]
    0x2282e03: ret
    */
    ::xp2::unimplemented(0x2282e00);
}

// XP2 pending 0x2282e20
void AgendaTag::SetRandomAgendaCollection(GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection) {
    /* XP2 assembly
    0x2282e20: add    rdi,0x28
    0x2282e24: jmp    1f7fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>&&)@plt>
    */
    ::xp2::unimplemented(0x2282e20);
}

// XP2 pending 0x22a7940
void AgendaTag::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a7940: mov    DWORD PTR [rdi+0x14],esi
    0x22a7943: ret
    */
    ::xp2::unimplemented(0x22a7940);
}

// XP2 pending 0x22a7e70
uint32_t AgendaTag::GetTypeHash() const {
    /* XP2 assembly
    0x22a7e70: mov    eax,DWORD PTR [rdi+0x18]
    0x22a7e73: ret
    */
    ::xp2::unimplemented(0x22a7e70);
}

// XP2 pending 0x231a9e0
void AgendaTag::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231a9e0: push   r14
    0x231a9e2: push   rbx
    0x231a9e3: push   rax
    0x231a9e4: mov    r14,rsi
    0x231a9e7: mov    rbx,rdi
    0x231a9ea: call   1f3b960 <GameCore::Definition::AgendaTag::GetTypeName() const@plt>
    0x231a9ef: mov    rdi,rbx
    0x231a9f2: mov    rsi,r14
    0x231a9f5: mov    rdx,rax
    0x231a9f8: add    rsp,0x8
    0x231a9fc: pop    rbx
    0x231a9fd: pop    r14
    0x231a9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231a9e0);
}

// XP2 pending 0x231aa10
const char * AgendaTag::GetTypeName() const {
    /* XP2 assembly
    0x231aa10: add    rdi,0x20
    0x231aa14: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231aa10);
}

} // namespace GameCore::Definition

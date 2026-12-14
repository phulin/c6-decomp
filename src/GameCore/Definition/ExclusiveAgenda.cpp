#include "GameCore/Definition/ExclusiveAgenda.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f8620
void ExclusiveAgenda::SetAgendaOne(const char * agendaOne) {
    /* XP2 assembly
    0x21f8620: add    rdi,0x18
    0x21f8624: test   rsi,rsi
    0x21f8627: je     21f862e
    0x21f8629: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f862e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8620);
}

// XP2 pending 0x21f8640
void ExclusiveAgenda::SetAgendaTwo(const char * agendaTwo) {
    /* XP2 assembly
    0x21f8640: add    rdi,0x20
    0x21f8644: test   rsi,rsi
    0x21f8647: je     21f864e
    0x21f8649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f864e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8640);
}

// Linux XP2 RVA 0x2233400
ExclusiveAgenda::ExclusiveAgenda() = default;

// XP2 pending 0x2233460
void ExclusiveAgenda::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2233460: mov    DWORD PTR [rdi+0x10],esi
    0x2233463: ret
    */
    xp2::unimplemented(0x2233460);
}

// Linux XP2 RVA 0x227bbf0
// Linux XP2 RVA 0x227bc20
ExclusiveAgenda::~ExclusiveAgenda() = default;

// XP2 pending 0x2292930
int32_t ExclusiveAgenda::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292930: mov    eax,DWORD PTR [rdi+0x10]
    0x2292933: ret
    */
    xp2::unimplemented(0x2292930);
}

// XP2 pending 0x2292950
void ExclusiveAgenda::SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference) {
    /* XP2 assembly
    0x2292950: mov    QWORD PTR [rdi+0x28],rsi
    0x2292954: ret
    */
    xp2::unimplemented(0x2292950);
}

// XP2 pending 0x2292980
void ExclusiveAgenda::SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference) {
    /* XP2 assembly
    0x2292980: mov    QWORD PTR [rdi+0x30],rsi
    0x2292984: ret
    */
    xp2::unimplemented(0x2292980);
}

// XP2 pending 0x22ca5e0
void ExclusiveAgenda::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ca5e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ca5e3: ret
    */
    xp2::unimplemented(0x22ca5e0);
}

// XP2 pending 0x231bec0
void ExclusiveAgenda::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bec0: ret
    */
    xp2::unimplemented(0x231bec0);
}

} // namespace GameCore::Definition

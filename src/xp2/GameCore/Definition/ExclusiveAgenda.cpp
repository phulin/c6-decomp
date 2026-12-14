#include "xp2/GameCore/Definition/ExclusiveAgenda.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x2233400
ExclusiveAgenda::ExclusiveAgenda() {
    /* XP2 assembly
    0x2233400: push   r15
    0x2233402: push   r14
    0x2233404: push   rbx
    0x2233405: mov    rbx,rdi
    0x2233408: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223340d: mov    rax,QWORD PTR [rip+0x18dd2f4]        # 3b10708 <vtable for GameCore::Definition::ExclusiveAgenda+0xeb960>
    0x2233414: add    rax,0x10
    0x2233418: mov    QWORD PTR [rbx],rax
    0x223341b: lea    r14,[rbx+0x18]
    0x223341f: mov    rdi,r14
    0x2233422: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233427: lea    rdi,[rbx+0x20]
    0x223342b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233430: pop    rbx
    0x2233431: pop    r14
    0x2233433: pop    r15
    0x2233435: ret
    0x2233436: mov    r15,rax
    0x2233439: mov    rdi,r14
    0x223343c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2233441: jmp    2233446
    0x2233443: mov    r15,rax
    0x2233446: mov    rdi,rbx
    0x2233449: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223344e: mov    rdi,r15
    0x2233451: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2233400);
}

// XP2 pending 0x2233460
void ExclusiveAgenda::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2233460: mov    DWORD PTR [rdi+0x10],esi
    0x2233463: ret
    */
    xp2::unimplemented(0x2233460);
}

// XP2 pending 0x227bbf0
// XP2 pending 0x227bc20
ExclusiveAgenda::~ExclusiveAgenda() {
    /* XP2 assembly
    0x227bbf0: push   rbx
    0x227bbf1: mov    rbx,rdi
    0x227bbf4: mov    rax,QWORD PTR [rip+0x1894b0d]        # 3b10708 <vtable for GameCore::Definition::ExclusiveAgenda+0xeb960>
    0x227bbfb: add    rax,0x10
    0x227bbff: mov    QWORD PTR [rbx],rax
    0x227bc02: lea    rdi,[rbx+0x20]
    0x227bc06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bc0b: lea    rdi,[rbx+0x18]
    0x227bc0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bc14: mov    rdi,rbx
    0x227bc17: pop    rbx
    0x227bc18: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bc20: push   rbx
    0x227bc21: mov    rbx,rdi
    0x227bc24: call   1e12bb0 <GameCore::Definition::ExclusiveAgenda::~ExclusiveAgenda()@plt>
    0x227bc29: mov    rdi,rbx
    0x227bc2c: pop    rbx
    0x227bc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227bbf0);
}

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

} // namespace xp2::GameCore::Definition

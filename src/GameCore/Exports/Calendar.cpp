#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c78760
void Calendar::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c78770
void* Calendar::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c78780
Calendar::Calendar()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c787a0
Calendar::~Calendar() = default;

// Linux XP2 RVA 0x2c787b0
void * Calendar::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::ICalendar1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::ICalendar1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c78810
void Calendar::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c78820
void Calendar::MakeYearStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    /* XP2 assembly
    0x2c78820: movzx  eax,BYTE PTR [rsp+0x8]
    0x2c78825: mov    rdi,rsi
    0x2c78828: mov    esi,edx
    0x2c7882a: mov    edx,ecx
    0x2c7882c: mov    ecx,r8d
    0x2c7882f: mov    r8d,r9d
    0x2c78832: mov    r9d,eax
    0x2c78835: jmp    1e705b0 <GameCore::Game::Calendar::MakeYearStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    */
    xp2::unimplemented(0x2c78820);
}

// XP2 pending 0x2c78840
void Calendar::MakeDateStr(Localization::String & szString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    /* XP2 assembly
    0x2c78840: movzx  eax,BYTE PTR [rsp+0x8]
    0x2c78845: mov    rdi,rsi
    0x2c78848: mov    esi,edx
    0x2c7884a: mov    edx,ecx
    0x2c7884c: mov    ecx,r8d
    0x2c7884f: mov    r8d,r9d
    0x2c78852: mov    r9d,eax
    0x2c78855: jmp    1f53fa0 <GameCore::Game::Calendar::MakeDateStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    */
    xp2::unimplemented(0x2c78840);
}

// XP2 pending 0x2c78860
int Calendar::GetTurnYearForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    /* XP2 assembly
    0x2c78860: mov    edi,esi
    0x2c78862: mov    esi,edx
    0x2c78864: mov    edx,ecx
    0x2c78866: mov    ecx,r8d
    0x2c78869: jmp    1efeda0 <GameCore::Game::Calendar::GetTurnYearForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    */
    xp2::unimplemented(0x2c78860);
}

// XP2 pending 0x2c78870
int Calendar::GetTurnMonthForGame(int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra) {
    /* XP2 assembly
    0x2c78870: mov    edi,esi
    0x2c78872: mov    esi,edx
    0x2c78874: mov    edx,ecx
    0x2c78876: mov    ecx,r8d
    0x2c78879: jmp    1f66850 <GameCore::Game::Calendar::GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    */
    xp2::unimplemented(0x2c78870);
}

// XP2 pending 0x2c78880
unsigned int Calendar::GetEraOrder(unsigned int * pkDest, unsigned int uiDestSize) const {
    /* XP2 assembly
    0x2c78880: push   rbp
    0x2c78881: push   r15
    0x2c78883: push   r14
    0x2c78885: push   r13
    0x2c78887: push   r12
    0x2c78889: push   rbx
    0x2c7888a: sub    rsp,0x28
    0x2c7888e: mov    r15d,edx
    0x2c78891: mov    r14,rsi
    0x2c78894: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2c78899: mov    rbx,rax
    0x2c7889c: mov    rdi,rbx
    0x2c7889f: call   1eeab40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::size() const@plt>
    0x2c788a4: test   eax,eax
    0x2c788a6: je     2c78922
    0x2c788a8: lea    rbp,[rsp+0x8]
    0x2c788ad: mov    rdi,rbp
    0x2c788b0: call   1e95f30 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::vector()@plt>
    0x2c788b5: mov    rdi,rbx
    0x2c788b8: call   1eeab40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::size() const@plt>
    0x2c788bd: mov    rdi,rbp
    0x2c788c0: mov    esi,eax
    0x2c788c2: call   1eef4f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::resize(unsigned int)@plt>
    0x2c788c7: mov    rdi,rbx
    0x2c788ca: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x2c788cf: mov    r12,rax
    0x2c788d2: mov    rdi,rbx
    0x2c788d5: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x2c788da: mov    rbp,rax
    0x2c788dd: cmp    r12,rbp
    0x2c788e0: je     2c78926
    0x2c788e2: mov    DWORD PTR [rsp+0x4],r15d
    0x2c788e7: sub    rbp,r12
    0x2c788ea: xor    ebx,ebx
    0x2c788ec: lea    r13,[rsp+0x8]
    0x2c788f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c78900: mov    r15,QWORD PTR [r12+rbx*8]
    0x2c78904: mov    rdi,r13
    0x2c78907: mov    esi,ebx
    0x2c78909: call   1f68180 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::operator[](unsigned int)@plt>
    0x2c7890e: mov    QWORD PTR [rax],r15
    0x2c78911: add    rbx,0x1
    0x2c78915: add    rbp,0xfffffffffffffff8
    0x2c78919: jne    2c78900
    0x2c7891b: mov    r15d,DWORD PTR [rsp+0x4]
    0x2c78920: jmp    2c78928
    0x2c78922: xor    ebx,ebx
    0x2c78924: jmp    2c78998
    0x2c78926: xor    ebx,ebx
    0x2c78928: lea    r12,[rsp+0x8]
    0x2c7892d: mov    rdi,r12
    0x2c78930: call   1e5f1b0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::begin()@plt>
    0x2c78935: mov    rbp,rax
    0x2c78938: mov    rdi,r12
    0x2c7893b: call   1f3b7a0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::end()@plt>
    0x2c78940: mov    rdi,rbp
    0x2c78943: mov    rsi,rax
    0x2c78946: call   2c789c0 <void ASL::StdLib::Sort::sort<GameCore::Definition::Era const**, GameCore::Exports::Calendar::GetEraOrder(unsigned int*, unsigned int) const::$_0>(GameCore::Definition::Era const**, GameCore::Definition::Era const**, GameCore::Exports::Calendar::GetEraOrder(unsigned int*, unsigned int) const::$_0)>
    0x2c7894b: test   r15d,r15d
    0x2c7894e: je     2c7898e
    0x2c78950: mov    r12d,r15d
    0x2c78953: xor    ebp,ebp
    0x2c78955: lea    r15,[rsp+0x8]
    0x2c7895a: nop    WORD PTR [rax+rax*1+0x0]
    0x2c78960: mov    rdi,r15
    0x2c78963: call   1e8b5f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::size() const@plt>
    0x2c78968: mov    eax,eax
    0x2c7896a: cmp    rbp,rax
    0x2c7896d: jae    2c7898e
    0x2c7896f: mov    rdi,r15
    0x2c78972: mov    esi,ebp
    0x2c78974: call   1f68180 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::operator[](unsigned int)@plt>
    0x2c78979: mov    rdi,QWORD PTR [rax]
    0x2c7897c: call   1f4a180 <GameCore::Definition::Era::GetEraTypeHash() const@plt>
    0x2c78981: mov    DWORD PTR [r14+rbp*4],eax
    0x2c78985: add    rbp,0x1
    0x2c78989: cmp    rbp,r12
    0x2c7898c: jb     2c78960
    0x2c7898e: lea    rdi,[rsp+0x8]
    0x2c78993: call   1f812f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::~vector()@plt>
    0x2c78998: mov    eax,ebx
    0x2c7899a: add    rsp,0x28
    0x2c7899e: pop    rbx
    0x2c7899f: pop    r12
    0x2c789a1: pop    r13
    0x2c789a3: pop    r14
    0x2c789a5: pop    r15
    0x2c789a7: pop    rbp
    0x2c789a8: ret
    0x2c789a9: mov    rbx,rax
    0x2c789ac: lea    rdi,[rsp+0x8]
    0x2c789b1: call   1f812f0 <eastl::vector<GameCore::Definition::Era const*, eastl::allocator>::~vector()@plt>
    0x2c789b6: mov    rdi,rbx
    0x2c789b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c78880);
}

// Linux XP2 RVA 0x2c79260
unsigned int Calendar::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c79270
unsigned int Calendar::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports

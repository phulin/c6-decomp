#include "GameCore/Definition/month.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22033e0
void Month::SetDescription(const char * description) {
    /* XP2 assembly
    0x22033e0: add    rdi,0x20
    0x22033e4: test   rsi,rsi
    0x22033e7: je     22033ee
    0x22033e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22033ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22033e0);
}

// XP2 pending 0x2203400
void Month::SetMonthType(const char * monthType) {
    /* XP2 assembly
    0x2203400: push   r14
    0x2203402: push   rbx
    0x2203403: push   rax
    0x2203404: mov    rbx,rsi
    0x2203407: mov    r14,rdi
    0x220340a: lea    rdi,[r14+0x28]
    0x220340e: test   rbx,rbx
    0x2203411: je     2203425
    0x2203413: mov    rsi,rbx
    0x2203416: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220341b: mov    rdi,rbx
    0x220341e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203423: jmp    220342c
    0x2203425: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220342a: xor    eax,eax
    0x220342c: mov    DWORD PTR [r14+0x18],eax
    0x2203430: add    rsp,0x8
    0x2203434: pop    rbx
    0x2203435: pop    r14
    0x2203437: ret
    */
    ::xp2::unimplemented(0x2203400);
}

// Linux XP2 RVA 0x223f480
Month::Month() = default;

// XP2 pending 0x223f4e0
void Month::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f4e0: mov    DWORD PTR [rdi+0x10],esi
    0x223f4e3: ret
    */
    ::xp2::unimplemented(0x223f4e0);
}

// Linux XP2 RVA 0x227e130
// Linux XP2 RVA 0x227e160
Month::~Month() = default;

// XP2 pending 0x22e8020
void Month::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e8020: mov    DWORD PTR [rdi+0x14],esi
    0x22e8023: ret
    */
    ::xp2::unimplemented(0x22e8020);
}

// XP2 pending 0x22e8550
uint32_t Month::GetTypeHash() const {
    /* XP2 assembly
    0x22e8550: mov    eax,DWORD PTR [rdi+0x18]
    0x22e8553: ret
    */
    ::xp2::unimplemented(0x22e8550);
}

// XP2 pending 0x231d090
void Month::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d090: push   r14
    0x231d092: push   rbx
    0x231d093: push   rax
    0x231d094: mov    r14,rsi
    0x231d097: mov    rbx,rdi
    0x231d09a: call   1ee0a40 <GameCore::Definition::Month::GetTypeName() const@plt>
    0x231d09f: mov    rdi,rbx
    0x231d0a2: mov    rsi,r14
    0x231d0a5: mov    rdx,rax
    0x231d0a8: add    rsp,0x8
    0x231d0ac: pop    rbx
    0x231d0ad: pop    r14
    0x231d0af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d090);
}

// XP2 pending 0x231d0c0
const char * Month::GetTypeName() const {
    /* XP2 assembly
    0x231d0c0: add    rdi,0x28
    0x231d0c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d0c0);
}

// XP2 pending 0x29651a0
const char * Month::GetDescription() const {
    /* XP2 assembly
    0x29651a0: add    rdi,0x20
    0x29651a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x29651a0);
}

} // namespace GameCore::Definition

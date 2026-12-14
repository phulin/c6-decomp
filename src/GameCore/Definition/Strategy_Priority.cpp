#include "GameCore/Definition/Strategy_Priority.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21dd5d0
const char * Strategy_Priority::GetListType() const {
    /* XP2 assembly
    0x21dd5d0: add    rdi,0x18
    0x21dd5d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21dd5d0);
}

// XP2 pending 0x2219060
void Strategy_Priority::SetListType(const char * listType) {
    /* XP2 assembly
    0x2219060: add    rdi,0x18
    0x2219064: test   rsi,rsi
    0x2219067: je     221906e
    0x2219069: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221906e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2219060);
}

// XP2 pending 0x2219080
void Strategy_Priority::SetStrategyType(const char * strategyType) {
    /* XP2 assembly
    0x2219080: add    rdi,0x20
    0x2219084: test   rsi,rsi
    0x2219087: je     221908e
    0x2219089: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221908e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2219080);
}

// Linux XP2 RVA 0x2270660
Strategy_Priority::Strategy_Priority() = default;

// XP2 pending 0x22706c0
void Strategy_Priority::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22706c0: mov    DWORD PTR [rdi+0x10],esi
    0x22706c3: ret
    */
    xp2::unimplemented(0x22706c0);
}

// Linux XP2 RVA 0x2280960
// Linux XP2 RVA 0x2280990
Strategy_Priority::~Strategy_Priority() = default;

// XP2 pending 0x2308d40
void Strategy_Priority::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2308d40: mov    DWORD PTR [rdi+0x14],esi
    0x2308d43: ret
    */
    xp2::unimplemented(0x2308d40);
}

// XP2 pending 0x231e770
void Strategy_Priority::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e770: ret
    */
    xp2::unimplemented(0x231e770);
}

// XP2 pending 0x2321750
int32_t Strategy_Priority::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2321750: mov    eax,DWORD PTR [rdi+0x10]
    0x2321753: ret
    */
    xp2::unimplemented(0x2321750);
}

} // namespace GameCore::Definition

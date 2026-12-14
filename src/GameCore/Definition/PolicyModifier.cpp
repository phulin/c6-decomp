#include "GameCore/Definition/PolicyModifier.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2205730
void PolicyModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x2205730: add    rdi,0x18
    0x2205734: test   rsi,rsi
    0x2205737: je     220573e
    0x2205739: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220573e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2205730);
}

// XP2 pending 0x2205750
void PolicyModifier::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2205750: add    rdi,0x20
    0x2205754: test   rsi,rsi
    0x2205757: je     220575e
    0x2205759: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220575e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2205750);
}

// Linux XP2 RVA 0x2241bb0
PolicyModifier::PolicyModifier() = default;

// XP2 pending 0x2241c10
void PolicyModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241c10: mov    DWORD PTR [rdi+0x10],esi
    0x2241c13: ret
    */
    xp2::unimplemented(0x2241c10);
}

// Linux XP2 RVA 0x227e940
// Linux XP2 RVA 0x227e970
PolicyModifier::~PolicyModifier() = default;

// XP2 pending 0x229a7e0
int32_t PolicyModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a7e0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a7e3: ret
    */
    xp2::unimplemented(0x229a7e0);
}

// XP2 pending 0x22f0b30
void PolicyModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f0b30: mov    DWORD PTR [rdi+0x14],esi
    0x22f0b33: ret
    */
    xp2::unimplemented(0x22f0b30);
}

// XP2 pending 0x231d520
void PolicyModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d520: ret
    */
    xp2::unimplemented(0x231d520);
}

} // namespace GameCore::Definition

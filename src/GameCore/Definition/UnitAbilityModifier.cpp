#include "GameCore/Definition/UnitAbilityModifier.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20dfbf0
const char * UnitAbilityModifier::GetModifierId() const {
    /* XP2 assembly
    0x20dfbf0: add    rdi,0x18
    0x20dfbf4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x20dfbf0);
}

// XP2 pending 0x221c420
void UnitAbilityModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x221c420: add    rdi,0x18
    0x221c424: test   rsi,rsi
    0x221c427: je     221c42e
    0x221c429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c42e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221c420);
}

// XP2 pending 0x221c440
void UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    /* XP2 assembly
    0x221c440: add    rdi,0x20
    0x221c444: test   rsi,rsi
    0x221c447: je     221c44e
    0x221c449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c44e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221c440);
}

// Linux XP2 RVA 0x2275410
UnitAbilityModifier::UnitAbilityModifier() = default;

// XP2 pending 0x2275470
void UnitAbilityModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2275470: mov    DWORD PTR [rdi+0x10],esi
    0x2275473: ret
    */
    xp2::unimplemented(0x2275470);
}

// Linux XP2 RVA 0x22814e0
// Linux XP2 RVA 0x2281510
UnitAbilityModifier::~UnitAbilityModifier() = default;

// XP2 pending 0x2312570
void UnitAbilityModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2312570: mov    DWORD PTR [rdi+0x14],esi
    0x2312573: ret
    */
    xp2::unimplemented(0x2312570);
}

// XP2 pending 0x231eec0
void UnitAbilityModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eec0: ret
    */
    xp2::unimplemented(0x231eec0);
}

// XP2 pending 0x2324a40
int32_t UnitAbilityModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324a40: mov    eax,DWORD PTR [rdi+0x10]
    0x2324a43: ret
    */
    xp2::unimplemented(0x2324a40);
}

} // namespace GameCore::Definition

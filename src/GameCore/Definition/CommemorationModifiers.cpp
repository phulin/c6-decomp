#include "GameCore/Definition/CommemorationModifiers.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f0490
void CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f0490: add    rdi,0x18
    0x21f0494: test   rsi,rsi
    0x21f0497: je     21f049e
    0x21f0499: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f049e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f0490);
}

// XP2 pending 0x21f04b0
void CommemorationModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21f04b0: add    rdi,0x20
    0x21f04b4: test   rsi,rsi
    0x21f04b7: je     21f04be
    0x21f04b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f04be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f04b0);
}

// Linux XP2 RVA 0x222a920
CommemorationModifiers::CommemorationModifiers() = default;

// XP2 pending 0x222a980
void CommemorationModifiers::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222a980: mov    DWORD PTR [rdi+0x10],esi
    0x222a983: ret
    */
    xp2::unimplemented(0x222a980);
}

// Linux XP2 RVA 0x227a1b0
// Linux XP2 RVA 0x227a1e0
CommemorationModifiers::~CommemorationModifiers() = default;

// XP2 pending 0x228b420
int32_t CommemorationModifiers::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228b420: mov    eax,DWORD PTR [rdi+0x10]
    0x228b423: ret
    */
    xp2::unimplemented(0x228b420);
}

// XP2 pending 0x22b9650
void CommemorationModifiers::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b9650: mov    DWORD PTR [rdi+0x14],esi
    0x22b9653: ret
    */
    xp2::unimplemented(0x22b9650);
}

// XP2 pending 0x231b4c0
void CommemorationModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b4c0: ret
    */
    xp2::unimplemented(0x231b4c0);
}

} // namespace GameCore::Definition

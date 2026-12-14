#include "GameCore/Definition/AgendaTrait.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e8410
void AgendaTrait::SetAgendaType(const char * agendaType) {
    /* XP2 assembly
    0x21e8410: add    rdi,0x18
    0x21e8414: test   rsi,rsi
    0x21e8417: je     21e841e
    0x21e8419: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e841e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8410);
}

// XP2 pending 0x21e8430
void AgendaTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21e8430: add    rdi,0x20
    0x21e8434: test   rsi,rsi
    0x21e8437: je     21e843e
    0x21e8439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e843e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8430);
}

// Linux XP2 RVA 0x2221130
AgendaTrait::AgendaTrait() = default;

// XP2 pending 0x2221190
void AgendaTrait::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221190: mov    DWORD PTR [rdi+0x10],esi
    0x2221193: ret
    */
    xp2::unimplemented(0x2221190);
}

// Linux XP2 RVA 0x2278340
// Linux XP2 RVA 0x2278370
AgendaTrait::~AgendaTrait() = default;

// XP2 pending 0x22a8150
void AgendaTrait::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a8150: mov    DWORD PTR [rdi+0x14],esi
    0x22a8153: ret
    */
    xp2::unimplemented(0x22a8150);
}

// XP2 pending 0x231aa40
void AgendaTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aa40: ret
    */
    xp2::unimplemented(0x231aa40);
}

} // namespace GameCore::Definition

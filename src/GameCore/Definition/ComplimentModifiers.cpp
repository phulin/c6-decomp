#include "GameCore/Definition/ComplimentModifiers.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f0a90
void ComplimentModifiers::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x21f0a90: add    rdi,0x18
    0x21f0a94: test   rsi,rsi
    0x21f0a97: je     21f0a9e
    0x21f0a99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0a9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f0a90);
}

// XP2 pending 0x21f0ab0
void ComplimentModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21f0ab0: add    rdi,0x20
    0x21f0ab4: test   rsi,rsi
    0x21f0ab7: je     21f0abe
    0x21f0ab9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0abe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f0ab0);
}

// Linux XP2 RVA 0x222af10
ComplimentModifiers::ComplimentModifiers() = default;

// Linux XP2 RVA 0x227a320
// Linux XP2 RVA 0x227a350
ComplimentModifiers::~ComplimentModifiers() = default;

// XP2 pending 0x231b530
void ComplimentModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b530: ret
    */
    xp2::unimplemented(0x231b530);
}

} // namespace GameCore::Definition

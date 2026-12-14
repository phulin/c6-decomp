#include "GameCore/Definition/AllianceEffect.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e8fb0
void AllianceEffect::SetAllianceType(const char * allianceType) {
    /* XP2 assembly
    0x21e8fb0: push   r14
    0x21e8fb2: push   rbx
    0x21e8fb3: push   rax
    0x21e8fb4: mov    rbx,rdi
    0x21e8fb7: test   rsi,rsi
    0x21e8fba: je     21e8fe6
    0x21e8fbc: mov    r14,rsp
    0x21e8fbf: mov    rdi,r14
    0x21e8fc2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8fc7: add    rbx,0x20
    0x21e8fcb: mov    rdi,rbx
    0x21e8fce: mov    rsi,r14
    0x21e8fd1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8fd6: mov    rdi,rsp
    0x21e8fd9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8fde: add    rsp,0x8
    0x21e8fe2: pop    rbx
    0x21e8fe3: pop    r14
    0x21e8fe5: ret
    0x21e8fe6: add    rbx,0x20
    0x21e8fea: mov    rdi,rbx
    0x21e8fed: add    rsp,0x8
    0x21e8ff1: pop    rbx
    0x21e8ff2: pop    r14
    0x21e8ff4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8ff9: mov    rbx,rax
    0x21e8ffc: mov    rdi,rsp
    0x21e8fff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9004: mov    rdi,rbx
    0x21e9007: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8fb0);
}

// XP2 pending 0x21e9010
void AllianceEffect::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21e9010: push   r14
    0x21e9012: push   rbx
    0x21e9013: push   rax
    0x21e9014: mov    rbx,rdi
    0x21e9017: test   rsi,rsi
    0x21e901a: je     21e9046
    0x21e901c: mov    r14,rsp
    0x21e901f: mov    rdi,r14
    0x21e9022: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9027: add    rbx,0x30
    0x21e902b: mov    rdi,rbx
    0x21e902e: mov    rsi,r14
    0x21e9031: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9036: mov    rdi,rsp
    0x21e9039: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e903e: add    rsp,0x8
    0x21e9042: pop    rbx
    0x21e9043: pop    r14
    0x21e9045: ret
    0x21e9046: add    rbx,0x30
    0x21e904a: mov    rdi,rbx
    0x21e904d: add    rsp,0x8
    0x21e9051: pop    rbx
    0x21e9052: pop    r14
    0x21e9054: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9059: mov    rbx,rax
    0x21e905c: mov    rdi,rsp
    0x21e905f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9064: mov    rdi,rbx
    0x21e9067: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9010);
}

// Linux XP2 RVA 0x2221a30
AllianceEffect::AllianceEffect() = default;

// XP2 pending 0x2221a90
void AllianceEffect::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221a90: mov    DWORD PTR [rdi+0x10],esi
    0x2221a93: ret
    */
    xp2::unimplemented(0x2221a90);
}

// XP2 pending 0x2221aa0
void AllianceEffect::SetLevelRequirement(int32_t levelRequirement) {
    /* XP2 assembly
    0x2221aa0: mov    DWORD PTR [rdi+0x18],esi
    0x2221aa3: ret
    */
    xp2::unimplemented(0x2221aa0);
}

// Linux XP2 RVA 0x2278600
// Linux XP2 RVA 0x2278630
AllianceEffect::~AllianceEffect() = default;

// XP2 pending 0x22aaa90
void AllianceEffect::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22aaa90: mov    DWORD PTR [rdi+0x14],esi
    0x22aaa93: ret
    */
    xp2::unimplemented(0x22aaa90);
}

// XP2 pending 0x231ac20
void AllianceEffect::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ac20: ret
    */
    xp2::unimplemented(0x231ac20);
}

} // namespace GameCore::Definition

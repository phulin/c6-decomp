#include "xp2/GameCore/Definition/Improvement_Adjacency.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ffc60
void Improvement_Adjacency::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21ffc60: add    rdi,0x18
    0x21ffc64: test   rsi,rsi
    0x21ffc67: je     21ffc6e
    0x21ffc69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ffc6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ffc60);
}

// XP2 pending 0x21ffc80
void Improvement_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    /* XP2 assembly
    0x21ffc80: add    rdi,0x20
    0x21ffc84: test   rsi,rsi
    0x21ffc87: je     21ffc8e
    0x21ffc89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ffc8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ffc80);
}

// XP2 pending 0x223b7b0
Improvement_Adjacency::Improvement_Adjacency() {
    /* XP2 assembly
    0x223b7b0: push   r15
    0x223b7b2: push   r14
    0x223b7b4: push   rbx
    0x223b7b5: mov    rbx,rdi
    0x223b7b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223b7bd: mov    rax,QWORD PTR [rip+0x18de72c]        # 3b19ef0 <vtable for GameCore::Definition::Improvement_Adjacency+0xf44c8>
    0x223b7c4: add    rax,0x10
    0x223b7c8: mov    QWORD PTR [rbx],rax
    0x223b7cb: lea    r14,[rbx+0x18]
    0x223b7cf: mov    rdi,r14
    0x223b7d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b7d7: lea    rdi,[rbx+0x20]
    0x223b7db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223b7e0: pop    rbx
    0x223b7e1: pop    r14
    0x223b7e3: pop    r15
    0x223b7e5: ret
    0x223b7e6: mov    r15,rax
    0x223b7e9: mov    rdi,r14
    0x223b7ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223b7f1: jmp    223b7f6
    0x223b7f3: mov    r15,rax
    0x223b7f6: mov    rdi,rbx
    0x223b7f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223b7fe: mov    rdi,r15
    0x223b801: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223b7b0);
}

// XP2 pending 0x223b810
void Improvement_Adjacency::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223b810: mov    DWORD PTR [rdi+0x10],esi
    0x223b813: ret
    */
    xp2::unimplemented(0x223b810);
}

// XP2 pending 0x227d620
// XP2 pending 0x227d650
Improvement_Adjacency::~Improvement_Adjacency() {
    /* XP2 assembly
    0x227d620: push   rbx
    0x227d621: mov    rbx,rdi
    0x227d624: mov    rax,QWORD PTR [rip+0x189c8c5]        # 3b19ef0 <vtable for GameCore::Definition::Improvement_Adjacency+0xf44c8>
    0x227d62b: add    rax,0x10
    0x227d62f: mov    QWORD PTR [rbx],rax
    0x227d632: lea    rdi,[rbx+0x20]
    0x227d636: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d63b: lea    rdi,[rbx+0x18]
    0x227d63f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d644: mov    rdi,rbx
    0x227d647: pop    rbx
    0x227d648: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d650: push   rbx
    0x227d651: mov    rbx,rdi
    0x227d654: call   1ee88f0 <GameCore::Definition::Improvement_Adjacency::~Improvement_Adjacency()@plt>
    0x227d659: mov    rdi,rbx
    0x227d65c: pop    rbx
    0x227d65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d620);
}

// XP2 pending 0x2296d30
int32_t Improvement_Adjacency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296d30: mov    eax,DWORD PTR [rdi+0x10]
    0x2296d33: ret
    */
    xp2::unimplemented(0x2296d30);
}

// XP2 pending 0x2298a20
void Improvement_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x2298a20: mov    QWORD PTR [rdi+0x28],rsi
    0x2298a24: ret
    */
    xp2::unimplemented(0x2298a20);
}

// XP2 pending 0x22de090
void Improvement_Adjacency::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22de090: mov    DWORD PTR [rdi+0x14],esi
    0x22de093: ret
    */
    xp2::unimplemented(0x22de090);
}

// XP2 pending 0x231ca60
void Improvement_Adjacency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca60: ret
    */
    xp2::unimplemented(0x231ca60);
}

} // namespace xp2::GameCore::Definition

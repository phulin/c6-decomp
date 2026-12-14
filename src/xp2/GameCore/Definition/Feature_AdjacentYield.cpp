#include "xp2/GameCore/Definition/Feature_AdjacentYield.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9220
void Feature_AdjacentYield::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9220: add    rdi,0x20
    0x21f9224: test   rsi,rsi
    0x21f9227: je     21f922e
    0x21f9229: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f922e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f9220);
}

// XP2 pending 0x21f9240
void Feature_AdjacentYield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f9240: add    rdi,0x28
    0x21f9244: test   rsi,rsi
    0x21f9247: je     21f924e
    0x21f9249: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f924e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f9240);
}

// XP2 pending 0x2234970
Feature_AdjacentYield::Feature_AdjacentYield() {
    /* XP2 assembly
    0x2234970: push   r15
    0x2234972: push   r14
    0x2234974: push   rbx
    0x2234975: mov    rbx,rdi
    0x2234978: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223497d: mov    rax,QWORD PTR [rip+0x18d92c4]        # 3b0dc48 <vtable for GameCore::Definition::Feature_AdjacentYield+0xe8de0>
    0x2234984: add    rax,0x10
    0x2234988: mov    QWORD PTR [rbx],rax
    0x223498b: lea    r14,[rbx+0x20]
    0x223498f: mov    rdi,r14
    0x2234992: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234997: lea    rdi,[rbx+0x28]
    0x223499b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22349a0: pop    rbx
    0x22349a1: pop    r14
    0x22349a3: pop    r15
    0x22349a5: ret
    0x22349a6: mov    r15,rax
    0x22349a9: mov    rdi,r14
    0x22349ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22349b1: jmp    22349b6
    0x22349b3: mov    r15,rax
    0x22349b6: mov    rdi,rbx
    0x22349b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22349be: mov    rdi,r15
    0x22349c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2234970);
}

// XP2 pending 0x22349d0
void Feature_AdjacentYield::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22349d0: mov    DWORD PTR [rdi+0x10],esi
    0x22349d3: ret
    */
    xp2::unimplemented(0x22349d0);
}

// XP2 pending 0x22349e0
void Feature_AdjacentYield::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x22349e0: mov    DWORD PTR [rdi+0x18],esi
    0x22349e3: ret
    */
    xp2::unimplemented(0x22349e0);
}

// XP2 pending 0x227beb0
// XP2 pending 0x227bee0
Feature_AdjacentYield::~Feature_AdjacentYield() {
    /* XP2 assembly
    0x227beb0: push   rbx
    0x227beb1: mov    rbx,rdi
    0x227beb4: mov    rax,QWORD PTR [rip+0x1891d8d]        # 3b0dc48 <vtable for GameCore::Definition::Feature_AdjacentYield+0xe8de0>
    0x227bebb: add    rax,0x10
    0x227bebf: mov    QWORD PTR [rbx],rax
    0x227bec2: lea    rdi,[rbx+0x28]
    0x227bec6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227becb: lea    rdi,[rbx+0x20]
    0x227becf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bed4: mov    rdi,rbx
    0x227bed7: pop    rbx
    0x227bed8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bee0: push   rbx
    0x227bee1: mov    rbx,rdi
    0x227bee4: call   1e96cd0 <GameCore::Definition::Feature_AdjacentYield::~Feature_AdjacentYield()@plt>
    0x227bee9: mov    rdi,rbx
    0x227beec: pop    rbx
    0x227beed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227beb0);
}

// XP2 pending 0x2292ae0
int32_t Feature_AdjacentYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2292ae0: mov    eax,DWORD PTR [rdi+0x10]
    0x2292ae3: ret
    */
    xp2::unimplemented(0x2292ae0);
}

// XP2 pending 0x2293970
void Feature_AdjacentYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2293970: mov    QWORD PTR [rdi+0x30],rsi
    0x2293974: ret
    */
    xp2::unimplemented(0x2293970);
}

// XP2 pending 0x22cb3f0
void Feature_AdjacentYield::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cb3f0: mov    DWORD PTR [rdi+0x14],esi
    0x22cb3f3: ret
    */
    xp2::unimplemented(0x22cb3f0);
}

// XP2 pending 0x231bf30
void Feature_AdjacentYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bf30: ret
    */
    xp2::unimplemented(0x231bf30);
}

} // namespace xp2::GameCore::Definition

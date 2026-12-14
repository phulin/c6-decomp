#include "xp2/GameCore/Definition/Kind.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201270
void Kind::SetKind(const char * kind) {
    /* XP2 assembly
    0x2201270: add    rdi,0x20
    0x2201274: test   rsi,rsi
    0x2201277: je     220127e
    0x2201279: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220127e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2201270);
}

// XP2 pending 0x223d900
Kind::Kind() {
    /* XP2 assembly
    0x223d900: push   r14
    0x223d902: push   rbx
    0x223d903: push   rax
    0x223d904: mov    rbx,rdi
    0x223d907: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d90c: mov    rax,QWORD PTR [rip+0x18dd4bd]        # 3b1add0 <vtable for GameCore::Definition::Kind+0xf5028>
    0x223d913: add    rax,0x10
    0x223d917: mov    QWORD PTR [rbx],rax
    0x223d91a: lea    rdi,[rbx+0x20]
    0x223d91e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d923: add    rsp,0x8
    0x223d927: pop    rbx
    0x223d928: pop    r14
    0x223d92a: ret
    0x223d92b: mov    r14,rax
    0x223d92e: mov    rdi,rbx
    0x223d931: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d936: mov    rdi,r14
    0x223d939: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223d900);
}

// XP2 pending 0x223d940
void Kind::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223d940: mov    DWORD PTR [rdi+0x10],esi
    0x223d943: ret
    */
    xp2::unimplemented(0x223d940);
}

// XP2 pending 0x223d950
void Kind::SetHash(int32_t hash) {
    /* XP2 assembly
    0x223d950: mov    DWORD PTR [rdi+0x18],esi
    0x223d953: ret
    */
    xp2::unimplemented(0x223d950);
}

// XP2 pending 0x227dac0
// XP2 pending 0x227daf0
Kind::~Kind() {
    /* XP2 assembly
    0x227dac0: push   rbx
    0x227dac1: mov    rbx,rdi
    0x227dac4: mov    rax,QWORD PTR [rip+0x189d305]        # 3b1add0 <vtable for GameCore::Definition::Kind+0xf5028>
    0x227dacb: add    rax,0x10
    0x227dacf: mov    QWORD PTR [rbx],rax
    0x227dad2: lea    rdi,[rbx+0x20]
    0x227dad6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dadb: mov    rdi,rbx
    0x227dade: pop    rbx
    0x227dadf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227daf0: push   rbx
    0x227daf1: mov    rbx,rdi
    0x227daf4: call   1ec1570 <GameCore::Definition::Kind::~Kind()@plt>
    0x227daf9: mov    rdi,rbx
    0x227dafc: pop    rbx
    0x227dafd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227dac0);
}

// XP2 pending 0x22e1f50
void Kind::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e1f50: mov    DWORD PTR [rdi+0x14],esi
    0x22e1f53: ret
    */
    xp2::unimplemented(0x22e1f50);
}

// XP2 pending 0x231cc80
void Kind::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cc80: ret
    */
    xp2::unimplemented(0x231cc80);
}

} // namespace xp2::GameCore::Definition

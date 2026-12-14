#include "xp2/GameCore/Definition/Unit_RebellionTag.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e590
void Unit_RebellionTag::SetForbiddenTag(const char * forbiddenTag) {
    /* XP2 assembly
    0x221e590: push   r14
    0x221e592: push   rbx
    0x221e593: push   rax
    0x221e594: mov    rbx,rdi
    0x221e597: test   rsi,rsi
    0x221e59a: je     221e5c6
    0x221e59c: mov    r14,rsp
    0x221e59f: mov    rdi,r14
    0x221e5a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221e5a7: add    rbx,0x28
    0x221e5ab: mov    rdi,rbx
    0x221e5ae: mov    rsi,r14
    0x221e5b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221e5b6: mov    rdi,rsp
    0x221e5b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e5be: add    rsp,0x8
    0x221e5c2: pop    rbx
    0x221e5c3: pop    r14
    0x221e5c5: ret
    0x221e5c6: add    rbx,0x28
    0x221e5ca: mov    rdi,rbx
    0x221e5cd: add    rsp,0x8
    0x221e5d1: pop    rbx
    0x221e5d2: pop    r14
    0x221e5d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221e5d9: mov    rbx,rax
    0x221e5dc: mov    rdi,rsp
    0x221e5df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e5e4: mov    rdi,rbx
    0x221e5e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e590);
}

// XP2 pending 0x221e5f0
void Unit_RebellionTag::SetTag(const char * tag) {
    /* XP2 assembly
    0x221e5f0: add    rdi,0x20
    0x221e5f4: test   rsi,rsi
    0x221e5f7: je     221e5fe
    0x221e5f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e5fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221e5f0);
}

// XP2 pending 0x2277290
Unit_RebellionTag::Unit_RebellionTag() {
    /* XP2 assembly
    0x2277290: push   r15
    0x2277292: push   r14
    0x2277294: push   rbx
    0x2277295: mov    rbx,rdi
    0x2277298: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227729d: mov    rax,QWORD PTR [rip+0x189bef4]        # 3b13198 <vtable for GameCore::Definition::Unit_RebellionTag+0xeaf70>
    0x22772a4: add    rax,0x10
    0x22772a8: mov    QWORD PTR [rbx],rax
    0x22772ab: lea    r14,[rbx+0x20]
    0x22772af: mov    rdi,r14
    0x22772b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22772b7: lea    rdi,[rbx+0x28]
    0x22772bb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22772c0: pop    rbx
    0x22772c1: pop    r14
    0x22772c3: pop    r15
    0x22772c5: ret
    0x22772c6: mov    r15,rax
    0x22772c9: mov    rdi,r14
    0x22772cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22772d1: jmp    22772d6
    0x22772d3: mov    r15,rax
    0x22772d6: mov    rdi,rbx
    0x22772d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22772de: mov    rdi,r15
    0x22772e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2277290);
}

// XP2 pending 0x22772f0
void Unit_RebellionTag::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22772f0: mov    DWORD PTR [rdi+0x10],esi
    0x22772f3: ret
    */
    xp2::unimplemented(0x22772f0);
}

// XP2 pending 0x2277300
void Unit_RebellionTag::SetNumCreated(int32_t numCreated) {
    /* XP2 assembly
    0x2277300: mov    DWORD PTR [rdi+0x18],esi
    0x2277303: ret
    */
    xp2::unimplemented(0x2277300);
}

// XP2 pending 0x2277310
void Unit_RebellionTag::SetRebellionLevel(int32_t rebellionLevel) {
    /* XP2 assembly
    0x2277310: mov    DWORD PTR [rdi+0x1c],esi
    0x2277313: ret
    */
    xp2::unimplemented(0x2277310);
}

// XP2 pending 0x2281b30
// XP2 pending 0x2281b60
Unit_RebellionTag::~Unit_RebellionTag() {
    /* XP2 assembly
    0x2281b30: push   rbx
    0x2281b31: mov    rbx,rdi
    0x2281b34: mov    rax,QWORD PTR [rip+0x189165d]        # 3b13198 <vtable for GameCore::Definition::Unit_RebellionTag+0xeaf70>
    0x2281b3b: add    rax,0x10
    0x2281b3f: mov    QWORD PTR [rbx],rax
    0x2281b42: lea    rdi,[rbx+0x28]
    0x2281b46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281b4b: lea    rdi,[rbx+0x20]
    0x2281b4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281b54: mov    rdi,rbx
    0x2281b57: pop    rbx
    0x2281b58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281b60: push   rbx
    0x2281b61: mov    rbx,rdi
    0x2281b64: call   1ea3ec0 <GameCore::Definition::Unit_RebellionTag::~Unit_RebellionTag()@plt>
    0x2281b69: mov    rdi,rbx
    0x2281b6c: pop    rbx
    0x2281b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281b30);
}

// XP2 pending 0x23109f0
void Unit_RebellionTag::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23109f0: mov    DWORD PTR [rdi+0x14],esi
    0x23109f3: ret
    */
    xp2::unimplemented(0x23109f0);
}

// XP2 pending 0x231ed80
void Unit_RebellionTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ed80: ret
    */
    xp2::unimplemented(0x231ed80);
}

} // namespace xp2::GameCore::Definition

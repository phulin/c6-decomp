#include "GameCore/Definition/start_era_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22183e0
void StartEra_XP2::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x22183e0: push   r15
    0x22183e2: push   r14
    0x22183e4: push   rbx
    0x22183e5: sub    rsp,0x10
    0x22183e9: mov    rbx,rsi
    0x22183ec: mov    r14,rdi
    0x22183ef: test   rbx,rbx
    0x22183f2: je     2218424
    0x22183f4: lea    r15,[rsp+0x8]
    0x22183f9: mov    rdi,r15
    0x22183fc: mov    rsi,rbx
    0x22183ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218404: lea    rdi,[r14+0x20]
    0x2218408: mov    rsi,r15
    0x221840b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218410: lea    rdi,[rsp+0x8]
    0x2218415: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221841a: mov    rdi,rbx
    0x221841d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2218422: jmp    221842f
    0x2218424: lea    rdi,[r14+0x20]
    0x2218428: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221842d: xor    eax,eax
    0x221842f: mov    DWORD PTR [r14+0x18],eax
    0x2218433: add    rsp,0x10
    0x2218437: pop    rbx
    0x2218438: pop    r14
    0x221843a: pop    r15
    0x221843c: ret
    0x221843d: mov    rbx,rax
    0x2218440: lea    rdi,[rsp+0x8]
    0x2218445: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221844a: mov    rdi,rbx
    0x221844d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22183e0);
}

// XP2 pending 0x226f080
void StartEra_XP2::Construct() {
    /* XP2 assembly
    0x226f080: push   r14
    0x226f082: push   rbx
    0x226f083: push   rax
    0x226f084: mov    rbx,rdi
    0x226f087: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f08c: mov    rax,QWORD PTR [rip+0x189c80d]        # 3b0b8a0 <vtable for GameCore::Definition::StartEra_XP2+0xe40f8>
    0x226f093: add    rax,0x10
    0x226f097: mov    QWORD PTR [rbx],rax
    0x226f09a: lea    rdi,[rbx+0x20]
    0x226f09e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f0a3: add    rsp,0x8
    0x226f0a7: pop    rbx
    0x226f0a8: pop    r14
    0x226f0aa: ret
    0x226f0ab: mov    r14,rax
    0x226f0ae: mov    rdi,rbx
    0x226f0b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f0b6: mov    rdi,r14
    0x226f0b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226f080);
}

// XP2 pending 0x226f0c0
void StartEra_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226f0c0: mov    DWORD PTR [rdi+0x10],esi
    0x226f0c3: ret
    */
    ::xp2::unimplemented(0x226f0c0);
}

// XP2 pending 0x226f0d0
void StartEra_XP2::SetDiploVP(int32_t diploVP) {
    /* XP2 assembly
    0x226f0d0: mov    DWORD PTR [rdi+0x1c],esi
    0x226f0d3: ret
    */
    ::xp2::unimplemented(0x226f0d0);
}

// XP2 pending 0x22805e0
// XP2 pending 0x2280610
void StartEra_XP2::Destruct() {
    /* XP2 assembly
    0x22805e0: push   rbx
    0x22805e1: mov    rbx,rdi
    0x22805e4: mov    rax,QWORD PTR [rip+0x188b2b5]        # 3b0b8a0 <vtable for GameCore::Definition::StartEra_XP2+0xe40f8>
    0x22805eb: add    rax,0x10
    0x22805ef: mov    QWORD PTR [rbx],rax
    0x22805f2: lea    rdi,[rbx+0x20]
    0x22805f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22805fb: mov    rdi,rbx
    0x22805fe: pop    rbx
    0x22805ff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280610: push   rbx
    0x2280611: mov    rbx,rdi
    0x2280614: call   1fa5be0 <GameCore::Definition::StartEra_XP2::~StartEra_XP2()@plt>
    0x2280619: mov    rdi,rbx
    0x228061c: pop    rbx
    0x228061d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22805e0);
}

// XP2 pending 0x2306e20
void StartEra_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2306e20: mov    DWORD PTR [rdi+0x14],esi
    0x2306e23: ret
    */
    ::xp2::unimplemented(0x2306e20);
}

// XP2 pending 0x231e5a0
void StartEra_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e5a0: push   r14
    0x231e5a2: push   rbx
    0x231e5a3: push   rax
    0x231e5a4: mov    r14,rsi
    0x231e5a7: mov    rbx,rdi
    0x231e5aa: call   1f31640 <GameCore::Definition::StartEra_XP2::GetTypeName() const@plt>
    0x231e5af: mov    rdi,rbx
    0x231e5b2: mov    rsi,r14
    0x231e5b5: mov    rdx,rax
    0x231e5b8: add    rsp,0x8
    0x231e5bc: pop    rbx
    0x231e5bd: pop    r14
    0x231e5bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e5a0);
}

// XP2 pending 0x231e5d0
const char * StartEra_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231e5d0: push   rbx
    0x231e5d1: mov    rbx,rdi
    0x231e5d4: add    rbx,0x20
    0x231e5d8: mov    rdi,rbx
    0x231e5db: call   1f17730 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator bool() const@plt>
    0x231e5e0: test   al,al
    0x231e5e2: je     231e5f5
    0x231e5e4: mov    rdi,rbx
    0x231e5e7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x231e5ec: mov    rdi,rax
    0x231e5ef: pop    rbx
    0x231e5f0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x231e5f5: xor    eax,eax
    0x231e5f7: pop    rbx
    0x231e5f8: ret
    */
    ::xp2::unimplemented(0x231e5d0);
}

} // namespace GameCore::Definition

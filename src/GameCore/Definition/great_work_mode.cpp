#include "GameCore/Definition/great_work_mode.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fdf80
void GreatWork_MODE::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fdf80: push   r14
    0x21fdf82: push   rbx
    0x21fdf83: push   rax
    0x21fdf84: mov    rbx,rsi
    0x21fdf87: mov    r14,rdi
    0x21fdf8a: lea    rdi,[r14+0x20]
    0x21fdf8e: test   rbx,rbx
    0x21fdf91: je     21fdfa5
    0x21fdf93: mov    rsi,rbx
    0x21fdf96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdf9b: mov    rdi,rbx
    0x21fdf9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fdfa3: jmp    21fdfac
    0x21fdfa5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fdfaa: xor    eax,eax
    0x21fdfac: mov    DWORD PTR [r14+0x18],eax
    0x21fdfb0: add    rsp,0x8
    0x21fdfb4: pop    rbx
    0x21fdfb5: pop    r14
    0x21fdfb7: ret
    */
    ::xp2::unimplemented(0x21fdf80);
}

// XP2 pending 0x21fdfc0
void GreatWork_MODE::SetRequiredGovernor(const char * requiredGovernor) {
    /* XP2 assembly
    0x21fdfc0: push   r15
    0x21fdfc2: push   r14
    0x21fdfc4: push   rbx
    0x21fdfc5: sub    rsp,0x10
    0x21fdfc9: mov    rbx,rsi
    0x21fdfcc: mov    r14,rdi
    0x21fdfcf: test   rbx,rbx
    0x21fdfd2: je     21fe004
    0x21fdfd4: lea    r15,[rsp+0x8]
    0x21fdfd9: mov    rdi,r15
    0x21fdfdc: mov    rsi,rbx
    0x21fdfdf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fdfe4: lea    rdi,[r14+0x28]
    0x21fdfe8: mov    rsi,r15
    0x21fdfeb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fdff0: lea    rdi,[rsp+0x8]
    0x21fdff5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fdffa: mov    rdi,rbx
    0x21fdffd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe002: jmp    21fe00f
    0x21fe004: lea    rdi,[r14+0x28]
    0x21fe008: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe00d: xor    eax,eax
    0x21fe00f: mov    DWORD PTR [r14+0x1c],eax
    0x21fe013: add    rsp,0x10
    0x21fe017: pop    rbx
    0x21fe018: pop    r14
    0x21fe01a: pop    r15
    0x21fe01c: ret
    0x21fe01d: mov    rbx,rax
    0x21fe020: lea    rdi,[rsp+0x8]
    0x21fe025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe02a: mov    rdi,rbx
    0x21fe02d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fdfc0);
}

// XP2 pending 0x2239360
void GreatWork_MODE::Construct() {
    /* XP2 assembly
    0x2239360: push   r15
    0x2239362: push   r14
    0x2239364: push   rbx
    0x2239365: mov    rbx,rdi
    0x2239368: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223936d: mov    rax,QWORD PTR [rip+0x18d62d4]        # 3b0f648 <vtable for GameCore::Definition::GreatWork_MODE+0xe9e60>
    0x2239374: add    rax,0x10
    0x2239378: mov    QWORD PTR [rbx],rax
    0x223937b: lea    r14,[rbx+0x20]
    0x223937f: mov    rdi,r14
    0x2239382: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239387: lea    rdi,[rbx+0x28]
    0x223938b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2239390: pop    rbx
    0x2239391: pop    r14
    0x2239393: pop    r15
    0x2239395: ret
    0x2239396: mov    r15,rax
    0x2239399: mov    rdi,r14
    0x223939c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22393a1: jmp    22393a6
    0x22393a3: mov    r15,rax
    0x22393a6: mov    rdi,rbx
    0x22393a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22393ae: mov    rdi,r15
    0x22393b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2239360);
}

// XP2 pending 0x22393c0
void GreatWork_MODE::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22393c0: mov    DWORD PTR [rdi+0x10],esi
    0x22393c3: ret
    */
    ::xp2::unimplemented(0x22393c0);
}

// XP2 pending 0x227cff0
// XP2 pending 0x227d020
void GreatWork_MODE::Destruct() {
    /* XP2 assembly
    0x227cff0: push   rbx
    0x227cff1: mov    rbx,rdi
    0x227cff4: mov    rax,QWORD PTR [rip+0x189264d]        # 3b0f648 <vtable for GameCore::Definition::GreatWork_MODE+0xe9e60>
    0x227cffb: add    rax,0x10
    0x227cfff: mov    QWORD PTR [rbx],rax
    0x227d002: lea    rdi,[rbx+0x28]
    0x227d006: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d00b: lea    rdi,[rbx+0x20]
    0x227d00f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d014: mov    rdi,rbx
    0x227d017: pop    rbx
    0x227d018: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d020: push   rbx
    0x227d021: mov    rbx,rdi
    0x227d024: call   1f7d9f0 <GameCore::Definition::GreatWork_MODE::~GreatWork_MODE()@plt>
    0x227d029: mov    rdi,rbx
    0x227d02c: pop    rbx
    0x227d02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cff0);
}

// XP2 pending 0x22d98a0
void GreatWork_MODE::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d98a0: mov    DWORD PTR [rdi+0x14],esi
    0x22d98a3: ret
    */
    ::xp2::unimplemented(0x22d98a0);
}

// XP2 pending 0x231c800
void GreatWork_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c800: push   r14
    0x231c802: push   rbx
    0x231c803: push   rax
    0x231c804: mov    r14,rsi
    0x231c807: mov    rbx,rdi
    0x231c80a: call   1ef2d00 <GameCore::Definition::GreatWork_MODE::GetTypeName() const@plt>
    0x231c80f: mov    rdi,rbx
    0x231c812: mov    rsi,r14
    0x231c815: mov    rdx,rax
    0x231c818: add    rsp,0x8
    0x231c81c: pop    rbx
    0x231c81d: pop    r14
    0x231c81f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c800);
}

// XP2 pending 0x231c830
const char * GreatWork_MODE::GetTypeName() const {
    /* XP2 assembly
    0x231c830: add    rdi,0x20
    0x231c834: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c830);
}

} // namespace GameCore::Definition

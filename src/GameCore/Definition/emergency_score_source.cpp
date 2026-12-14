#include "GameCore/Definition/emergency_score_source.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f6ea0
void EmergencyScoreSource::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f6ea0: push   r14
    0x21f6ea2: push   rbx
    0x21f6ea3: push   rax
    0x21f6ea4: mov    rbx,rdi
    0x21f6ea7: test   rsi,rsi
    0x21f6eaa: je     21f6ed6
    0x21f6eac: mov    r14,rsp
    0x21f6eaf: mov    rdi,r14
    0x21f6eb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6eb7: add    rbx,0x40
    0x21f6ebb: mov    rdi,rbx
    0x21f6ebe: mov    rsi,r14
    0x21f6ec1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6ec6: mov    rdi,rsp
    0x21f6ec9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6ece: add    rsp,0x8
    0x21f6ed2: pop    rbx
    0x21f6ed3: pop    r14
    0x21f6ed5: ret
    0x21f6ed6: add    rbx,0x40
    0x21f6eda: mov    rdi,rbx
    0x21f6edd: add    rsp,0x8
    0x21f6ee1: pop    rbx
    0x21f6ee2: pop    r14
    0x21f6ee4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6ee9: mov    rbx,rax
    0x21f6eec: mov    rdi,rsp
    0x21f6eef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6ef4: mov    rdi,rbx
    0x21f6ef7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f6ea0);
}

// XP2 pending 0x21f6f00
void EmergencyScoreSource::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f6f00: push   r14
    0x21f6f02: push   rbx
    0x21f6f03: push   rax
    0x21f6f04: mov    rbx,rsi
    0x21f6f07: mov    r14,rdi
    0x21f6f0a: lea    rdi,[r14+0x38]
    0x21f6f0e: test   rbx,rbx
    0x21f6f11: je     21f6f25
    0x21f6f13: mov    rsi,rbx
    0x21f6f16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f6f1b: mov    rdi,rbx
    0x21f6f1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6f23: jmp    21f6f2c
    0x21f6f25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f6f2a: xor    eax,eax
    0x21f6f2c: mov    DWORD PTR [r14+0x18],eax
    0x21f6f30: add    rsp,0x8
    0x21f6f34: pop    rbx
    0x21f6f35: pop    r14
    0x21f6f37: ret
    */
    ::xp2::unimplemented(0x21f6f00);
}

// XP2 pending 0x21f6f40
void EmergencyScoreSource::SetFromBuilding(const char * fromBuilding) {
    /* XP2 assembly
    0x21f6f40: push   r15
    0x21f6f42: push   r14
    0x21f6f44: push   rbx
    0x21f6f45: sub    rsp,0x10
    0x21f6f49: mov    rbx,rsi
    0x21f6f4c: mov    r14,rdi
    0x21f6f4f: test   rbx,rbx
    0x21f6f52: je     21f6f84
    0x21f6f54: lea    r15,[rsp+0x8]
    0x21f6f59: mov    rdi,r15
    0x21f6f5c: mov    rsi,rbx
    0x21f6f5f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6f64: lea    rdi,[r14+0x50]
    0x21f6f68: mov    rsi,r15
    0x21f6f6b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6f70: lea    rdi,[rsp+0x8]
    0x21f6f75: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6f7a: mov    rdi,rbx
    0x21f6f7d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6f82: jmp    21f6f8f
    0x21f6f84: lea    rdi,[r14+0x50]
    0x21f6f88: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f6f8d: xor    eax,eax
    0x21f6f8f: mov    DWORD PTR [r14+0x1c],eax
    0x21f6f93: add    rsp,0x10
    0x21f6f97: pop    rbx
    0x21f6f98: pop    r14
    0x21f6f9a: pop    r15
    0x21f6f9c: ret
    0x21f6f9d: mov    rbx,rax
    0x21f6fa0: lea    rdi,[rsp+0x8]
    0x21f6fa5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6faa: mov    rdi,rbx
    0x21f6fad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f6f40);
}

// XP2 pending 0x21f6fc0
void EmergencyScoreSource::SetFromDistrict(const char * fromDistrict) {
    /* XP2 assembly
    0x21f6fc0: push   r15
    0x21f6fc2: push   r14
    0x21f6fc4: push   rbx
    0x21f6fc5: sub    rsp,0x10
    0x21f6fc9: mov    rbx,rsi
    0x21f6fcc: mov    r14,rdi
    0x21f6fcf: test   rbx,rbx
    0x21f6fd2: je     21f7004
    0x21f6fd4: lea    r15,[rsp+0x8]
    0x21f6fd9: mov    rdi,r15
    0x21f6fdc: mov    rsi,rbx
    0x21f6fdf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f6fe4: lea    rdi,[r14+0x60]
    0x21f6fe8: mov    rsi,r15
    0x21f6feb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f6ff0: lea    rdi,[rsp+0x8]
    0x21f6ff5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6ffa: mov    rdi,rbx
    0x21f6ffd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7002: jmp    21f700f
    0x21f7004: lea    rdi,[r14+0x60]
    0x21f7008: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f700d: xor    eax,eax
    0x21f700f: mov    DWORD PTR [r14+0x20],eax
    0x21f7013: add    rsp,0x10
    0x21f7017: pop    rbx
    0x21f7018: pop    r14
    0x21f701a: pop    r15
    0x21f701c: ret
    0x21f701d: mov    rbx,rax
    0x21f7020: lea    rdi,[rsp+0x8]
    0x21f7025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f702a: mov    rdi,rbx
    0x21f702d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f6fc0);
}

// XP2 pending 0x21f7040
void EmergencyScoreSource::SetFromGreatPerson(const char * fromGreatPerson) {
    /* XP2 assembly
    0x21f7040: push   r15
    0x21f7042: push   r14
    0x21f7044: push   rbx
    0x21f7045: sub    rsp,0x10
    0x21f7049: mov    rbx,rsi
    0x21f704c: mov    r14,rdi
    0x21f704f: test   rbx,rbx
    0x21f7052: je     21f7084
    0x21f7054: lea    r15,[rsp+0x8]
    0x21f7059: mov    rdi,r15
    0x21f705c: mov    rsi,rbx
    0x21f705f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7064: lea    rdi,[r14+0x70]
    0x21f7068: mov    rsi,r15
    0x21f706b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7070: lea    rdi,[rsp+0x8]
    0x21f7075: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f707a: mov    rdi,rbx
    0x21f707d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7082: jmp    21f708f
    0x21f7084: lea    rdi,[r14+0x70]
    0x21f7088: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f708d: xor    eax,eax
    0x21f708f: mov    DWORD PTR [r14+0x24],eax
    0x21f7093: add    rsp,0x10
    0x21f7097: pop    rbx
    0x21f7098: pop    r14
    0x21f709a: pop    r15
    0x21f709c: ret
    0x21f709d: mov    rbx,rax
    0x21f70a0: lea    rdi,[rsp+0x8]
    0x21f70a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f70aa: mov    rdi,rbx
    0x21f70ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f7040);
}

// XP2 pending 0x21f70c0
void EmergencyScoreSource::SetFromProject(const char * fromProject) {
    /* XP2 assembly
    0x21f70c0: push   r15
    0x21f70c2: push   r14
    0x21f70c4: push   rbx
    0x21f70c5: sub    rsp,0x10
    0x21f70c9: mov    rbx,rsi
    0x21f70cc: mov    r14,rdi
    0x21f70cf: test   rbx,rbx
    0x21f70d2: je     21f7107
    0x21f70d4: lea    r15,[rsp+0x8]
    0x21f70d9: mov    rdi,r15
    0x21f70dc: mov    rsi,rbx
    0x21f70df: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f70e4: mov    rdi,r14
    0x21f70e7: sub    rdi,0xffffffffffffff80
    0x21f70eb: mov    rsi,r15
    0x21f70ee: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f70f3: lea    rdi,[rsp+0x8]
    0x21f70f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f70fd: mov    rdi,rbx
    0x21f7100: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7105: jmp    21f7115
    0x21f7107: mov    rdi,r14
    0x21f710a: sub    rdi,0xffffffffffffff80
    0x21f710e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7113: xor    eax,eax
    0x21f7115: mov    DWORD PTR [r14+0x28],eax
    0x21f7119: add    rsp,0x10
    0x21f711d: pop    rbx
    0x21f711e: pop    r14
    0x21f7120: pop    r15
    0x21f7122: ret
    0x21f7123: mov    rbx,rax
    0x21f7126: lea    rdi,[rsp+0x8]
    0x21f712b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7130: mov    rdi,rbx
    0x21f7133: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f70c0);
}

// XP2 pending 0x21f7140
void EmergencyScoreSource::SetScoreSourceType(const char * scoreSourceType) {
    /* XP2 assembly
    0x21f7140: push   r15
    0x21f7142: push   r14
    0x21f7144: push   rbx
    0x21f7145: sub    rsp,0x10
    0x21f7149: mov    rbx,rsi
    0x21f714c: mov    r14,rdi
    0x21f714f: test   rbx,rbx
    0x21f7152: je     21f7187
    0x21f7154: lea    r15,[rsp+0x8]
    0x21f7159: mov    rdi,r15
    0x21f715c: mov    rsi,rbx
    0x21f715f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7164: lea    rdi,[r14+0x90]
    0x21f716b: mov    rsi,r15
    0x21f716e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7173: lea    rdi,[rsp+0x8]
    0x21f7178: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f717d: mov    rdi,rbx
    0x21f7180: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7185: jmp    21f7195
    0x21f7187: lea    rdi,[r14+0x90]
    0x21f718e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7193: xor    eax,eax
    0x21f7195: mov    DWORD PTR [r14+0x2c],eax
    0x21f7199: add    rsp,0x10
    0x21f719d: pop    rbx
    0x21f719e: pop    r14
    0x21f71a0: pop    r15
    0x21f71a2: ret
    0x21f71a3: mov    rbx,rax
    0x21f71a6: lea    rdi,[rsp+0x8]
    0x21f71ab: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f71b0: mov    rdi,rbx
    0x21f71b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f7140);
}

// XP2 pending 0x2231cf0
void EmergencyScoreSource::Construct() {
    /* XP2 assembly
    0x2231cf0: push   rbp
    0x2231cf1: push   r15
    0x2231cf3: push   r14
    0x2231cf5: push   r13
    0x2231cf7: push   r12
    0x2231cf9: push   rbx
    0x2231cfa: sub    rsp,0x18
    0x2231cfe: mov    rbx,rdi
    0x2231d01: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231d06: mov    rax,QWORD PTR [rip+0x18e208b]        # 3b13d98 <vtable for GameCore::Definition::EmergencyScoreSource+0xef1f0>
    0x2231d0d: add    rax,0x10
    0x2231d11: mov    QWORD PTR [rbx],rax
    0x2231d14: lea    r14,[rbx+0x38]
    0x2231d18: mov    rdi,r14
    0x2231d1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231d20: lea    rbp,[rbx+0x40]
    0x2231d24: mov    rdi,rbp
    0x2231d27: mov    QWORD PTR [rsp+0x10],r14
    0x2231d2c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d31: lea    r12,[rbx+0x50]
    0x2231d35: mov    rdi,r12
    0x2231d38: mov    QWORD PTR [rsp+0x8],rbp
    0x2231d3d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d42: lea    r15,[rbx+0x60]
    0x2231d46: mov    rdi,r15
    0x2231d49: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d4e: lea    r13,[rbx+0x70]
    0x2231d52: mov    rdi,r13
    0x2231d55: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d5a: mov    r14,rbx
    0x2231d5d: sub    r14,0xffffffffffffff80
    0x2231d61: mov    rdi,r14
    0x2231d64: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d69: lea    rdi,[rbx+0x90]
    0x2231d70: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d75: add    rsp,0x18
    0x2231d79: pop    rbx
    0x2231d7a: pop    r12
    0x2231d7c: pop    r13
    0x2231d7e: pop    r14
    0x2231d80: pop    r15
    0x2231d82: pop    rbp
    0x2231d83: ret
    0x2231d84: mov    rbp,rax
    0x2231d87: mov    rdi,r14
    0x2231d8a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231d8f: jmp    2231d94
    0x2231d91: mov    rbp,rax
    0x2231d94: mov    rdi,r13
    0x2231d97: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231d9c: jmp    2231da1
    0x2231d9e: mov    rbp,rax
    0x2231da1: mov    rdi,r15
    0x2231da4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231da9: jmp    2231dae
    0x2231dab: mov    rbp,rax
    0x2231dae: mov    rdi,r12
    0x2231db1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231db6: jmp    2231dbb
    0x2231db8: mov    rbp,rax
    0x2231dbb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2231dc0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231dc5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2231dca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231dcf: mov    rdi,rbx
    0x2231dd2: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2231dd7: mov    rdi,rbp
    0x2231dda: call   1f76d40 <_Unwind_Resume@plt>
    0x2231ddf: mov    rbp,rax
    0x2231de2: jmp    2231dc5
    0x2231de4: mov    rbp,rax
    0x2231de7: jmp    2231dcf
    */
    ::xp2::unimplemented(0x2231cf0);
}

// XP2 pending 0x227b670
// XP2 pending 0x227b6d0
void EmergencyScoreSource::Destruct() {
    /* XP2 assembly
    0x227b670: push   rbx
    0x227b671: mov    rbx,rdi
    0x227b674: mov    rax,QWORD PTR [rip+0x189871d]        # 3b13d98 <vtable for GameCore::Definition::EmergencyScoreSource+0xef1f0>
    0x227b67b: add    rax,0x10
    0x227b67f: mov    QWORD PTR [rbx],rax
    0x227b682: lea    rdi,[rbx+0x90]
    0x227b689: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b68e: mov    rdi,rbx
    0x227b691: sub    rdi,0xffffffffffffff80
    0x227b695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b69a: lea    rdi,[rbx+0x70]
    0x227b69e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6a3: lea    rdi,[rbx+0x60]
    0x227b6a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6ac: lea    rdi,[rbx+0x50]
    0x227b6b0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6b5: lea    rdi,[rbx+0x40]
    0x227b6b9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6be: lea    rdi,[rbx+0x38]
    0x227b6c2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b6c7: mov    rdi,rbx
    0x227b6ca: pop    rbx
    0x227b6cb: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b6d0: push   rbx
    0x227b6d1: mov    rbx,rdi
    0x227b6d4: call   1e1f600 <GameCore::Definition::EmergencyScoreSource::~EmergencyScoreSource()@plt>
    0x227b6d9: mov    rdi,rbx
    0x227b6dc: pop    rbx
    0x227b6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b670);
}

// XP2 pending 0x231bce0
void EmergencyScoreSource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bce0: push   r14
    0x231bce2: push   rbx
    0x231bce3: push   rax
    0x231bce4: mov    r14,rsi
    0x231bce7: mov    rbx,rdi
    0x231bcea: call   1ee37d0 <GameCore::Definition::EmergencyScoreSource::GetTypeName() const@plt>
    0x231bcef: mov    rdi,rbx
    0x231bcf2: mov    rsi,r14
    0x231bcf5: mov    rdx,rax
    0x231bcf8: add    rsp,0x8
    0x231bcfc: pop    rbx
    0x231bcfd: pop    r14
    0x231bcff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bce0);
}

// XP2 pending 0x231bd10
const char * EmergencyScoreSource::GetTypeName() const {
    /* XP2 assembly
    0x231bd10: push   rbx
    0x231bd11: mov    rbx,rdi
    0x231bd14: add    rbx,0x90
    0x231bd1b: mov    rdi,rbx
    0x231bd1e: call   1f17730 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator bool() const@plt>
    0x231bd23: test   al,al
    0x231bd25: je     231bd38
    0x231bd27: mov    rdi,rbx
    0x231bd2a: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x231bd2f: mov    rdi,rax
    0x231bd32: pop    rbx
    0x231bd33: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x231bd38: xor    eax,eax
    0x231bd3a: pop    rbx
    0x231bd3b: ret
    */
    ::xp2::unimplemented(0x231bd10);
}

// XP2 pending 0x272e9f0
const char * EmergencyScoreSource::GetDescription() const {
    /* XP2 assembly
    0x272e9f0: push   rbx
    0x272e9f1: mov    rbx,rdi
    0x272e9f4: add    rbx,0x40
    0x272e9f8: mov    rdi,rbx
    0x272e9fb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ea00: test   al,al
    0x272ea02: je     272ea15
    0x272ea04: mov    rdi,rbx
    0x272ea07: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ea0c: mov    rdi,rax
    0x272ea0f: pop    rbx
    0x272ea10: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ea15: xor    eax,eax
    0x272ea17: pop    rbx
    0x272ea18: ret
    */
    ::xp2::unimplemented(0x272e9f0);
}

} // namespace GameCore::Definition

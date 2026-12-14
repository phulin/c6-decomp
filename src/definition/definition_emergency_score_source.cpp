
#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyScoreSource
// XP2 pending 0x2231cf0
GameCore::Definition::EmergencyScoreSource::EmergencyScoreSource() {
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
    throw "TODO: reconstruct 0x2231cf0";
}
// XP2 pending 0x227b670
GameCore::Definition::EmergencyScoreSource::~EmergencyScoreSource() {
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
    throw "TODO: reconstruct 0x227b670";
}
// XP2 pending 0x227b6d0
GameCore::Definition::EmergencyScoreSource::~EmergencyScoreSource() {
    /* XP2 assembly
    0x227b6d0: push   rbx
    0x227b6d1: mov    rbx,rdi
    0x227b6d4: call   1e1f600 <GameCore::Definition::EmergencyScoreSource::~EmergencyScoreSource()@plt>
    0x227b6d9: mov    rdi,rbx
    0x227b6dc: pop    rbx
    0x227b6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b6d0";
}
// XP2 pending 0x2290910
int32 GameCore::Definition::EmergencyScoreSource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2290910: mov    eax,DWORD PTR [rdi+0x10]
    0x2290913: ret
    */
    throw "TODO: reconstruct 0x2290910";
}
// XP2 pending 0x2231df0
void GameCore::Definition::EmergencyScoreSource::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2231df0: mov    DWORD PTR [rdi+0x10],esi
    0x2231df3: ret
    */
    throw "TODO: reconstruct 0x2231df0";
}
// XP2 pending 0x22c7430
void GameCore::Definition::EmergencyScoreSource::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c7430: mov    DWORD PTR [rdi+0x14],esi
    0x22c7433: ret
    */
    throw "TODO: reconstruct 0x22c7430";
}
// XP2 pending 0x22c7960
uint32 GameCore::Definition::EmergencyScoreSource::GetTypeHash() const {
    /* XP2 assembly
    0x22c7960: mov    eax,DWORD PTR [rdi+0x2c]
    0x22c7963: ret
    */
    throw "TODO: reconstruct 0x22c7960";
}
// XP2 pending 0x231bd10
const char * GameCore::Definition::EmergencyScoreSource::GetTypeName() const {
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
    throw "TODO: reconstruct 0x231bd10";
}
// XP2 pending 0x2231e00
void GameCore::Definition::EmergencyScoreSource::SetIsAttackedEnemyCity(bool attackedEnemyCity) {
    /* XP2 assembly
    0x2231e00: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231e07: and    eax,0xfffe
    0x2231e0c: or     eax,esi
    0x2231e0e: mov    WORD PTR [rdi+0xa0],ax
    0x2231e15: ret
    */
    throw "TODO: reconstruct 0x2231e00";
}
// XP2 pending 0x272e9f0
const char * GameCore::Definition::EmergencyScoreSource::GetDescription() const {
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
    throw "TODO: reconstruct 0x272e9f0";
}
// XP2 pending 0x21f6ea0
void GameCore::Definition::EmergencyScoreSource::SetDescription(const char * description) {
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
    throw "TODO: reconstruct 0x21f6ea0";
}
// XP2 pending 0x21f6f00
void GameCore::Definition::EmergencyScoreSource::SetEmergencyType(const char * emergencyType) {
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
    throw "TODO: reconstruct 0x21f6f00";
}
// XP2 pending 0x2231e20
void GameCore::Definition::EmergencyScoreSource::SetIsFromAtWar(bool fromAtWar) {
    /* XP2 assembly
    0x2231e20: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231e27: and    eax,0xfffd
    0x2231e2c: lea    eax,[rax+rsi*2]
    0x2231e2f: mov    WORD PTR [rdi+0xa0],ax
    0x2231e36: ret
    */
    throw "TODO: reconstruct 0x2231e20";
}
// XP2 pending 0x2231e40
void GameCore::Definition::EmergencyScoreSource::SetIsFromBadCO2Footprint(bool fromBadCO2Footprint) {
    /* XP2 assembly
    0x2231e40: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231e47: and    eax,0xfffb
    0x2231e4c: lea    eax,[rax+rsi*4]
    0x2231e4f: mov    WORD PTR [rdi+0xa0],ax
    0x2231e56: ret
    */
    throw "TODO: reconstruct 0x2231e40";
}
// XP2 pending 0x21f6f40
void GameCore::Definition::EmergencyScoreSource::SetFromBuilding(const char * fromBuilding) {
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
    throw "TODO: reconstruct 0x21f6f40";
}
// XP2 pending 0x2231e60
void GameCore::Definition::EmergencyScoreSource::SetIsFromCO2Footprint(bool fromCO2Footprint) {
    /* XP2 assembly
    0x2231e60: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231e67: and    eax,0xfff7
    0x2231e6c: lea    eax,[rax+rsi*8]
    0x2231e6f: mov    WORD PTR [rdi+0xa0],ax
    0x2231e76: ret
    */
    throw "TODO: reconstruct 0x2231e60";
}
// XP2 pending 0x21f6fc0
void GameCore::Definition::EmergencyScoreSource::SetFromDistrict(const char * fromDistrict) {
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
    throw "TODO: reconstruct 0x21f6fc0";
}
// XP2 pending 0x2231e80
void GameCore::Definition::EmergencyScoreSource::SetIsFromFavor(bool fromFavor) {
    /* XP2 assembly
    0x2231e80: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231e87: shl    esi,0x4
    0x2231e8a: and    eax,0xffef
    0x2231e8f: or     eax,esi
    0x2231e91: mov    WORD PTR [rdi+0xa0],ax
    0x2231e98: ret
    */
    throw "TODO: reconstruct 0x2231e80";
}
// XP2 pending 0x2231ea0
void GameCore::Definition::EmergencyScoreSource::SetIsFromGold(bool fromGold) {
    /* XP2 assembly
    0x2231ea0: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231ea7: shl    esi,0x5
    0x2231eaa: and    eax,0xffdf
    0x2231eaf: or     eax,esi
    0x2231eb1: mov    WORD PTR [rdi+0xa0],ax
    0x2231eb8: ret
    */
    throw "TODO: reconstruct 0x2231ea0";
}
// XP2 pending 0x21f7040
void GameCore::Definition::EmergencyScoreSource::SetFromGreatPerson(const char * fromGreatPerson) {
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
    throw "TODO: reconstruct 0x21f7040";
}
// XP2 pending 0x21f70c0
void GameCore::Definition::EmergencyScoreSource::SetFromProject(const char * fromProject) {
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
    throw "TODO: reconstruct 0x21f70c0";
}
// XP2 pending 0x2231ec0
void GameCore::Definition::EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool fromSacrificedUnitStrength) {
    /* XP2 assembly
    0x2231ec0: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231ec7: shl    esi,0x6
    0x2231eca: and    eax,0xffbf
    0x2231ecf: or     eax,esi
    0x2231ed1: mov    WORD PTR [rdi+0xa0],ax
    0x2231ed8: ret
    */
    throw "TODO: reconstruct 0x2231ec0";
}
// XP2 pending 0x2231ee0
void GameCore::Definition::EmergencyScoreSource::SetIsKilledEnemyUnit(bool killedEnemyUnit) {
    /* XP2 assembly
    0x2231ee0: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231ee7: shl    esi,0x7
    0x2231eea: and    eax,0xff7f
    0x2231eef: or     eax,esi
    0x2231ef1: mov    WORD PTR [rdi+0xa0],ax
    0x2231ef8: ret
    */
    throw "TODO: reconstruct 0x2231ee0";
}
// XP2 pending 0x2231f00
void GameCore::Definition::EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool militaryInEnemyTerritory) {
    /* XP2 assembly
    0x2231f00: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231f07: shl    esi,0x8
    0x2231f0a: and    eax,0xfeff
    0x2231f0f: or     eax,esi
    0x2231f11: mov    WORD PTR [rdi+0xa0],ax
    0x2231f18: ret
    */
    throw "TODO: reconstruct 0x2231f00";
}
// XP2 pending 0x2231f20
void GameCore::Definition::EmergencyScoreSource::SetIsReligionAttackedEnemy(bool religionAttackedEnemy) {
    /* XP2 assembly
    0x2231f20: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231f27: shl    esi,0x9
    0x2231f2a: and    eax,0xfdff
    0x2231f2f: or     eax,esi
    0x2231f31: mov    WORD PTR [rdi+0xa0],ax
    0x2231f38: ret
    */
    throw "TODO: reconstruct 0x2231f20";
}
// XP2 pending 0x2231f40
void GameCore::Definition::EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool religiousInEnemyTerritory) {
    /* XP2 assembly
    0x2231f40: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231f47: shl    esi,0xa
    0x2231f4a: and    eax,0xfbff
    0x2231f4f: or     eax,esi
    0x2231f51: mov    WORD PTR [rdi+0xa0],ax
    0x2231f58: ret
    */
    throw "TODO: reconstruct 0x2231f40";
}
// XP2 pending 0x2231f60
void GameCore::Definition::EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool religiousUnitsInEnemyTerritory) {
    /* XP2 assembly
    0x2231f60: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231f67: shl    esi,0xb
    0x2231f6a: and    eax,0xf7ff
    0x2231f6f: or     eax,esi
    0x2231f71: mov    WORD PTR [rdi+0xa0],ax
    0x2231f78: ret
    */
    throw "TODO: reconstruct 0x2231f60";
}
// XP2 pending 0x2231f80
void GameCore::Definition::EmergencyScoreSource::SetScoreAmount(int32 scoreAmount) {
    /* XP2 assembly
    0x2231f80: mov    DWORD PTR [rdi+0x30],esi
    0x2231f83: ret
    */
    throw "TODO: reconstruct 0x2231f80";
}
// XP2 pending 0x21f7140
void GameCore::Definition::EmergencyScoreSource::SetScoreSourceType(const char * scoreSourceType) {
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
    throw "TODO: reconstruct 0x21f7140";
}
// XP2 pending 0x2231f90
void GameCore::Definition::EmergencyScoreSource::SetIsSpreadReligion(bool spreadReligion) {
    /* XP2 assembly
    0x2231f90: movzx  eax,WORD PTR [rdi+0xa0]
    0x2231f97: shl    esi,0xc
    0x2231f9a: and    eax,0xefff
    0x2231f9f: or     eax,esi
    0x2231fa1: mov    WORD PTR [rdi+0xa0],ax
    0x2231fa8: ret
    */
    throw "TODO: reconstruct 0x2231f90";
}
// XP2 pending 0x231bce0
void GameCore::Definition::EmergencyScoreSource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyScoreSourceCollectionBuilder
// XP2 pending 0x21f71c0
GameCore::Definition::EmergencyScoreSource * GameCore::Definition::EmergencyScoreSourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f71c0: push   r14
    0x21f71c2: push   rbx
    0x21f71c3: push   rax
    0x21f71c4: mov    rbx,rdi
    0x21f71c7: mov    edi,0xa8
    0x21f71cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f71d1: mov    r14,rax
    0x21f71d4: xorps  xmm0,xmm0
    0x21f71d7: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21f71df: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f71e7: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f71ec: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f71f1: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f71f6: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f71fb: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f7200: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f7205: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f720a: movaps XMMWORD PTR [r14],xmm0
    0x21f720e: mov    QWORD PTR [r14+0xa0],0x0
    0x21f7219: mov    rdi,r14
    0x21f721c: call   1f944b0 <GameCore::Definition::EmergencyScoreSource::EmergencyScoreSource()@plt>
    0x21f7221: mov    rax,QWORD PTR [rbx]
    0x21f7224: xor    esi,esi
    0x21f7226: mov    rdi,rbx
    0x21f7229: call   QWORD PTR [rax+0xf8]
    0x21f722f: mov    rdi,r14
    0x21f7232: mov    esi,eax
    0x21f7234: call   1ef9c00 <GameCore::Definition::EmergencyScoreSource::SetDatabaseRowId(int)@plt>
    0x21f7239: mov    rax,QWORD PTR [rbx]
    0x21f723c: mov    esi,0x1
    0x21f7241: mov    rdi,rbx
    0x21f7244: call   QWORD PTR [rax+0xf0]
    0x21f724a: movzx  esi,al
    0x21f724d: mov    rdi,r14
    0x21f7250: call   1e879e0 <GameCore::Definition::EmergencyScoreSource::SetIsAttackedEnemyCity(bool)@plt>
    0x21f7255: mov    rax,QWORD PTR [rbx]
    0x21f7258: mov    esi,0x2
    0x21f725d: mov    rdi,rbx
    0x21f7260: call   QWORD PTR [rax+0xd0]
    0x21f7266: cmp    eax,0x5
    0x21f7269: jne    21f7272
    0x21f726b: xor    esi,esi
    0x21f726d: mov    rdi,r14
    0x21f7270: jmp    21f7289
    0x21f7272: mov    rax,QWORD PTR [rbx]
    0x21f7275: mov    esi,0x2
    0x21f727a: mov    rdi,rbx
    0x21f727d: call   QWORD PTR [rax+0xe8]
    0x21f7283: mov    rdi,r14
    0x21f7286: mov    rsi,rax
    0x21f7289: call   1e2d600 <GameCore::Definition::EmergencyScoreSource::SetDescription(char const*)@plt>
    0x21f728e: mov    rax,QWORD PTR [rbx]
    0x21f7291: mov    esi,0x3
    0x21f7296: mov    rdi,rbx
    0x21f7299: call   QWORD PTR [rax+0xe8]
    0x21f729f: mov    rdi,r14
    0x21f72a2: mov    rsi,rax
    0x21f72a5: call   1e15ae0 <GameCore::Definition::EmergencyScoreSource::SetEmergencyType(char const*)@plt>
    0x21f72aa: mov    rax,QWORD PTR [rbx]
    0x21f72ad: mov    esi,0x4
    0x21f72b2: mov    rdi,rbx
    0x21f72b5: call   QWORD PTR [rax+0xf0]
    0x21f72bb: movzx  esi,al
    0x21f72be: mov    rdi,r14
    0x21f72c1: call   1eea080 <GameCore::Definition::EmergencyScoreSource::SetIsFromAtWar(bool)@plt>
    0x21f72c6: mov    rax,QWORD PTR [rbx]
    0x21f72c9: mov    esi,0x5
    0x21f72ce: mov    rdi,rbx
    0x21f72d1: call   QWORD PTR [rax+0xf0]
    0x21f72d7: movzx  esi,al
    0x21f72da: mov    rdi,r14
    0x21f72dd: call   1ead8a0 <GameCore::Definition::EmergencyScoreSource::SetIsFromBadCO2Footprint(bool)@plt>
    0x21f72e2: mov    rax,QWORD PTR [rbx]
    0x21f72e5: mov    esi,0x6
    0x21f72ea: mov    rdi,rbx
    0x21f72ed: call   QWORD PTR [rax+0xd0]
    0x21f72f3: cmp    eax,0x5
    0x21f72f6: jne    21f72ff
    0x21f72f8: xor    esi,esi
    0x21f72fa: mov    rdi,r14
    0x21f72fd: jmp    21f7316
    0x21f72ff: mov    rax,QWORD PTR [rbx]
    0x21f7302: mov    esi,0x6
    0x21f7307: mov    rdi,rbx
    0x21f730a: call   QWORD PTR [rax+0xe8]
    0x21f7310: mov    rdi,r14
    0x21f7313: mov    rsi,rax
    0x21f7316: call   1e6f3a0 <GameCore::Definition::EmergencyScoreSource::SetFromBuilding(char const*)@plt>
    0x21f731b: mov    rax,QWORD PTR [rbx]
    0x21f731e: mov    esi,0x7
    0x21f7323: mov    rdi,rbx
    0x21f7326: call   QWORD PTR [rax+0xf0]
    0x21f732c: movzx  esi,al
    0x21f732f: mov    rdi,r14
    0x21f7332: call   1e55870 <GameCore::Definition::EmergencyScoreSource::SetIsFromCO2Footprint(bool)@plt>
    0x21f7337: mov    rax,QWORD PTR [rbx]
    0x21f733a: mov    esi,0x8
    0x21f733f: mov    rdi,rbx
    0x21f7342: call   QWORD PTR [rax+0xd0]
    0x21f7348: cmp    eax,0x5
    0x21f734b: jne    21f7354
    0x21f734d: xor    esi,esi
    0x21f734f: mov    rdi,r14
    0x21f7352: jmp    21f736b
    0x21f7354: mov    rax,QWORD PTR [rbx]
    0x21f7357: mov    esi,0x8
    0x21f735c: mov    rdi,rbx
    0x21f735f: call   QWORD PTR [rax+0xe8]
    0x21f7365: mov    rdi,r14
    0x21f7368: mov    rsi,rax
    0x21f736b: call   1f0c5c0 <GameCore::Definition::EmergencyScoreSource::SetFromDistrict(char const*)@plt>
    0x21f7370: mov    rax,QWORD PTR [rbx]
    0x21f7373: mov    esi,0x9
    0x21f7378: mov    rdi,rbx
    0x21f737b: call   QWORD PTR [rax+0xf0]
    0x21f7381: movzx  esi,al
    0x21f7384: mov    rdi,r14
    0x21f7387: call   1e5b270 <GameCore::Definition::EmergencyScoreSource::SetIsFromFavor(bool)@plt>
    0x21f738c: mov    rax,QWORD PTR [rbx]
    0x21f738f: mov    esi,0xa
    0x21f7394: mov    rdi,rbx
    0x21f7397: call   QWORD PTR [rax+0xf0]
    0x21f739d: movzx  esi,al
    0x21f73a0: mov    rdi,r14
    0x21f73a3: call   1e94420 <GameCore::Definition::EmergencyScoreSource::SetIsFromGold(bool)@plt>
    0x21f73a8: mov    rax,QWORD PTR [rbx]
    0x21f73ab: mov    esi,0xb
    0x21f73b0: mov    rdi,rbx
    0x21f73b3: call   QWORD PTR [rax+0xd0]
    0x21f73b9: cmp    eax,0x5
    0x21f73bc: jne    21f73c5
    0x21f73be: xor    esi,esi
    0x21f73c0: mov    rdi,r14
    0x21f73c3: jmp    21f73dc
    0x21f73c5: mov    rax,QWORD PTR [rbx]
    0x21f73c8: mov    esi,0xb
    0x21f73cd: mov    rdi,rbx
    0x21f73d0: call   QWORD PTR [rax+0xe8]
    0x21f73d6: mov    rdi,r14
    0x21f73d9: mov    rsi,rax
    0x21f73dc: call   1efdde0 <GameCore::Definition::EmergencyScoreSource::SetFromGreatPerson(char const*)@plt>
    0x21f73e1: mov    rax,QWORD PTR [rbx]
    0x21f73e4: mov    esi,0xc
    0x21f73e9: mov    rdi,rbx
    0x21f73ec: call   QWORD PTR [rax+0xd0]
    0x21f73f2: cmp    eax,0x5
    0x21f73f5: jne    21f73fe
    0x21f73f7: xor    esi,esi
    0x21f73f9: mov    rdi,r14
    0x21f73fc: jmp    21f7415
    0x21f73fe: mov    rax,QWORD PTR [rbx]
    0x21f7401: mov    esi,0xc
    0x21f7406: mov    rdi,rbx
    0x21f7409: call   QWORD PTR [rax+0xe8]
    0x21f740f: mov    rdi,r14
    0x21f7412: mov    rsi,rax
    0x21f7415: call   1f422d0 <GameCore::Definition::EmergencyScoreSource::SetFromProject(char const*)@plt>
    0x21f741a: mov    rax,QWORD PTR [rbx]
    0x21f741d: mov    esi,0xd
    0x21f7422: mov    rdi,rbx
    0x21f7425: call   QWORD PTR [rax+0xf0]
    0x21f742b: movzx  esi,al
    0x21f742e: mov    rdi,r14
    0x21f7431: call   1e62870 <GameCore::Definition::EmergencyScoreSource::SetIsFromSacrificedUnitStrength(bool)@plt>
    0x21f7436: mov    rax,QWORD PTR [rbx]
    0x21f7439: mov    esi,0xe
    0x21f743e: mov    rdi,rbx
    0x21f7441: call   QWORD PTR [rax+0xf0]
    0x21f7447: movzx  esi,al
    0x21f744a: mov    rdi,r14
    0x21f744d: call   1e13ca0 <GameCore::Definition::EmergencyScoreSource::SetIsKilledEnemyUnit(bool)@plt>
    0x21f7452: mov    rax,QWORD PTR [rbx]
    0x21f7455: mov    esi,0xf
    0x21f745a: mov    rdi,rbx
    0x21f745d: call   QWORD PTR [rax+0xf0]
    0x21f7463: movzx  esi,al
    0x21f7466: mov    rdi,r14
    0x21f7469: call   1e4db10 <GameCore::Definition::EmergencyScoreSource::SetIsMilitaryInEnemyTerritory(bool)@plt>
    0x21f746e: mov    rax,QWORD PTR [rbx]
    0x21f7471: mov    esi,0x10
    0x21f7476: mov    rdi,rbx
    0x21f7479: call   QWORD PTR [rax+0xf0]
    0x21f747f: movzx  esi,al
    0x21f7482: mov    rdi,r14
    0x21f7485: call   1e611c0 <GameCore::Definition::EmergencyScoreSource::SetIsReligionAttackedEnemy(bool)@plt>
    0x21f748a: mov    rax,QWORD PTR [rbx]
    0x21f748d: mov    esi,0x11
    0x21f7492: mov    rdi,rbx
    0x21f7495: call   QWORD PTR [rax+0xf0]
    0x21f749b: movzx  esi,al
    0x21f749e: mov    rdi,r14
    0x21f74a1: call   1e09e00 <GameCore::Definition::EmergencyScoreSource::SetIsReligiousInEnemyTerritory(bool)@plt>
    0x21f74a6: mov    rax,QWORD PTR [rbx]
    0x21f74a9: mov    esi,0x12
    0x21f74ae: mov    rdi,rbx
    0x21f74b1: call   QWORD PTR [rax+0xf0]
    0x21f74b7: movzx  esi,al
    0x21f74ba: mov    rdi,r14
    0x21f74bd: call   1ef0640 <GameCore::Definition::EmergencyScoreSource::SetIsReligiousUnitsInEnemyTerritory(bool)@plt>
    0x21f74c2: mov    rax,QWORD PTR [rbx]
    0x21f74c5: mov    esi,0x13
    0x21f74ca: mov    rdi,rbx
    0x21f74cd: call   QWORD PTR [rax+0xf8]
    0x21f74d3: mov    rdi,r14
    0x21f74d6: mov    esi,eax
    0x21f74d8: call   1ef8130 <GameCore::Definition::EmergencyScoreSource::SetScoreAmount(int)@plt>
    0x21f74dd: mov    rax,QWORD PTR [rbx]
    0x21f74e0: mov    esi,0x14
    0x21f74e5: mov    rdi,rbx
    0x21f74e8: call   QWORD PTR [rax+0xd0]
    0x21f74ee: cmp    eax,0x5
    0x21f74f1: jne    21f74fa
    0x21f74f3: xor    esi,esi
    0x21f74f5: mov    rdi,r14
    0x21f74f8: jmp    21f7511
    0x21f74fa: mov    rax,QWORD PTR [rbx]
    0x21f74fd: mov    esi,0x14
    0x21f7502: mov    rdi,rbx
    0x21f7505: call   QWORD PTR [rax+0xe8]
    0x21f750b: mov    rdi,r14
    0x21f750e: mov    rsi,rax
    0x21f7511: call   1f76ea0 <GameCore::Definition::EmergencyScoreSource::SetScoreSourceType(char const*)@plt>
    0x21f7516: mov    rax,QWORD PTR [rbx]
    0x21f7519: mov    esi,0x15
    0x21f751e: mov    rdi,rbx
    0x21f7521: call   QWORD PTR [rax+0xf0]
    0x21f7527: movzx  esi,al
    0x21f752a: mov    rdi,r14
    0x21f752d: call   1eec860 <GameCore::Definition::EmergencyScoreSource::SetIsSpreadReligion(bool)@plt>
    0x21f7532: mov    rax,r14
    0x21f7535: add    rsp,0x8
    0x21f7539: pop    rbx
    0x21f753a: pop    r14
    0x21f753c: ret
    0x21f753d: mov    rbx,rax
    0x21f7540: mov    rdi,r14
    0x21f7543: call   1e79f60 <operator delete(void*)@plt>
    0x21f7548: mov    rdi,rbx
    0x21f754b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f71c0";
}
// XP2 pending 0x21f7550
const char * GameCore::Definition::EmergencyScoreSourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f7550: lea    rax,[rip+0xc42edc]        # 2e3a433 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4813>
    0x21f7557: ret
    */
    throw "TODO: reconstruct 0x21f7550";
}
// XP2 pending 0x21f7560
const char * GameCore::Definition::EmergencyScoreSourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f7560: lea    rax,[rip+0xc42ef7]        # 2e3a45e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x483e>
    0x21f7567: ret
    */
    throw "TODO: reconstruct 0x21f7560";
}
#endif // XP2 scaffold

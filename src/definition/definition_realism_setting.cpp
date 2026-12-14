
#if 0 // XP2 scaffold
// GameCore::Definition::RealismSetting
// XP2 pending 0x2246270
GameCore::Definition::RealismSetting::RealismSetting() {
    /* XP2 assembly
    0x2246270: push   r15
    0x2246272: push   r14
    0x2246274: push   rbx
    0x2246275: mov    rbx,rdi
    0x2246278: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224627d: mov    rax,QWORD PTR [rip+0x18da664]        # 3b208e8 <vtable for GameCore::Definition::RealismSetting+0xf9940>
    0x2246284: add    rax,0x10
    0x2246288: mov    QWORD PTR [rbx],rax
    0x224628b: lea    r14,[rbx+0x28]
    0x224628f: mov    rdi,r14
    0x2246292: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246297: lea    rdi,[rbx+0x30]
    0x224629b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22462a0: pop    rbx
    0x22462a1: pop    r14
    0x22462a3: pop    r15
    0x22462a5: ret
    0x22462a6: mov    r15,rax
    0x22462a9: mov    rdi,r14
    0x22462ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22462b1: jmp    22462b6
    0x22462b3: mov    r15,rax
    0x22462b6: mov    rdi,rbx
    0x22462b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22462be: mov    rdi,r15
    0x22462c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2246270";
}
// XP2 pending 0x227f920
GameCore::Definition::RealismSetting::~RealismSetting() {
    /* XP2 assembly
    0x227f920: push   rbx
    0x227f921: mov    rbx,rdi
    0x227f924: mov    rax,QWORD PTR [rip+0x18a0fbd]        # 3b208e8 <vtable for GameCore::Definition::RealismSetting+0xf9940>
    0x227f92b: add    rax,0x10
    0x227f92f: mov    QWORD PTR [rbx],rax
    0x227f932: lea    rdi,[rbx+0x30]
    0x227f936: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f93b: lea    rdi,[rbx+0x28]
    0x227f93f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f944: mov    rdi,rbx
    0x227f947: pop    rbx
    0x227f948: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f920";
}
// XP2 pending 0x227f950
GameCore::Definition::RealismSetting::~RealismSetting() {
    /* XP2 assembly
    0x227f950: push   rbx
    0x227f951: mov    rbx,rdi
    0x227f954: call   1ed9400 <GameCore::Definition::RealismSetting::~RealismSetting()@plt>
    0x227f959: mov    rdi,rbx
    0x227f95c: pop    rbx
    0x227f95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f950";
}
// XP2 pending 0x22462d0
void GameCore::Definition::RealismSetting::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22462d0: mov    DWORD PTR [rdi+0x10],esi
    0x22462d3: ret
    */
    throw "TODO: reconstruct 0x22462d0";
}
// XP2 pending 0x22fb160
void GameCore::Definition::RealismSetting::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fb160: mov    DWORD PTR [rdi+0x14],esi
    0x22fb163: ret
    */
    throw "TODO: reconstruct 0x22fb160";
}
// XP2 pending 0x231dc60
const char * GameCore::Definition::RealismSetting::GetTypeName() const {
    /* XP2 assembly
    0x231dc60: add    rdi,0x30
    0x231dc64: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231dc60";
}
// XP2 pending 0x22462e0
void GameCore::Definition::RealismSetting::SetClimateChangePoints(int32 climateChangePoints) {
    /* XP2 assembly
    0x22462e0: mov    DWORD PTR [rdi+0x1c],esi
    0x22462e3: ret
    */
    throw "TODO: reconstruct 0x22462e0";
}
// XP2 pending 0x22462f0
void GameCore::Definition::RealismSetting::SetIsExtraRange(bool extraRange) {
    /* XP2 assembly
    0x22462f0: mov    al,BYTE PTR [rdi+0x38]
    0x22462f3: and    al,0xfe
    0x22462f5: or     al,sil
    0x22462f8: mov    BYTE PTR [rdi+0x38],al
    0x22462fb: ret
    */
    throw "TODO: reconstruct 0x22462f0";
}
// XP2 pending 0x295e100
const char * GameCore::Definition::RealismSetting::GetName() const {
    /* XP2 assembly
    0x295e100: add    rdi,0x28
    0x295e104: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295e100";
}
// XP2 pending 0x2209ef0
void GameCore::Definition::RealismSetting::SetName(const char * name) {
    /* XP2 assembly
    0x2209ef0: add    rdi,0x28
    0x2209ef4: test   rsi,rsi
    0x2209ef7: je     2209efe
    0x2209ef9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209efe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2209ef0";
}
// XP2 pending 0x2246300
void GameCore::Definition::RealismSetting::SetPercentVolcanoesActive(int32 percentVolcanoesActive) {
    /* XP2 assembly
    0x2246300: mov    DWORD PTR [rdi+0x20],esi
    0x2246303: ret
    */
    throw "TODO: reconstruct 0x2246300";
}
// XP2 pending 0x2209f10
void GameCore::Definition::RealismSetting::SetRealismSettingType(const char * realismSettingType) {
    /* XP2 assembly
    0x2209f10: push   r14
    0x2209f12: push   rbx
    0x2209f13: push   rax
    0x2209f14: mov    rbx,rsi
    0x2209f17: mov    r14,rdi
    0x2209f1a: lea    rdi,[r14+0x30]
    0x2209f1e: test   rbx,rbx
    0x2209f21: je     2209f35
    0x2209f23: mov    rsi,rbx
    0x2209f26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209f2b: mov    rdi,rbx
    0x2209f2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209f33: jmp    2209f3c
    0x2209f35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209f3a: xor    eax,eax
    0x2209f3c: mov    DWORD PTR [r14+0x18],eax
    0x2209f40: add    rsp,0x8
    0x2209f44: pop    rbx
    0x2209f45: pop    r14
    0x2209f47: ret
    */
    throw "TODO: reconstruct 0x2209f10";
}
// XP2 pending 0x231dc30
void GameCore::Definition::RealismSetting::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dc30: push   r14
    0x231dc32: push   rbx
    0x231dc33: push   rax
    0x231dc34: mov    r14,rsi
    0x231dc37: mov    rbx,rdi
    0x231dc3a: call   1e5dc00 <GameCore::Definition::RealismSetting::GetTypeName() const@plt>
    0x231dc3f: mov    rdi,rbx
    0x231dc42: mov    rsi,r14
    0x231dc45: mov    rdx,rax
    0x231dc48: add    rsp,0x8
    0x231dc4c: pop    rbx
    0x231dc4d: pop    r14
    0x231dc4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231dc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RealismSettingCollectionBuilder
// XP2 pending 0x2209f50
GameCore::Definition::RealismSetting * GameCore::Definition::RealismSettingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209f50: push   r14
    0x2209f52: push   rbx
    0x2209f53: push   rax
    0x2209f54: mov    rbx,rdi
    0x2209f57: mov    edi,0x40
    0x2209f5c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209f61: mov    r14,rax
    0x2209f64: xorps  xmm0,xmm0
    0x2209f67: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2209f6c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2209f71: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2209f76: movaps XMMWORD PTR [r14],xmm0
    0x2209f7a: mov    rdi,r14
    0x2209f7d: call   1eb80c0 <GameCore::Definition::RealismSetting::RealismSetting()@plt>
    0x2209f82: mov    rax,QWORD PTR [rbx]
    0x2209f85: xor    esi,esi
    0x2209f87: mov    rdi,rbx
    0x2209f8a: call   QWORD PTR [rax+0xf8]
    0x2209f90: mov    rdi,r14
    0x2209f93: mov    esi,eax
    0x2209f95: call   1f72230 <GameCore::Definition::RealismSetting::SetDatabaseRowId(int)@plt>
    0x2209f9a: mov    rax,QWORD PTR [rbx]
    0x2209f9d: mov    esi,0x1
    0x2209fa2: mov    rdi,rbx
    0x2209fa5: call   QWORD PTR [rax+0xf8]
    0x2209fab: mov    rdi,r14
    0x2209fae: mov    esi,eax
    0x2209fb0: call   1e7b390 <GameCore::Definition::RealismSetting::SetClimateChangePoints(int)@plt>
    0x2209fb5: mov    rax,QWORD PTR [rbx]
    0x2209fb8: mov    esi,0x2
    0x2209fbd: mov    rdi,rbx
    0x2209fc0: call   QWORD PTR [rax+0xf0]
    0x2209fc6: movzx  esi,al
    0x2209fc9: mov    rdi,r14
    0x2209fcc: call   1e42170 <GameCore::Definition::RealismSetting::SetIsExtraRange(bool)@plt>
    0x2209fd1: mov    rax,QWORD PTR [rbx]
    0x2209fd4: mov    esi,0x3
    0x2209fd9: mov    rdi,rbx
    0x2209fdc: call   QWORD PTR [rax+0xe8]
    0x2209fe2: mov    rdi,r14
    0x2209fe5: mov    rsi,rax
    0x2209fe8: call   1f72240 <GameCore::Definition::RealismSetting::SetName(char const*)@plt>
    0x2209fed: mov    rax,QWORD PTR [rbx]
    0x2209ff0: mov    esi,0x4
    0x2209ff5: mov    rdi,rbx
    0x2209ff8: call   QWORD PTR [rax+0xf8]
    0x2209ffe: mov    rdi,r14
    0x220a001: mov    esi,eax
    0x220a003: call   1f789d0 <GameCore::Definition::RealismSetting::SetPercentVolcanoesActive(int)@plt>
    0x220a008: mov    rax,QWORD PTR [rbx]
    0x220a00b: mov    esi,0x5
    0x220a010: mov    rdi,rbx
    0x220a013: call   QWORD PTR [rax+0xe8]
    0x220a019: mov    rdi,r14
    0x220a01c: mov    rsi,rax
    0x220a01f: call   1fb6120 <GameCore::Definition::RealismSetting::SetRealismSettingType(char const*)@plt>
    0x220a024: mov    rax,r14
    0x220a027: add    rsp,0x8
    0x220a02b: pop    rbx
    0x220a02c: pop    r14
    0x220a02e: ret
    0x220a02f: mov    rbx,rax
    0x220a032: mov    rdi,r14
    0x220a035: call   1e79f60 <operator delete(void*)@plt>
    0x220a03a: mov    rdi,rbx
    0x220a03d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209f50";
}
// XP2 pending 0x220a050
const char * GameCore::Definition::RealismSettingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x220a050: lea    rax,[rip+0xc364d6]        # 2e4052d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa90d>
    0x220a057: ret
    */
    throw "TODO: reconstruct 0x220a050";
}
// XP2 pending 0x220a060
const char * GameCore::Definition::RealismSettingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x220a060: lea    rax,[rip+0xc364eb]        # 2e40552 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa932>
    0x220a067: ret
    */
    throw "TODO: reconstruct 0x220a060";
}
#endif // XP2 scaffold

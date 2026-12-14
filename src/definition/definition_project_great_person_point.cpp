
#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPoint
// XP2 pending 0x2243250
GameCore::Definition::Project_GreatPersonPoint::Project_GreatPersonPoint() {
    /* XP2 assembly
    0x2243250: push   r15
    0x2243252: push   r14
    0x2243254: push   r12
    0x2243256: push   rbx
    0x2243257: push   rax
    0x2243258: mov    rbx,rdi
    0x224325b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243260: mov    rax,QWORD PTR [rip+0x18d5ba9]        # 3b18e10 <vtable for GameCore::Definition::Project_GreatPersonPoint+0xf2568>
    0x2243267: add    rax,0x10
    0x224326b: mov    QWORD PTR [rbx],rax
    0x224326e: lea    r14,[rbx+0x28]
    0x2243272: mov    rdi,r14
    0x2243275: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224327a: lea    r12,[rbx+0x30]
    0x224327e: mov    rdi,r12
    0x2243281: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2243286: lea    rdi,[rbx+0x38]
    0x224328a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224328f: add    rsp,0x8
    0x2243293: pop    rbx
    0x2243294: pop    r12
    0x2243296: pop    r14
    0x2243298: pop    r15
    0x224329a: ret
    0x224329b: mov    r15,rax
    0x224329e: mov    rdi,r12
    0x22432a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22432a6: jmp    22432ab
    0x22432a8: mov    r15,rax
    0x22432ab: mov    rdi,r14
    0x22432ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22432b3: jmp    22432b8
    0x22432b5: mov    r15,rax
    0x22432b8: mov    rdi,rbx
    0x22432bb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22432c0: mov    rdi,r15
    0x22432c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243250";
}
// XP2 pending 0x227ecf0
GameCore::Definition::Project_GreatPersonPoint::~Project_GreatPersonPoint() {
    /* XP2 assembly
    0x227ecf0: push   rbx
    0x227ecf1: mov    rbx,rdi
    0x227ecf4: mov    rax,QWORD PTR [rip+0x189a115]        # 3b18e10 <vtable for GameCore::Definition::Project_GreatPersonPoint+0xf2568>
    0x227ecfb: add    rax,0x10
    0x227ecff: mov    QWORD PTR [rbx],rax
    0x227ed02: lea    rdi,[rbx+0x38]
    0x227ed06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed0b: lea    rdi,[rbx+0x30]
    0x227ed0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed14: lea    rdi,[rbx+0x28]
    0x227ed18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed1d: mov    rdi,rbx
    0x227ed20: pop    rbx
    0x227ed21: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ecf0";
}
// XP2 pending 0x227ed30
GameCore::Definition::Project_GreatPersonPoint::~Project_GreatPersonPoint() {
    /* XP2 assembly
    0x227ed30: push   rbx
    0x227ed31: mov    rbx,rdi
    0x227ed34: call   1f473e0 <GameCore::Definition::Project_GreatPersonPoint::~Project_GreatPersonPoint()@plt>
    0x227ed39: mov    rdi,rbx
    0x227ed3c: pop    rbx
    0x227ed3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ed30";
}
// XP2 pending 0x229b020
int32 GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b020: mov    eax,DWORD PTR [rdi+0x10]
    0x229b023: ret
    */
    throw "TODO: reconstruct 0x229b020";
}
// XP2 pending 0x22432d0
void GameCore::Definition::Project_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22432d0: mov    DWORD PTR [rdi+0x10],esi
    0x22432d3: ret
    */
    throw "TODO: reconstruct 0x22432d0";
}
// XP2 pending 0x22f1c40
void GameCore::Definition::Project_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f1c40: mov    DWORD PTR [rdi+0x14],esi
    0x22f1c43: ret
    */
    throw "TODO: reconstruct 0x22f1c40";
}
// XP2 pending 0x22069a0
void GameCore::Definition::Project_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x22069a0: add    rdi,0x28
    0x22069a4: test   rsi,rsi
    0x22069a7: je     22069ae
    0x22069a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22069ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22069a0";
}
// XP2 pending 0x22069c0
void GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionModel(const char * pointProgressionModel) {
    /* XP2 assembly
    0x22069c0: push   r14
    0x22069c2: push   rbx
    0x22069c3: push   rax
    0x22069c4: mov    rbx,rsi
    0x22069c7: mov    r14,rdi
    0x22069ca: lea    rdi,[r14+0x30]
    0x22069ce: test   rbx,rbx
    0x22069d1: je     22069e5
    0x22069d3: mov    rsi,rbx
    0x22069d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22069db: mov    rdi,rbx
    0x22069de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22069e3: jmp    22069ec
    0x22069e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22069ea: xor    eax,eax
    0x22069ec: mov    DWORD PTR [r14+0x18],eax
    0x22069f0: add    rsp,0x8
    0x22069f4: pop    rbx
    0x22069f5: pop    r14
    0x22069f7: ret
    */
    throw "TODO: reconstruct 0x22069c0";
}
// XP2 pending 0x22432e0
void GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionParam1(int32 pointProgressionParam1) {
    /* XP2 assembly
    0x22432e0: mov    DWORD PTR [rdi+0x1c],esi
    0x22432e3: ret
    */
    throw "TODO: reconstruct 0x22432e0";
}
// XP2 pending 0x22432f0
void GameCore::Definition::Project_GreatPersonPoint::SetPoints(int32 points) {
    /* XP2 assembly
    0x22432f0: mov    DWORD PTR [rdi+0x20],esi
    0x22432f3: ret
    */
    throw "TODO: reconstruct 0x22432f0";
}
// XP2 pending 0x2206a00
void GameCore::Definition::Project_GreatPersonPoint::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206a00: add    rdi,0x38
    0x2206a04: test   rsi,rsi
    0x2206a07: je     2206a0e
    0x2206a09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206a0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2206a00";
}
// XP2 pending 0x229b920
void GameCore::Definition::Project_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x229b920: mov    QWORD PTR [rdi+0x40],rsi
    0x229b924: ret
    */
    throw "TODO: reconstruct 0x229b920";
}
// XP2 pending 0x229b950
void GameCore::Definition::Project_GreatPersonPoint::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b950: mov    QWORD PTR [rdi+0x48],rsi
    0x229b954: ret
    */
    throw "TODO: reconstruct 0x229b950";
}
// XP2 pending 0x231d5a0
void GameCore::Definition::Project_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d5a0: ret
    */
    throw "TODO: reconstruct 0x231d5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPointCollectionBuilder
// XP2 pending 0x2206a20
GameCore::Definition::Project_GreatPersonPoint * GameCore::Definition::Project_GreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206a20: push   r14
    0x2206a22: push   rbx
    0x2206a23: push   rax
    0x2206a24: mov    r14,rdi
    0x2206a27: mov    edi,0x50
    0x2206a2c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206a31: mov    rbx,rax
    0x2206a34: xorps  xmm0,xmm0
    0x2206a37: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2206a3b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2206a3f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2206a43: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206a47: movaps XMMWORD PTR [rbx],xmm0
    0x2206a4a: mov    rdi,rbx
    0x2206a4d: call   1fb58b0 <GameCore::Definition::Project_GreatPersonPoint::Project_GreatPersonPoint()@plt>
    0x2206a52: mov    rax,QWORD PTR [r14]
    0x2206a55: xor    esi,esi
    0x2206a57: mov    rdi,r14
    0x2206a5a: call   QWORD PTR [rax+0xf8]
    0x2206a60: mov    rdi,rbx
    0x2206a63: mov    esi,eax
    0x2206a65: call   1f99bf0 <GameCore::Definition::Project_GreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x2206a6a: mov    rax,QWORD PTR [r14]
    0x2206a6d: mov    esi,0x1
    0x2206a72: mov    rdi,r14
    0x2206a75: call   QWORD PTR [rax+0xe8]
    0x2206a7b: mov    rdi,rbx
    0x2206a7e: mov    rsi,rax
    0x2206a81: call   1ef3f80 <GameCore::Definition::Project_GreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x2206a86: mov    rax,QWORD PTR [r14]
    0x2206a89: mov    esi,0x2
    0x2206a8e: mov    rdi,r14
    0x2206a91: call   QWORD PTR [rax+0xe8]
    0x2206a97: mov    rdi,rbx
    0x2206a9a: mov    rsi,rax
    0x2206a9d: call   1ef0e50 <GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionModel(char const*)@plt>
    0x2206aa2: mov    rax,QWORD PTR [r14]
    0x2206aa5: mov    esi,0x3
    0x2206aaa: mov    rdi,r14
    0x2206aad: call   QWORD PTR [rax+0xf8]
    0x2206ab3: mov    rdi,rbx
    0x2206ab6: mov    esi,eax
    0x2206ab8: call   1eb42c0 <GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionParam1(int)@plt>
    0x2206abd: mov    rax,QWORD PTR [r14]
    0x2206ac0: mov    esi,0x4
    0x2206ac5: mov    rdi,r14
    0x2206ac8: call   QWORD PTR [rax+0xf8]
    0x2206ace: mov    rdi,rbx
    0x2206ad1: mov    esi,eax
    0x2206ad3: call   1ed54d0 <GameCore::Definition::Project_GreatPersonPoint::SetPoints(int)@plt>
    0x2206ad8: mov    rax,QWORD PTR [r14]
    0x2206adb: mov    esi,0x5
    0x2206ae0: mov    rdi,r14
    0x2206ae3: call   QWORD PTR [rax+0xe8]
    0x2206ae9: mov    rdi,rbx
    0x2206aec: mov    rsi,rax
    0x2206aef: call   1f2dc10 <GameCore::Definition::Project_GreatPersonPoint::SetProjectType(char const*)@plt>
    0x2206af4: mov    rax,rbx
    0x2206af7: add    rsp,0x8
    0x2206afb: pop    rbx
    0x2206afc: pop    r14
    0x2206afe: ret
    0x2206aff: mov    r14,rax
    0x2206b02: mov    rdi,rbx
    0x2206b05: call   1e79f60 <operator delete(void*)@plt>
    0x2206b0a: mov    rdi,r14
    0x2206b0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206a20";
}
// XP2 pending 0x2206b20
const char * GameCore::Definition::Project_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206b20: lea    rax,[rip+0xc38875]        # 2e3f39c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x977c>
    0x2206b27: ret
    */
    throw "TODO: reconstruct 0x2206b20";
}
// XP2 pending 0x2206b30
const char * GameCore::Definition::Project_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206b30: lea    rax,[rip+0xc38894]        # 2e3f3cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x97ab>
    0x2206b37: ret
    */
    throw "TODO: reconstruct 0x2206b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x229b8e0
const char * GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b8e0: lea    rax,[rip+0xbb7590]        # 2e52e77 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d257>
    0x229b8e7: ret
    */
    throw "TODO: reconstruct 0x229b8e0";
}
// XP2 pending 0x229b910
void GameCore::Definition::Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x229b910: jmp    1e47740 <GameCore::Definition::Project_GreatPersonPoint::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x229b910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder
// XP2 pending 0x229b930
const char * GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b930: lea    rax,[rip+0xbb75ff]        # 2e52f36 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d316>
    0x229b937: ret
    */
    throw "TODO: reconstruct 0x229b930";
}
// XP2 pending 0x229b940
void GameCore::Definition::Project_GreatPersonPointProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * project_GreatPersonPoint, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b940: jmp    1ef2400 <GameCore::Definition::Project_GreatPersonPoint::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    throw "TODO: reconstruct 0x229b940";
}
#endif // XP2 scaffold

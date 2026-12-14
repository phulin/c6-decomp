
#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType
// XP2 pending 0x2235a70
GameCore::Definition::GoodyHutSubType::GoodyHutSubType() {
    /* XP2 assembly
    0x2235a70: push   r15
    0x2235a72: push   r14
    0x2235a74: push   r13
    0x2235a76: push   r12
    0x2235a78: push   rbx
    0x2235a79: mov    rbx,rdi
    0x2235a7c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235a81: mov    rax,QWORD PTR [rip+0x18d22a0]        # 3b07d28 <vtable for GameCore::Definition::GoodyHutSubType+0xe2bc0>
    0x2235a88: add    rax,0x10
    0x2235a8c: mov    QWORD PTR [rbx],rax
    0x2235a8f: lea    r14,[rbx+0x28]
    0x2235a93: mov    rdi,r14
    0x2235a96: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235a9b: lea    r15,[rbx+0x30]
    0x2235a9f: mov    rdi,r15
    0x2235aa2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235aa7: lea    r13,[rbx+0x38]
    0x2235aab: mov    rdi,r13
    0x2235aae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235ab3: lea    rdi,[rbx+0x40]
    0x2235ab7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235abc: pop    rbx
    0x2235abd: pop    r12
    0x2235abf: pop    r13
    0x2235ac1: pop    r14
    0x2235ac3: pop    r15
    0x2235ac5: ret
    0x2235ac6: mov    r12,rax
    0x2235ac9: mov    rdi,r13
    0x2235acc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235ad1: jmp    2235ad6
    0x2235ad3: mov    r12,rax
    0x2235ad6: mov    rdi,r15
    0x2235ad9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235ade: jmp    2235ae3
    0x2235ae0: mov    r12,rax
    0x2235ae3: mov    rdi,r14
    0x2235ae6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235aeb: jmp    2235af0
    0x2235aed: mov    r12,rax
    0x2235af0: mov    rdi,rbx
    0x2235af3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235af8: mov    rdi,r12
    0x2235afb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235a70";
}
// XP2 pending 0x227c3b0
GameCore::Definition::GoodyHutSubType::~GoodyHutSubType() {
    /* XP2 assembly
    0x227c3b0: push   rbx
    0x227c3b1: mov    rbx,rdi
    0x227c3b4: mov    rax,QWORD PTR [rip+0x188b96d]        # 3b07d28 <vtable for GameCore::Definition::GoodyHutSubType+0xe2bc0>
    0x227c3bb: add    rax,0x10
    0x227c3bf: mov    QWORD PTR [rbx],rax
    0x227c3c2: lea    rdi,[rbx+0x40]
    0x227c3c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c3cb: lea    rdi,[rbx+0x38]
    0x227c3cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3d4: lea    rdi,[rbx+0x30]
    0x227c3d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3dd: lea    rdi,[rbx+0x28]
    0x227c3e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3e6: mov    rdi,rbx
    0x227c3e9: pop    rbx
    0x227c3ea: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c3b0";
}
// XP2 pending 0x227c3f0
GameCore::Definition::GoodyHutSubType::~GoodyHutSubType() {
    /* XP2 assembly
    0x227c3f0: push   rbx
    0x227c3f1: mov    rbx,rdi
    0x227c3f4: call   1e48180 <GameCore::Definition::GoodyHutSubType::~GoodyHutSubType()@plt>
    0x227c3f9: mov    rdi,rbx
    0x227c3fc: pop    rbx
    0x227c3fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c3f0";
}
// XP2 pending 0x22946c0
int32 GameCore::Definition::GoodyHutSubType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22946c0: mov    eax,DWORD PTR [rdi+0x10]
    0x22946c3: ret
    */
    throw "TODO: reconstruct 0x22946c0";
}
// XP2 pending 0x2235b00
void GameCore::Definition::GoodyHutSubType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235b00: mov    DWORD PTR [rdi+0x10],esi
    0x2235b03: ret
    */
    throw "TODO: reconstruct 0x2235b00";
}
// XP2 pending 0x22cfc40
void GameCore::Definition::GoodyHutSubType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cfc40: mov    DWORD PTR [rdi+0x14],esi
    0x22cfc43: ret
    */
    throw "TODO: reconstruct 0x22cfc40";
}
// XP2 pending 0x231c230
const char * GameCore::Definition::GoodyHutSubType::GetTypeName() const {
    /* XP2 assembly
    0x231c230: add    rdi,0x38
    0x231c234: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c230";
}
// XP2 pending 0x2b07dd0
const char * GameCore::Definition::GoodyHutSubType::GetDescription() const {
    /* XP2 assembly
    0x2b07dd0: push   rbx
    0x2b07dd1: mov    rbx,rdi
    0x2b07dd4: add    rbx,0x40
    0x2b07dd8: mov    rdi,rbx
    0x2b07ddb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2b07de0: test   al,al
    0x2b07de2: je     2b07df5
    0x2b07de4: mov    rdi,rbx
    0x2b07de7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2b07dec: mov    rdi,rax
    0x2b07def: pop    rbx
    0x2b07df0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b07df5: xor    eax,eax
    0x2b07df7: pop    rbx
    0x2b07df8: ret
    */
    throw "TODO: reconstruct 0x2b07dd0";
}
// XP2 pending 0x21fa260
void GameCore::Definition::GoodyHutSubType::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fa260: push   r14
    0x21fa262: push   rbx
    0x21fa263: push   rax
    0x21fa264: mov    rbx,rdi
    0x21fa267: test   rsi,rsi
    0x21fa26a: je     21fa296
    0x21fa26c: mov    r14,rsp
    0x21fa26f: mov    rdi,r14
    0x21fa272: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fa277: add    rbx,0x40
    0x21fa27b: mov    rdi,rbx
    0x21fa27e: mov    rsi,r14
    0x21fa281: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fa286: mov    rdi,rsp
    0x21fa289: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa28e: add    rsp,0x8
    0x21fa292: pop    rbx
    0x21fa293: pop    r14
    0x21fa295: ret
    0x21fa296: add    rbx,0x40
    0x21fa29a: mov    rdi,rbx
    0x21fa29d: add    rsp,0x8
    0x21fa2a1: pop    rbx
    0x21fa2a2: pop    r14
    0x21fa2a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fa2a9: mov    rbx,rax
    0x21fa2ac: mov    rdi,rsp
    0x21fa2af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa2b4: mov    rdi,rbx
    0x21fa2b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa260";
}
// XP2 pending 0x2235b10
void GameCore::Definition::GoodyHutSubType::SetIsExperience(bool experience) {
    /* XP2 assembly
    0x2235b10: mov    al,BYTE PTR [rdi+0x50]
    0x2235b13: and    al,0xfe
    0x2235b15: or     al,sil
    0x2235b18: mov    BYTE PTR [rdi+0x50],al
    0x2235b1b: ret
    */
    throw "TODO: reconstruct 0x2235b10";
}
// XP2 pending 0x21fa2c0
void GameCore::Definition::GoodyHutSubType::SetGoodyHut(const char * goodyHut) {
    /* XP2 assembly
    0x21fa2c0: add    rdi,0x28
    0x21fa2c4: test   rsi,rsi
    0x21fa2c7: je     21fa2ce
    0x21fa2c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa2ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fa2c0";
}
// XP2 pending 0x2235b20
void GameCore::Definition::GoodyHutSubType::SetHeal(int32 heal) {
    /* XP2 assembly
    0x2235b20: mov    DWORD PTR [rdi+0x1c],esi
    0x2235b23: ret
    */
    throw "TODO: reconstruct 0x2235b20";
}
// XP2 pending 0x2235b30
void GameCore::Definition::GoodyHutSubType::SetIsMinOneCity(bool minOneCity) {
    /* XP2 assembly
    0x2235b30: mov    al,BYTE PTR [rdi+0x50]
    0x2235b33: add    sil,sil
    0x2235b36: and    al,0xfd
    0x2235b38: or     al,sil
    0x2235b3b: mov    BYTE PTR [rdi+0x50],al
    0x2235b3e: ret
    */
    throw "TODO: reconstruct 0x2235b30";
}
// XP2 pending 0x21fa2e0
void GameCore::Definition::GoodyHutSubType::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21fa2e0: add    rdi,0x30
    0x21fa2e4: test   rsi,rsi
    0x21fa2e7: je     21fa2ee
    0x21fa2e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa2ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fa2e0";
}
// XP2 pending 0x2235b40
void GameCore::Definition::GoodyHutSubType::SetIsRelic(bool relic) {
    /* XP2 assembly
    0x2235b40: mov    al,BYTE PTR [rdi+0x50]
    0x2235b43: shl    sil,0x2
    0x2235b47: and    al,0xfb
    0x2235b49: or     al,sil
    0x2235b4c: mov    BYTE PTR [rdi+0x50],al
    0x2235b4f: ret
    */
    throw "TODO: reconstruct 0x2235b40";
}
// XP2 pending 0x2235b50
void GameCore::Definition::GoodyHutSubType::SetIsRequiresUnit(bool requiresUnit) {
    /* XP2 assembly
    0x2235b50: mov    al,BYTE PTR [rdi+0x50]
    0x2235b53: shl    sil,0x3
    0x2235b57: and    al,0xf7
    0x2235b59: or     al,sil
    0x2235b5c: mov    BYTE PTR [rdi+0x50],al
    0x2235b5f: ret
    */
    throw "TODO: reconstruct 0x2235b50";
}
// XP2 pending 0x21fa300
void GameCore::Definition::GoodyHutSubType::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    /* XP2 assembly
    0x21fa300: push   r14
    0x21fa302: push   rbx
    0x21fa303: push   rax
    0x21fa304: mov    rbx,rsi
    0x21fa307: mov    r14,rdi
    0x21fa30a: lea    rdi,[r14+0x38]
    0x21fa30e: test   rbx,rbx
    0x21fa311: je     21fa325
    0x21fa313: mov    rsi,rbx
    0x21fa316: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa31b: mov    rdi,rbx
    0x21fa31e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa323: jmp    21fa32c
    0x21fa325: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fa32a: xor    eax,eax
    0x21fa32c: mov    DWORD PTR [r14+0x18],eax
    0x21fa330: add    rsp,0x8
    0x21fa334: pop    rbx
    0x21fa335: pop    r14
    0x21fa337: ret
    */
    throw "TODO: reconstruct 0x21fa300";
}
// XP2 pending 0x2235b60
void GameCore::Definition::GoodyHutSubType::SetIsTrader(bool trader) {
    /* XP2 assembly
    0x2235b60: mov    al,BYTE PTR [rdi+0x50]
    0x2235b63: shl    sil,0x4
    0x2235b67: and    al,0xef
    0x2235b69: or     al,sil
    0x2235b6c: mov    BYTE PTR [rdi+0x50],al
    0x2235b6f: ret
    */
    throw "TODO: reconstruct 0x2235b60";
}
// XP2 pending 0x2235b70
void GameCore::Definition::GoodyHutSubType::SetTurn(int32 turn) {
    /* XP2 assembly
    0x2235b70: mov    DWORD PTR [rdi+0x20],esi
    0x2235b73: ret
    */
    throw "TODO: reconstruct 0x2235b70";
}
// XP2 pending 0x2235b80
void GameCore::Definition::GoodyHutSubType::SetIsUpgradeUnit(bool upgradeUnit) {
    /* XP2 assembly
    0x2235b80: mov    al,BYTE PTR [rdi+0x50]
    0x2235b83: shl    sil,0x5
    0x2235b87: and    al,0xdf
    0x2235b89: or     al,sil
    0x2235b8c: mov    BYTE PTR [rdi+0x50],al
    0x2235b8f: ret
    */
    throw "TODO: reconstruct 0x2235b80";
}
// XP2 pending 0x2235b90
void GameCore::Definition::GoodyHutSubType::SetWeight(int32 weight) {
    /* XP2 assembly
    0x2235b90: mov    DWORD PTR [rdi+0x24],esi
    0x2235b93: ret
    */
    throw "TODO: reconstruct 0x2235b90";
}
// XP2 pending 0x231c200
void GameCore::Definition::GoodyHutSubType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c200: push   r14
    0x231c202: push   rbx
    0x231c203: push   rax
    0x231c204: mov    r14,rsi
    0x231c207: mov    rbx,rdi
    0x231c20a: call   1fb27a0 <GameCore::Definition::GoodyHutSubType::GetTypeName() const@plt>
    0x231c20f: mov    rdi,rbx
    0x231c212: mov    rsi,r14
    0x231c215: mov    rdx,rax
    0x231c218: add    rsp,0x8
    0x231c21c: pop    rbx
    0x231c21d: pop    r14
    0x231c21f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubTypeCollectionBuilder
// XP2 pending 0x21fa340
GameCore::Definition::GoodyHutSubType * GameCore::Definition::GoodyHutSubTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa340: push   r14
    0x21fa342: push   rbx
    0x21fa343: push   rax
    0x21fa344: mov    rbx,rdi
    0x21fa347: mov    edi,0x58
    0x21fa34c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa351: mov    r14,rax
    0x21fa354: xorps  xmm0,xmm0
    0x21fa357: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fa35c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fa361: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fa366: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fa36b: movaps XMMWORD PTR [r14],xmm0
    0x21fa36f: mov    QWORD PTR [r14+0x50],0x0
    0x21fa377: mov    rdi,r14
    0x21fa37a: call   1ea1f40 <GameCore::Definition::GoodyHutSubType::GoodyHutSubType()@plt>
    0x21fa37f: mov    rax,QWORD PTR [rbx]
    0x21fa382: xor    esi,esi
    0x21fa384: mov    rdi,rbx
    0x21fa387: call   QWORD PTR [rax+0xf8]
    0x21fa38d: mov    rdi,r14
    0x21fa390: mov    esi,eax
    0x21fa392: call   1f6edc0 <GameCore::Definition::GoodyHutSubType::SetDatabaseRowId(int)@plt>
    0x21fa397: mov    rax,QWORD PTR [rbx]
    0x21fa39a: mov    esi,0x1
    0x21fa39f: mov    rdi,rbx
    0x21fa3a2: call   QWORD PTR [rax+0xd0]
    0x21fa3a8: cmp    eax,0x5
    0x21fa3ab: jne    21fa3b4
    0x21fa3ad: xor    esi,esi
    0x21fa3af: mov    rdi,r14
    0x21fa3b2: jmp    21fa3cb
    0x21fa3b4: mov    rax,QWORD PTR [rbx]
    0x21fa3b7: mov    esi,0x1
    0x21fa3bc: mov    rdi,rbx
    0x21fa3bf: call   QWORD PTR [rax+0xe8]
    0x21fa3c5: mov    rdi,r14
    0x21fa3c8: mov    rsi,rax
    0x21fa3cb: call   1e9cd00 <GameCore::Definition::GoodyHutSubType::SetDescription(char const*)@plt>
    0x21fa3d0: mov    rax,QWORD PTR [rbx]
    0x21fa3d3: mov    esi,0x2
    0x21fa3d8: mov    rdi,rbx
    0x21fa3db: call   QWORD PTR [rax+0xf0]
    0x21fa3e1: movzx  esi,al
    0x21fa3e4: mov    rdi,r14
    0x21fa3e7: call   1f3a260 <GameCore::Definition::GoodyHutSubType::SetIsExperience(bool)@plt>
    0x21fa3ec: mov    rax,QWORD PTR [rbx]
    0x21fa3ef: mov    esi,0x3
    0x21fa3f4: mov    rdi,rbx
    0x21fa3f7: call   QWORD PTR [rax+0xe8]
    0x21fa3fd: mov    rdi,r14
    0x21fa400: mov    rsi,rax
    0x21fa403: call   1fb1320 <GameCore::Definition::GoodyHutSubType::SetGoodyHut(char const*)@plt>
    0x21fa408: mov    rax,QWORD PTR [rbx]
    0x21fa40b: mov    esi,0x4
    0x21fa410: mov    rdi,rbx
    0x21fa413: call   QWORD PTR [rax+0xf8]
    0x21fa419: mov    rdi,r14
    0x21fa41c: mov    esi,eax
    0x21fa41e: call   1f76e10 <GameCore::Definition::GoodyHutSubType::SetHeal(int)@plt>
    0x21fa423: mov    rax,QWORD PTR [rbx]
    0x21fa426: mov    esi,0x5
    0x21fa42b: mov    rdi,rbx
    0x21fa42e: call   QWORD PTR [rax+0xf0]
    0x21fa434: movzx  esi,al
    0x21fa437: mov    rdi,r14
    0x21fa43a: call   1fa7280 <GameCore::Definition::GoodyHutSubType::SetIsMinOneCity(bool)@plt>
    0x21fa43f: mov    rax,QWORD PTR [rbx]
    0x21fa442: mov    esi,0x6
    0x21fa447: mov    rdi,rbx
    0x21fa44a: call   QWORD PTR [rax+0xe8]
    0x21fa450: mov    rdi,r14
    0x21fa453: mov    rsi,rax
    0x21fa456: call   1ee2d40 <GameCore::Definition::GoodyHutSubType::SetModifierID(char const*)@plt>
    0x21fa45b: mov    rax,QWORD PTR [rbx]
    0x21fa45e: mov    esi,0x7
    0x21fa463: mov    rdi,rbx
    0x21fa466: call   QWORD PTR [rax+0xf0]
    0x21fa46c: movzx  esi,al
    0x21fa46f: mov    rdi,r14
    0x21fa472: call   1ebe0a0 <GameCore::Definition::GoodyHutSubType::SetIsRelic(bool)@plt>
    0x21fa477: mov    rax,QWORD PTR [rbx]
    0x21fa47a: mov    esi,0x8
    0x21fa47f: mov    rdi,rbx
    0x21fa482: call   QWORD PTR [rax+0xf0]
    0x21fa488: movzx  esi,al
    0x21fa48b: mov    rdi,r14
    0x21fa48e: call   1f46590 <GameCore::Definition::GoodyHutSubType::SetIsRequiresUnit(bool)@plt>
    0x21fa493: mov    rax,QWORD PTR [rbx]
    0x21fa496: mov    esi,0x9
    0x21fa49b: mov    rdi,rbx
    0x21fa49e: call   QWORD PTR [rax+0xe8]
    0x21fa4a4: mov    rdi,r14
    0x21fa4a7: mov    rsi,rax
    0x21fa4aa: call   1f2a430 <GameCore::Definition::GoodyHutSubType::SetSubTypeGoodyHut(char const*)@plt>
    0x21fa4af: mov    rax,QWORD PTR [rbx]
    0x21fa4b2: mov    esi,0xa
    0x21fa4b7: mov    rdi,rbx
    0x21fa4ba: call   QWORD PTR [rax+0xf0]
    0x21fa4c0: movzx  esi,al
    0x21fa4c3: mov    rdi,r14
    0x21fa4c6: call   1e93d90 <GameCore::Definition::GoodyHutSubType::SetIsTrader(bool)@plt>
    0x21fa4cb: mov    rax,QWORD PTR [rbx]
    0x21fa4ce: mov    esi,0xb
    0x21fa4d3: mov    rdi,rbx
    0x21fa4d6: call   QWORD PTR [rax+0xf8]
    0x21fa4dc: mov    rdi,r14
    0x21fa4df: mov    esi,eax
    0x21fa4e1: call   1ec9e10 <GameCore::Definition::GoodyHutSubType::SetTurn(int)@plt>
    0x21fa4e6: mov    rax,QWORD PTR [rbx]
    0x21fa4e9: mov    esi,0xc
    0x21fa4ee: mov    rdi,rbx
    0x21fa4f1: call   QWORD PTR [rax+0xf0]
    0x21fa4f7: movzx  esi,al
    0x21fa4fa: mov    rdi,r14
    0x21fa4fd: call   1f31b30 <GameCore::Definition::GoodyHutSubType::SetIsUpgradeUnit(bool)@plt>
    0x21fa502: mov    rax,QWORD PTR [rbx]
    0x21fa505: mov    esi,0xd
    0x21fa50a: mov    rdi,rbx
    0x21fa50d: call   QWORD PTR [rax+0xf8]
    0x21fa513: mov    rdi,r14
    0x21fa516: mov    esi,eax
    0x21fa518: call   1f98ec0 <GameCore::Definition::GoodyHutSubType::SetWeight(int)@plt>
    0x21fa51d: mov    rax,r14
    0x21fa520: add    rsp,0x8
    0x21fa524: pop    rbx
    0x21fa525: pop    r14
    0x21fa527: ret
    0x21fa528: mov    rbx,rax
    0x21fa52b: mov    rdi,r14
    0x21fa52e: call   1e79f60 <operator delete(void*)@plt>
    0x21fa533: mov    rdi,rbx
    0x21fa536: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa340";
}
// XP2 pending 0x21fa540
const char * GameCore::Definition::GoodyHutSubTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa540: lea    rax,[rip+0xc40f23]        # 2e3b46a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x584a>
    0x21fa547: ret
    */
    throw "TODO: reconstruct 0x21fa540";
}
// XP2 pending 0x21fa550
const char * GameCore::Definition::GoodyHutSubTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa550: lea    rax,[rip+0xc40f39]        # 2e3b490 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5870>
    0x21fa557: ret
    */
    throw "TODO: reconstruct 0x21fa550";
}
#endif // XP2 scaffold

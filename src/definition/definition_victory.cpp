
#if 0 // XP2 scaffold
// GameCore::Definition::Victory
// XP2 pending 0x2277620
GameCore::Definition::Victory::Victory() {
    /* XP2 assembly
    0x2277620: push   rbp
    0x2277621: push   r15
    0x2277623: push   r14
    0x2277625: push   r13
    0x2277627: push   r12
    0x2277629: push   rbx
    0x227762a: push   rax
    0x227762b: mov    rbx,rdi
    0x227762e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2277633: mov    rax,QWORD PTR [rip+0x18a05be]        # 3b17bf8 <vtable for GameCore::Definition::Victory+0xef910>
    0x227763a: add    rax,0x10
    0x227763e: mov    QWORD PTR [rbx],rax
    0x2277641: lea    r14,[rbx+0x20]
    0x2277645: mov    rdi,r14
    0x2277648: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227764d: lea    r15,[rbx+0x28]
    0x2277651: mov    rdi,r15
    0x2277654: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277659: lea    r12,[rbx+0x30]
    0x227765d: mov    rdi,r12
    0x2277660: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277665: lea    rbp,[rbx+0x38]
    0x2277669: mov    rdi,rbp
    0x227766c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277671: lea    r13,[rbx+0x40]
    0x2277675: mov    rdi,r13
    0x2277678: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227767d: lea    rdi,[rbx+0x50]
    0x2277681: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277686: add    rbx,0x61
    0x227768a: mov    rdi,rbx
    0x227768d: add    rsp,0x8
    0x2277691: pop    rbx
    0x2277692: pop    r12
    0x2277694: pop    r13
    0x2277696: pop    r14
    0x2277698: pop    r15
    0x227769a: pop    rbp
    0x227769b: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22776a0: mov    QWORD PTR [rsp],rax
    0x22776a4: mov    rdi,r13
    0x22776a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22776ac: jmp    22776b2
    0x22776ae: mov    QWORD PTR [rsp],rax
    0x22776b2: mov    rdi,rbp
    0x22776b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776ba: jmp    22776c0
    0x22776bc: mov    QWORD PTR [rsp],rax
    0x22776c0: mov    rdi,r12
    0x22776c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776c8: jmp    22776ce
    0x22776ca: mov    QWORD PTR [rsp],rax
    0x22776ce: mov    rdi,r15
    0x22776d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776d6: jmp    22776dc
    0x22776d8: mov    QWORD PTR [rsp],rax
    0x22776dc: mov    rdi,r14
    0x22776df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776e4: mov    rdi,rbx
    0x22776e7: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22776ec: mov    rdi,QWORD PTR [rsp]
    0x22776f0: call   1f76d40 <_Unwind_Resume@plt>
    0x22776f5: mov    QWORD PTR [rsp],rax
    0x22776f9: jmp    22776e4
    */
    throw "TODO: reconstruct 0x2277620";
}
// XP2 pending 0x2281c30
GameCore::Definition::Victory::~Victory() {
    /* XP2 assembly
    0x2281c30: push   rbx
    0x2281c31: mov    rbx,rdi
    0x2281c34: mov    rax,QWORD PTR [rip+0x1895fbd]        # 3b17bf8 <vtable for GameCore::Definition::Victory+0xef910>
    0x2281c3b: add    rax,0x10
    0x2281c3f: mov    QWORD PTR [rbx],rax
    0x2281c42: lea    rdi,[rbx+0x50]
    0x2281c46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281c4b: lea    rdi,[rbx+0x40]
    0x2281c4f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281c54: lea    rdi,[rbx+0x38]
    0x2281c58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c5d: lea    rdi,[rbx+0x30]
    0x2281c61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c66: lea    rdi,[rbx+0x28]
    0x2281c6a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c6f: lea    rdi,[rbx+0x20]
    0x2281c73: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c78: mov    rdi,rbx
    0x2281c7b: pop    rbx
    0x2281c7c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281c30";
}
// XP2 pending 0x2281c90
GameCore::Definition::Victory::~Victory() {
    /* XP2 assembly
    0x2281c90: push   rbx
    0x2281c91: mov    rbx,rdi
    0x2281c94: call   1f494b0 <GameCore::Definition::Victory::~Victory()@plt>
    0x2281c99: mov    rdi,rbx
    0x2281c9c: pop    rbx
    0x2281c9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281c90";
}
// XP2 pending 0x2321aa0
int32 GameCore::Definition::Victory::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2321aa0: mov    eax,DWORD PTR [rdi+0x10]
    0x2321aa3: ret
    */
    throw "TODO: reconstruct 0x2321aa0";
}
// XP2 pending 0x2277700
void GameCore::Definition::Victory::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277700: mov    DWORD PTR [rdi+0x10],esi
    0x2277703: ret
    */
    throw "TODO: reconstruct 0x2277700";
}
// XP2 pending 0x2317080
void GameCore::Definition::Victory::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2317080: mov    DWORD PTR [rdi+0x14],esi
    0x2317083: ret
    */
    throw "TODO: reconstruct 0x2317080";
}
// XP2 pending 0x221ec10
void GameCore::Definition::Victory::SetBlurb(const char * blurb) {
    /* XP2 assembly
    0x221ec10: add    rdi,0x20
    0x221ec14: test   rsi,rsi
    0x221ec17: je     221ec1e
    0x221ec19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ec1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221ec10";
}
// XP2 pending 0x206df30
int32 GameCore::Definition::Victory::GetCriticalPercentage() const {
    /* XP2 assembly
    0x206df30: mov    eax,DWORD PTR [rdi+0x1c]
    0x206df33: ret
    */
    throw "TODO: reconstruct 0x206df30";
}
// XP2 pending 0x2277710
void GameCore::Definition::Victory::SetCriticalPercentage(int32 criticalPercentage) {
    /* XP2 assembly
    0x2277710: mov    DWORD PTR [rdi+0x1c],esi
    0x2277713: ret
    */
    throw "TODO: reconstruct 0x2277710";
}
// XP2 pending 0x221ec30
void GameCore::Definition::Victory::SetDescription(const char * description) {
    /* XP2 assembly
    0x221ec30: push   r14
    0x221ec32: push   rbx
    0x221ec33: push   rax
    0x221ec34: mov    rbx,rdi
    0x221ec37: test   rsi,rsi
    0x221ec3a: je     221ec66
    0x221ec3c: mov    r14,rsp
    0x221ec3f: mov    rdi,r14
    0x221ec42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221ec47: add    rbx,0x40
    0x221ec4b: mov    rdi,rbx
    0x221ec4e: mov    rsi,r14
    0x221ec51: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221ec56: mov    rdi,rsp
    0x221ec59: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ec5e: add    rsp,0x8
    0x221ec62: pop    rbx
    0x221ec63: pop    r14
    0x221ec65: ret
    0x221ec66: add    rbx,0x40
    0x221ec6a: mov    rdi,rbx
    0x221ec6d: add    rsp,0x8
    0x221ec71: pop    rbx
    0x221ec72: pop    r14
    0x221ec74: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221ec79: mov    rbx,rax
    0x221ec7c: mov    rdi,rsp
    0x221ec7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ec84: mov    rdi,rbx
    0x221ec87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ec30";
}
// XP2 pending 0x2277720
void GameCore::Definition::Victory::SetIsEnabledByDefault(bool enabledByDefault) {
    /* XP2 assembly
    0x2277720: mov    al,BYTE PTR [rdi+0x60]
    0x2277723: and    al,0xfe
    0x2277725: or     al,sil
    0x2277728: mov    BYTE PTR [rdi+0x60],al
    0x227772b: ret
    */
    throw "TODO: reconstruct 0x2277720";
}
// XP2 pending 0x221ec90
void GameCore::Definition::Victory::SetIcon(const char * icon) {
    /* XP2 assembly
    0x221ec90: push   r14
    0x221ec92: push   rbx
    0x221ec93: push   rax
    0x221ec94: mov    rbx,rdi
    0x221ec97: test   rsi,rsi
    0x221ec9a: je     221ecc6
    0x221ec9c: mov    r14,rsp
    0x221ec9f: mov    rdi,r14
    0x221eca2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221eca7: add    rbx,0x50
    0x221ecab: mov    rdi,rbx
    0x221ecae: mov    rsi,r14
    0x221ecb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221ecb6: mov    rdi,rsp
    0x221ecb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ecbe: add    rsp,0x8
    0x221ecc2: pop    rbx
    0x221ecc3: pop    r14
    0x221ecc5: ret
    0x221ecc6: add    rbx,0x50
    0x221ecca: mov    rdi,rbx
    0x221eccd: add    rsp,0x8
    0x221ecd1: pop    rbx
    0x221ecd2: pop    r14
    0x221ecd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221ecd9: mov    rbx,rax
    0x221ecdc: mov    rdi,rsp
    0x221ecdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ece4: mov    rdi,rbx
    0x221ece7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ec90";
}
// XP2 pending 0x295c900
const char * GameCore::Definition::Victory::GetName() const {
    /* XP2 assembly
    0x295c900: add    rdi,0x28
    0x295c904: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295c900";
}
// XP2 pending 0x221ecf0
void GameCore::Definition::Victory::SetName(const char * name) {
    /* XP2 assembly
    0x221ecf0: add    rdi,0x28
    0x221ecf4: test   rsi,rsi
    0x221ecf7: je     221ecfe
    0x221ecf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ecfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221ecf0";
}
// XP2 pending 0x2277730
void GameCore::Definition::Victory::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    /* XP2 assembly
    0x2277730: add    rdi,0x61
    0x2277734: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2277730";
}
// XP2 pending 0x221ed10
void GameCore::Definition::Victory::SetRequirementSetId(const char * requirementSetId) {
    /* XP2 assembly
    0x221ed10: add    rdi,0x30
    0x221ed14: test   rsi,rsi
    0x221ed17: je     221ed1e
    0x221ed19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ed1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221ed10";
}
// XP2 pending 0x2277740
void GameCore::Definition::Victory::SetIsRequiresMultipleTeams(bool requiresMultipleTeams) {
    /* XP2 assembly
    0x2277740: mov    al,BYTE PTR [rdi+0x60]
    0x2277743: add    sil,sil
    0x2277746: and    al,0xfd
    0x2277748: or     al,sil
    0x227774b: mov    BYTE PTR [rdi+0x60],al
    0x227774e: ret
    */
    throw "TODO: reconstruct 0x2277740";
}
// XP2 pending 0x2907470
const char * GameCore::Definition::Victory::GetVictoryType() const {
    /* XP2 assembly
    0x2907470: add    rdi,0x38
    0x2907474: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2907470";
}
// XP2 pending 0x20a0f60
uint32 GameCore::Definition::Victory::GetVictoryTypeHash() const {
    /* XP2 assembly
    0x20a0f60: mov    eax,DWORD PTR [rdi+0x18]
    0x20a0f63: ret
    */
    throw "TODO: reconstruct 0x20a0f60";
}
// XP2 pending 0x221ed30
void GameCore::Definition::Victory::SetVictoryType(const char * victoryType) {
    /* XP2 assembly
    0x221ed30: push   r14
    0x221ed32: push   rbx
    0x221ed33: push   rax
    0x221ed34: mov    rbx,rsi
    0x221ed37: mov    r14,rdi
    0x221ed3a: lea    rdi,[r14+0x38]
    0x221ed3e: test   rbx,rbx
    0x221ed41: je     221ed55
    0x221ed43: mov    rsi,rbx
    0x221ed46: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ed4b: mov    rdi,rbx
    0x221ed4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ed53: jmp    221ed5c
    0x221ed55: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ed5a: xor    eax,eax
    0x221ed5c: mov    DWORD PTR [r14+0x18],eax
    0x221ed60: add    rsp,0x8
    0x221ed64: pop    rbx
    0x221ed65: pop    r14
    0x221ed67: ret
    */
    throw "TODO: reconstruct 0x221ed30";
}
// XP2 pending 0x231f260
void GameCore::Definition::Victory::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f260: push   r14
    0x231f262: push   rbx
    0x231f263: push   rax
    0x231f264: mov    r14,rsi
    0x231f267: mov    rbx,rdi
    0x231f26a: call   1f94140 <GameCore::Definition::Victory::GetTypeName() const@plt>
    0x231f26f: mov    rdi,rbx
    0x231f272: mov    rsi,r14
    0x231f275: mov    rdx,rax
    0x231f278: add    rsp,0x8
    0x231f27c: pop    rbx
    0x231f27d: pop    r14
    0x231f27f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::VictoryCollectionBuilder
// XP2 pending 0x221ed70
GameCore::Definition::Victory * GameCore::Definition::VictoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ed70: push   r15
    0x221ed72: push   r14
    0x221ed74: push   rbx
    0x221ed75: sub    rsp,0x20
    0x221ed79: mov    rbx,rdi
    0x221ed7c: mov    edi,0x68
    0x221ed81: call   1e72570 <operator new(unsigned long)@plt>
    0x221ed86: mov    r14,rax
    0x221ed89: xorps  xmm0,xmm0
    0x221ed8c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221ed91: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221ed96: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221ed9b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221eda0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221eda5: movaps XMMWORD PTR [r14],xmm0
    0x221eda9: mov    QWORD PTR [r14+0x60],0x0
    0x221edb1: mov    rdi,r14
    0x221edb4: call   1eb64b0 <GameCore::Definition::Victory::Victory()@plt>
    0x221edb9: mov    rax,QWORD PTR [rbx]
    0x221edbc: xor    esi,esi
    0x221edbe: mov    rdi,rbx
    0x221edc1: call   QWORD PTR [rax+0xf8]
    0x221edc7: mov    rdi,r14
    0x221edca: mov    esi,eax
    0x221edcc: call   1fb1a10 <GameCore::Definition::Victory::SetDatabaseRowId(int)@plt>
    0x221edd1: mov    rax,QWORD PTR [rbx]
    0x221edd4: mov    esi,0x1
    0x221edd9: mov    rdi,rbx
    0x221eddc: call   QWORD PTR [rax+0xe8]
    0x221ede2: mov    rdi,r14
    0x221ede5: mov    rsi,rax
    0x221ede8: call   1e998c0 <GameCore::Definition::Victory::SetBlurb(char const*)@plt>
    0x221eded: mov    rax,QWORD PTR [rbx]
    0x221edf0: mov    esi,0x2
    0x221edf5: mov    rdi,rbx
    0x221edf8: call   QWORD PTR [rax+0xf8]
    0x221edfe: mov    rdi,r14
    0x221ee01: mov    esi,eax
    0x221ee03: call   1faa760 <GameCore::Definition::Victory::SetCriticalPercentage(int)@plt>
    0x221ee08: mov    rax,QWORD PTR [rbx]
    0x221ee0b: mov    esi,0x3
    0x221ee10: mov    rdi,rbx
    0x221ee13: call   QWORD PTR [rax+0xd0]
    0x221ee19: cmp    eax,0x5
    0x221ee1c: jne    221ee25
    0x221ee1e: xor    esi,esi
    0x221ee20: mov    rdi,r14
    0x221ee23: jmp    221ee3c
    0x221ee25: mov    rax,QWORD PTR [rbx]
    0x221ee28: mov    esi,0x3
    0x221ee2d: mov    rdi,rbx
    0x221ee30: call   QWORD PTR [rax+0xe8]
    0x221ee36: mov    rdi,r14
    0x221ee39: mov    rsi,rax
    0x221ee3c: call   1e73680 <GameCore::Definition::Victory::SetDescription(char const*)@plt>
    0x221ee41: mov    rax,QWORD PTR [rbx]
    0x221ee44: mov    esi,0x4
    0x221ee49: mov    rdi,rbx
    0x221ee4c: call   QWORD PTR [rax+0xf0]
    0x221ee52: movzx  esi,al
    0x221ee55: mov    rdi,r14
    0x221ee58: call   1ef6ac0 <GameCore::Definition::Victory::SetIsEnabledByDefault(bool)@plt>
    0x221ee5d: mov    rax,QWORD PTR [rbx]
    0x221ee60: mov    esi,0x5
    0x221ee65: mov    rdi,rbx
    0x221ee68: call   QWORD PTR [rax+0xd0]
    0x221ee6e: cmp    eax,0x5
    0x221ee71: jne    221ee7a
    0x221ee73: xor    esi,esi
    0x221ee75: mov    rdi,r14
    0x221ee78: jmp    221ee91
    0x221ee7a: mov    rax,QWORD PTR [rbx]
    0x221ee7d: mov    esi,0x5
    0x221ee82: mov    rdi,rbx
    0x221ee85: call   QWORD PTR [rax+0xe8]
    0x221ee8b: mov    rdi,r14
    0x221ee8e: mov    rsi,rax
    0x221ee91: call   1f810c0 <GameCore::Definition::Victory::SetIcon(char const*)@plt>
    0x221ee96: mov    rax,QWORD PTR [rbx]
    0x221ee99: mov    esi,0x6
    0x221ee9e: mov    rdi,rbx
    0x221eea1: call   QWORD PTR [rax+0xe8]
    0x221eea7: mov    rdi,r14
    0x221eeaa: mov    rsi,rax
    0x221eead: call   1e72080 <GameCore::Definition::Victory::SetName(char const*)@plt>
    0x221eeb2: mov    rax,QWORD PTR [rbx]
    0x221eeb5: mov    esi,0x7
    0x221eeba: mov    rdi,rbx
    0x221eebd: call   QWORD PTR [rax+0xd0]
    0x221eec3: cmp    eax,0x5
    0x221eec6: jne    221eee5
    0x221eec8: mov    QWORD PTR [rsp+0x18],0x0
    0x221eed1: lea    r15,[rsp+0x10]
    0x221eed6: lea    rsi,[rsp+0x18]
    0x221eedb: mov    rdi,r15
    0x221eede: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x221eee3: jmp    221ef0c
    0x221eee5: mov    rax,QWORD PTR [rbx]
    0x221eee8: mov    esi,0x7
    0x221eeed: mov    rdi,rbx
    0x221eef0: call   QWORD PTR [rax+0xf0]
    0x221eef6: mov    BYTE PTR [rsp+0x7],al
    0x221eefa: lea    r15,[rsp+0x8]
    0x221eeff: lea    rsi,[rsp+0x7]
    0x221ef04: mov    rdi,r15
    0x221ef07: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x221ef0c: mov    rdi,r14
    0x221ef0f: mov    rsi,r15
    0x221ef12: call   1f60d30 <GameCore::Definition::Victory::SetIsOneMoreTurn(GameCore::Optional<bool> const&)@plt>
    0x221ef17: mov    rax,QWORD PTR [rbx]
    0x221ef1a: mov    esi,0x8
    0x221ef1f: mov    rdi,rbx
    0x221ef22: call   QWORD PTR [rax+0xe8]
    0x221ef28: mov    rdi,r14
    0x221ef2b: mov    rsi,rax
    0x221ef2e: call   1f3ecd0 <GameCore::Definition::Victory::SetRequirementSetId(char const*)@plt>
    0x221ef33: mov    rax,QWORD PTR [rbx]
    0x221ef36: mov    esi,0x9
    0x221ef3b: mov    rdi,rbx
    0x221ef3e: call   QWORD PTR [rax+0xf0]
    0x221ef44: movzx  esi,al
    0x221ef47: mov    rdi,r14
    0x221ef4a: call   1e36c70 <GameCore::Definition::Victory::SetIsRequiresMultipleTeams(bool)@plt>
    0x221ef4f: mov    rax,QWORD PTR [rbx]
    0x221ef52: mov    esi,0xa
    0x221ef57: mov    rdi,rbx
    0x221ef5a: call   QWORD PTR [rax+0xe8]
    0x221ef60: mov    rdi,r14
    0x221ef63: mov    rsi,rax
    0x221ef66: call   1eb0590 <GameCore::Definition::Victory::SetVictoryType(char const*)@plt>
    0x221ef6b: mov    rax,r14
    0x221ef6e: add    rsp,0x20
    0x221ef72: pop    rbx
    0x221ef73: pop    r14
    0x221ef75: pop    r15
    0x221ef77: ret
    0x221ef78: mov    rbx,rax
    0x221ef7b: mov    rdi,r14
    0x221ef7e: call   1e79f60 <operator delete(void*)@plt>
    0x221ef83: mov    rdi,rbx
    0x221ef86: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ed70";
}
// XP2 pending 0x221ef90
const char * GameCore::Definition::VictoryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221ef90: lea    rax,[rip+0xc2481e]        # 2e437b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdb95>
    0x221ef97: ret
    */
    throw "TODO: reconstruct 0x221ef90";
}
// XP2 pending 0x221efa0
const char * GameCore::Definition::VictoryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221efa0: lea    rax,[rip+0xc2482d]        # 2e437d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdbb4>
    0x221efa7: ret
    */
    throw "TODO: reconstruct 0x221efa0";
}
#endif // XP2 scaffold

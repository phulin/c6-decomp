
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotion
// XP2 pending 0x2236cd0
GameCore::Definition::GovernorPromotion::GovernorPromotion() {
    /* XP2 assembly
    0x2236cd0: push   r15
    0x2236cd2: push   r14
    0x2236cd4: push   r12
    0x2236cd6: push   rbx
    0x2236cd7: push   rax
    0x2236cd8: mov    rbx,rdi
    0x2236cdb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236ce0: mov    rax,QWORD PTR [rip+0x18d12c1]        # 3b07fa8 <vtable for GameCore::Definition::GovernorPromotion+0xe2b40>
    0x2236ce7: add    rax,0x10
    0x2236ceb: mov    QWORD PTR [rbx],rax
    0x2236cee: lea    r14,[rbx+0x28]
    0x2236cf2: mov    rdi,r14
    0x2236cf5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236cfa: lea    r12,[rbx+0x30]
    0x2236cfe: mov    rdi,r12
    0x2236d01: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236d06: lea    rdi,[rbx+0x38]
    0x2236d0a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236d0f: lea    rdi,[rbx+0x48]
    0x2236d13: call   1e16c40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::DefinitionReferenceCollection()@plt>
    0x2236d18: add    rbx,0x60
    0x2236d1c: mov    rdi,rbx
    0x2236d1f: add    rsp,0x8
    0x2236d23: pop    rbx
    0x2236d24: pop    r12
    0x2236d26: pop    r14
    0x2236d28: pop    r15
    0x2236d2a: jmp    1e7bc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::DefinitionReferenceCollection()@plt>
    0x2236d2f: mov    r15,rax
    0x2236d32: mov    rdi,r12
    0x2236d35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236d3a: jmp    2236d3f
    0x2236d3c: mov    r15,rax
    0x2236d3f: mov    rdi,r14
    0x2236d42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236d47: jmp    2236d4c
    0x2236d49: mov    r15,rax
    0x2236d4c: mov    rdi,rbx
    0x2236d4f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236d54: mov    rdi,r15
    0x2236d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236cd0";
}
// XP2 pending 0x227c900
GameCore::Definition::GovernorPromotion::~GovernorPromotion() {
    /* XP2 assembly
    0x227c900: push   rbx
    0x227c901: mov    rbx,rdi
    0x227c904: mov    rax,QWORD PTR [rip+0x188b69d]        # 3b07fa8 <vtable for GameCore::Definition::GovernorPromotion+0xe2b40>
    0x227c90b: add    rax,0x10
    0x227c90f: mov    QWORD PTR [rbx],rax
    0x227c912: lea    rdi,[rbx+0x60]
    0x227c916: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x227c91b: lea    rdi,[rbx+0x48]
    0x227c91f: call   1fb1330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::~DefinitionReferenceCollection()@plt>
    0x227c924: lea    rdi,[rbx+0x38]
    0x227c928: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c92d: lea    rdi,[rbx+0x30]
    0x227c931: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c936: lea    rdi,[rbx+0x28]
    0x227c93a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c93f: mov    rdi,rbx
    0x227c942: pop    rbx
    0x227c943: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c900";
}
// XP2 pending 0x227c950
GameCore::Definition::GovernorPromotion::~GovernorPromotion() {
    /* XP2 assembly
    0x227c950: push   rbx
    0x227c951: mov    rbx,rdi
    0x227c954: call   1e74880 <GameCore::Definition::GovernorPromotion::~GovernorPromotion()@plt>
    0x227c959: mov    rdi,rbx
    0x227c95c: pop    rbx
    0x227c95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c950";
}
// XP2 pending 0x2294fd0
int32 GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294fd0: mov    eax,DWORD PTR [rdi+0x10]
    0x2294fd3: ret
    */
    throw "TODO: reconstruct 0x2294fd0";
}
// XP2 pending 0x2236d60
void GameCore::Definition::GovernorPromotion::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2236d60: mov    DWORD PTR [rdi+0x10],esi
    0x2236d63: ret
    */
    throw "TODO: reconstruct 0x2236d60";
}
// XP2 pending 0x22d5bd0
void GameCore::Definition::GovernorPromotion::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d5bd0: mov    DWORD PTR [rdi+0x14],esi
    0x22d5bd3: ret
    */
    throw "TODO: reconstruct 0x22d5bd0";
}
// XP2 pending 0x2236d70
void GameCore::Definition::GovernorPromotion::SetIsBaseAbility(bool baseAbility) {
    /* XP2 assembly
    0x2236d70: mov    al,BYTE PTR [rdi+0x40]
    0x2236d73: and    al,0xfe
    0x2236d75: or     al,sil
    0x2236d78: mov    BYTE PTR [rdi+0x40],al
    0x2236d7b: ret
    */
    throw "TODO: reconstruct 0x2236d70";
}
// XP2 pending 0x2236d80
void GameCore::Definition::GovernorPromotion::SetColumn(int32 column) {
    /* XP2 assembly
    0x2236d80: mov    DWORD PTR [rdi+0x1c],esi
    0x2236d83: ret
    */
    throw "TODO: reconstruct 0x2236d80";
}
// XP2 pending 0x21fb940
void GameCore::Definition::GovernorPromotion::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fb940: add    rdi,0x28
    0x21fb944: test   rsi,rsi
    0x21fb947: je     21fb94e
    0x21fb949: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb94e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb940";
}
// XP2 pending 0x2104380
const char * GameCore::Definition::GovernorPromotion::GetGovernorPromotionType() const {
    /* XP2 assembly
    0x2104380: add    rdi,0x30
    0x2104384: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2104380";
}
// XP2 pending 0x2dcec20
uint32 GameCore::Definition::GovernorPromotion::GetGovernorPromotionTypeHash() const {
    /* XP2 assembly
    0x2dcec20: mov    eax,DWORD PTR [rdi+0x18]
    0x2dcec23: ret
    */
    throw "TODO: reconstruct 0x2dcec20";
}
// XP2 pending 0x21fb960
void GameCore::Definition::GovernorPromotion::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fb960: push   r14
    0x21fb962: push   rbx
    0x21fb963: push   rax
    0x21fb964: mov    rbx,rsi
    0x21fb967: mov    r14,rdi
    0x21fb96a: lea    rdi,[r14+0x30]
    0x21fb96e: test   rbx,rbx
    0x21fb971: je     21fb985
    0x21fb973: mov    rsi,rbx
    0x21fb976: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb97b: mov    rdi,rbx
    0x21fb97e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb983: jmp    21fb98c
    0x21fb985: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb98a: xor    eax,eax
    0x21fb98c: mov    DWORD PTR [r14+0x18],eax
    0x21fb990: add    rsp,0x8
    0x21fb994: pop    rbx
    0x21fb995: pop    r14
    0x21fb997: ret
    */
    throw "TODO: reconstruct 0x21fb960";
}
// XP2 pending 0x21d5d10
int32 GameCore::Definition::GovernorPromotion::GetLevel() const {
    /* XP2 assembly
    0x21d5d10: mov    eax,DWORD PTR [rdi+0x20]
    0x21d5d13: ret
    */
    throw "TODO: reconstruct 0x21d5d10";
}
// XP2 pending 0x2236d90
void GameCore::Definition::GovernorPromotion::SetLevel(int32 level) {
    /* XP2 assembly
    0x2236d90: mov    DWORD PTR [rdi+0x20],esi
    0x2236d93: ret
    */
    throw "TODO: reconstruct 0x2236d90";
}
// XP2 pending 0x295d3e0
const char * GameCore::Definition::GovernorPromotion::GetName() const {
    /* XP2 assembly
    0x295d3e0: add    rdi,0x38
    0x295d3e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295d3e0";
}
// XP2 pending 0x21fb9a0
void GameCore::Definition::GovernorPromotion::SetName(const char * name) {
    /* XP2 assembly
    0x21fb9a0: add    rdi,0x38
    0x21fb9a4: test   rsi,rsi
    0x21fb9a7: je     21fb9ae
    0x21fb9a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb9ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb9a0";
}
// XP2 pending 0x2295920
void GameCore::Definition::GovernorPromotion::SetGovernorCollection(GameCore::Definition::GovernorReferenceCollection && governorCollection) {
    /* XP2 assembly
    0x2295920: add    rdi,0x48
    0x2295924: jmp    1f7dd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>&&)@plt>
    */
    throw "TODO: reconstruct 0x2295920";
}
// XP2 pending 0x22959e0
void GameCore::Definition::GovernorPromotion::SetPrereqGovernorPromotions(GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    /* XP2 assembly
    0x22959e0: add    rdi,0x60
    0x22959e4: jmp    1fb0db0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    throw "TODO: reconstruct 0x22959e0";
}
// XP2 pending 0x231c5d0
void GameCore::Definition::GovernorPromotion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c5d0: push   r14
    0x231c5d2: push   rbx
    0x231c5d3: push   rax
    0x231c5d4: mov    r14,rsi
    0x231c5d7: mov    rbx,rdi
    0x231c5da: call   1e7e660 <GameCore::Definition::GovernorPromotion::GetTypeName() const@plt>
    0x231c5df: mov    rdi,rbx
    0x231c5e2: mov    rsi,r14
    0x231c5e5: mov    rdx,rax
    0x231c5e8: add    rsp,0x8
    0x231c5ec: pop    rbx
    0x231c5ed: pop    r14
    0x231c5ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionCollectionBuilder
// XP2 pending 0x21fb9c0
GameCore::Definition::GovernorPromotion * GameCore::Definition::GovernorPromotionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb9c0: push   r14
    0x21fb9c2: push   rbx
    0x21fb9c3: push   rax
    0x21fb9c4: mov    r14,rdi
    0x21fb9c7: mov    edi,0x78
    0x21fb9cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb9d1: mov    rbx,rax
    0x21fb9d4: xorps  xmm0,xmm0
    0x21fb9d7: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21fb9db: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21fb9df: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21fb9e3: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fb9e7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb9eb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb9ef: movaps XMMWORD PTR [rbx],xmm0
    0x21fb9f2: mov    QWORD PTR [rbx+0x70],0x0
    0x21fb9fa: mov    rdi,rbx
    0x21fb9fd: call   1f0bd00 <GameCore::Definition::GovernorPromotion::GovernorPromotion()@plt>
    0x21fba02: mov    rax,QWORD PTR [r14]
    0x21fba05: xor    esi,esi
    0x21fba07: mov    rdi,r14
    0x21fba0a: call   QWORD PTR [rax+0xf8]
    0x21fba10: mov    rdi,rbx
    0x21fba13: mov    esi,eax
    0x21fba15: call   1e3fd80 <GameCore::Definition::GovernorPromotion::SetDatabaseRowId(int)@plt>
    0x21fba1a: mov    rax,QWORD PTR [r14]
    0x21fba1d: mov    esi,0x1
    0x21fba22: mov    rdi,r14
    0x21fba25: call   QWORD PTR [rax+0xf0]
    0x21fba2b: movzx  esi,al
    0x21fba2e: mov    rdi,rbx
    0x21fba31: call   1e9b150 <GameCore::Definition::GovernorPromotion::SetIsBaseAbility(bool)@plt>
    0x21fba36: mov    rax,QWORD PTR [r14]
    0x21fba39: mov    esi,0x2
    0x21fba3e: mov    rdi,r14
    0x21fba41: call   QWORD PTR [rax+0xf8]
    0x21fba47: mov    rdi,rbx
    0x21fba4a: mov    esi,eax
    0x21fba4c: call   1e7d050 <GameCore::Definition::GovernorPromotion::SetColumn(int)@plt>
    0x21fba51: mov    rax,QWORD PTR [r14]
    0x21fba54: mov    esi,0x3
    0x21fba59: mov    rdi,r14
    0x21fba5c: call   QWORD PTR [rax+0xe8]
    0x21fba62: mov    rdi,rbx
    0x21fba65: mov    rsi,rax
    0x21fba68: call   1f76a30 <GameCore::Definition::GovernorPromotion::SetDescription(char const*)@plt>
    0x21fba6d: mov    rax,QWORD PTR [r14]
    0x21fba70: mov    esi,0x4
    0x21fba75: mov    rdi,r14
    0x21fba78: call   QWORD PTR [rax+0xe8]
    0x21fba7e: mov    rdi,rbx
    0x21fba81: mov    rsi,rax
    0x21fba84: call   1e2c670 <GameCore::Definition::GovernorPromotion::SetGovernorPromotionType(char const*)@plt>
    0x21fba89: mov    rax,QWORD PTR [r14]
    0x21fba8c: mov    esi,0x5
    0x21fba91: mov    rdi,r14
    0x21fba94: call   QWORD PTR [rax+0xf8]
    0x21fba9a: mov    rdi,rbx
    0x21fba9d: mov    esi,eax
    0x21fba9f: call   1e4eca0 <GameCore::Definition::GovernorPromotion::SetLevel(int)@plt>
    0x21fbaa4: mov    rax,QWORD PTR [r14]
    0x21fbaa7: mov    esi,0x6
    0x21fbaac: mov    rdi,r14
    0x21fbaaf: call   QWORD PTR [rax+0xe8]
    0x21fbab5: mov    rdi,rbx
    0x21fbab8: mov    rsi,rax
    0x21fbabb: call   1f0d540 <GameCore::Definition::GovernorPromotion::SetName(char const*)@plt>
    0x21fbac0: mov    rax,rbx
    0x21fbac3: add    rsp,0x8
    0x21fbac7: pop    rbx
    0x21fbac8: pop    r14
    0x21fbaca: ret
    0x21fbacb: mov    r14,rax
    0x21fbace: mov    rdi,rbx
    0x21fbad1: call   1e79f60 <operator delete(void*)@plt>
    0x21fbad6: mov    rdi,r14
    0x21fbad9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb9c0";
}
// XP2 pending 0x21fbae0
const char * GameCore::Definition::GovernorPromotionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbae0: lea    rax,[rip+0xc400f9]        # 2e3bbe0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5fc0>
    0x21fbae7: ret
    */
    throw "TODO: reconstruct 0x21fbae0";
}
// XP2 pending 0x21fbaf0
const char * GameCore::Definition::GovernorPromotionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbaf0: lea    rax,[rip+0xc40111]        # 2e3bc08 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5fe8>
    0x21fbaf7: ret
    */
    throw "TODO: reconstruct 0x21fbaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder
// XP2 pending 0x2295630
const char * GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295630: lea    rax,[rip+0xbb7f92]        # 2e4d5c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x179a9>
    0x2295637: ret
    */
    throw "TODO: reconstruct 0x2295630";
}
// XP2 pending 0x22956e0
void GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection) {
    /* XP2 assembly
    0x22956e0: jmp    1e506a0 <GameCore::Definition::GovernorPromotion::SetGovernorCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>&&)@plt>
    */
    throw "TODO: reconstruct 0x22956e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder
// XP2 pending 0x22959c0
const char * GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22959c0: lea    rax,[rip+0xbb7cf3]        # 2e4d6ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17a9a>
    0x22959c7: ret
    */
    throw "TODO: reconstruct 0x22959c0";
}
// XP2 pending 0x22959d0
void GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    /* XP2 assembly
    0x22959d0: jmp    1e19c70 <GameCore::Definition::GovernorPromotion::SetPrereqGovernorPromotions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    throw "TODO: reconstruct 0x22959d0";
}
#endif // XP2 scaffold

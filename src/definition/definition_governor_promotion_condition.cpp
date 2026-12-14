
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionCondition
// XP2 pending 0x2237000
GameCore::Definition::GovernorPromotionCondition::GovernorPromotionCondition() {
    /* XP2 assembly
    0x2237000: push   r15
    0x2237002: push   r14
    0x2237004: push   rbx
    0x2237005: mov    rbx,rdi
    0x2237008: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223700d: mov    rax,QWORD PTR [rip+0x18de46c]        # 3b15480 <vtable for GameCore::Definition::GovernorPromotionCondition+0xeffd8>
    0x2237014: add    rax,0x10
    0x2237018: mov    QWORD PTR [rbx],rax
    0x223701b: lea    r14,[rbx+0x20]
    0x223701f: mov    rdi,r14
    0x2237022: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237027: lea    rdi,[rbx+0x28]
    0x223702b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237030: pop    rbx
    0x2237031: pop    r14
    0x2237033: pop    r15
    0x2237035: ret
    0x2237036: mov    r15,rax
    0x2237039: mov    rdi,r14
    0x223703c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237041: jmp    2237046
    0x2237043: mov    r15,rax
    0x2237046: mov    rdi,rbx
    0x2237049: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223704e: mov    rdi,r15
    0x2237051: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237000";
}
// XP2 pending 0x227c9a0
GameCore::Definition::GovernorPromotionCondition::~GovernorPromotionCondition() {
    /* XP2 assembly
    0x227c9a0: push   rbx
    0x227c9a1: mov    rbx,rdi
    0x227c9a4: mov    rax,QWORD PTR [rip+0x1898ad5]        # 3b15480 <vtable for GameCore::Definition::GovernorPromotionCondition+0xeffd8>
    0x227c9ab: add    rax,0x10
    0x227c9af: mov    QWORD PTR [rbx],rax
    0x227c9b2: lea    rdi,[rbx+0x28]
    0x227c9b6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c9bb: lea    rdi,[rbx+0x20]
    0x227c9bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c9c4: mov    rdi,rbx
    0x227c9c7: pop    rbx
    0x227c9c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c9a0";
}
// XP2 pending 0x227c9d0
GameCore::Definition::GovernorPromotionCondition::~GovernorPromotionCondition() {
    /* XP2 assembly
    0x227c9d0: push   rbx
    0x227c9d1: mov    rbx,rdi
    0x227c9d4: call   1f82aa0 <GameCore::Definition::GovernorPromotionCondition::~GovernorPromotionCondition()@plt>
    0x227c9d9: mov    rdi,rbx
    0x227c9dc: pop    rbx
    0x227c9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c9d0";
}
// XP2 pending 0x2295a20
int32 GameCore::Definition::GovernorPromotionCondition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295a20: mov    eax,DWORD PTR [rdi+0x10]
    0x2295a23: ret
    */
    throw "TODO: reconstruct 0x2295a20";
}
// XP2 pending 0x2237060
void GameCore::Definition::GovernorPromotionCondition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2237060: mov    DWORD PTR [rdi+0x10],esi
    0x2237063: ret
    */
    throw "TODO: reconstruct 0x2237060";
}
// XP2 pending 0x22d63e0
void GameCore::Definition::GovernorPromotionCondition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d63e0: mov    DWORD PTR [rdi+0x14],esi
    0x22d63e3: ret
    */
    throw "TODO: reconstruct 0x22d63e0";
}
// XP2 pending 0x22d6910
uint32 GameCore::Definition::GovernorPromotionCondition::GetTypeHash() const {
    /* XP2 assembly
    0x22d6910: mov    eax,DWORD PTR [rdi+0x18]
    0x22d6913: ret
    */
    throw "TODO: reconstruct 0x22d6910";
}
// XP2 pending 0x231c640
const char * GameCore::Definition::GovernorPromotionCondition::GetTypeName() const {
    /* XP2 assembly
    0x231c640: add    rdi,0x20
    0x231c644: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c640";
}
// XP2 pending 0x21fbb20
void GameCore::Definition::GovernorPromotionCondition::SetEarliestGameEra(const char * earliestGameEra) {
    /* XP2 assembly
    0x21fbb20: push   r14
    0x21fbb22: push   rbx
    0x21fbb23: push   rax
    0x21fbb24: mov    rbx,rdi
    0x21fbb27: test   rsi,rsi
    0x21fbb2a: je     21fbb56
    0x21fbb2c: mov    r14,rsp
    0x21fbb2f: mov    rdi,r14
    0x21fbb32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fbb37: add    rbx,0x28
    0x21fbb3b: mov    rdi,rbx
    0x21fbb3e: mov    rsi,r14
    0x21fbb41: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fbb46: mov    rdi,rsp
    0x21fbb49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fbb4e: add    rsp,0x8
    0x21fbb52: pop    rbx
    0x21fbb53: pop    r14
    0x21fbb55: ret
    0x21fbb56: add    rbx,0x28
    0x21fbb5a: mov    rdi,rbx
    0x21fbb5d: add    rsp,0x8
    0x21fbb61: pop    rbx
    0x21fbb62: pop    r14
    0x21fbb64: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fbb69: mov    rbx,rax
    0x21fbb6c: mov    rdi,rsp
    0x21fbb6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fbb74: mov    rdi,rbx
    0x21fbb77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fbb20";
}
// XP2 pending 0x21fbb80
void GameCore::Definition::GovernorPromotionCondition::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbb80: push   r14
    0x21fbb82: push   rbx
    0x21fbb83: push   rax
    0x21fbb84: mov    rbx,rsi
    0x21fbb87: mov    r14,rdi
    0x21fbb8a: lea    rdi,[r14+0x20]
    0x21fbb8e: test   rbx,rbx
    0x21fbb91: je     21fbba5
    0x21fbb93: mov    rsi,rbx
    0x21fbb96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbb9b: mov    rdi,rbx
    0x21fbb9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fbba3: jmp    21fbbac
    0x21fbba5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fbbaa: xor    eax,eax
    0x21fbbac: mov    DWORD PTR [r14+0x18],eax
    0x21fbbb0: add    rsp,0x8
    0x21fbbb4: pop    rbx
    0x21fbbb5: pop    r14
    0x21fbbb7: ret
    */
    throw "TODO: reconstruct 0x21fbb80";
}
// XP2 pending 0x2237070
void GameCore::Definition::GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) {
    /* XP2 assembly
    0x2237070: mov    al,BYTE PTR [rdi+0x38]
    0x2237073: and    al,0xfe
    0x2237075: or     al,sil
    0x2237078: mov    BYTE PTR [rdi+0x38],al
    0x223707b: ret
    */
    throw "TODO: reconstruct 0x2237070";
}
// XP2 pending 0x2295a40
void GameCore::Definition::GovernorPromotionCondition::SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference) {
    /* XP2 assembly
    0x2295a40: mov    QWORD PTR [rdi+0x40],rsi
    0x2295a44: ret
    */
    throw "TODO: reconstruct 0x2295a40";
}
// XP2 pending 0x231c610
void GameCore::Definition::GovernorPromotionCondition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c610: push   r14
    0x231c612: push   rbx
    0x231c613: push   rax
    0x231c614: mov    r14,rsi
    0x231c617: mov    rbx,rdi
    0x231c61a: call   1ed65d0 <GameCore::Definition::GovernorPromotionCondition::GetTypeName() const@plt>
    0x231c61f: mov    rdi,rbx
    0x231c622: mov    rsi,r14
    0x231c625: mov    rdx,rax
    0x231c628: add    rsp,0x8
    0x231c62c: pop    rbx
    0x231c62d: pop    r14
    0x231c62f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionConditionCollectionBuilder
// XP2 pending 0x21fbbc0
GameCore::Definition::GovernorPromotionCondition * GameCore::Definition::GovernorPromotionConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbbc0: push   r14
    0x21fbbc2: push   rbx
    0x21fbbc3: push   rax
    0x21fbbc4: mov    r14,rdi
    0x21fbbc7: mov    edi,0x48
    0x21fbbcc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbbd1: mov    rbx,rax
    0x21fbbd4: xorps  xmm0,xmm0
    0x21fbbd7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fbbdb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fbbdf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbbe3: movaps XMMWORD PTR [rbx],xmm0
    0x21fbbe6: mov    QWORD PTR [rbx+0x40],0x0
    0x21fbbee: mov    rdi,rbx
    0x21fbbf1: call   1fa43c0 <GameCore::Definition::GovernorPromotionCondition::GovernorPromotionCondition()@plt>
    0x21fbbf6: mov    rax,QWORD PTR [r14]
    0x21fbbf9: xor    esi,esi
    0x21fbbfb: mov    rdi,r14
    0x21fbbfe: call   QWORD PTR [rax+0xf8]
    0x21fbc04: mov    rdi,rbx
    0x21fbc07: mov    esi,eax
    0x21fbc09: call   1e6faa0 <GameCore::Definition::GovernorPromotionCondition::SetDatabaseRowId(int)@plt>
    0x21fbc0e: mov    rax,QWORD PTR [r14]
    0x21fbc11: mov    esi,0x1
    0x21fbc16: mov    rdi,r14
    0x21fbc19: call   QWORD PTR [rax+0xd0]
    0x21fbc1f: cmp    eax,0x5
    0x21fbc22: jne    21fbc2b
    0x21fbc24: xor    esi,esi
    0x21fbc26: mov    rdi,rbx
    0x21fbc29: jmp    21fbc42
    0x21fbc2b: mov    rax,QWORD PTR [r14]
    0x21fbc2e: mov    esi,0x1
    0x21fbc33: mov    rdi,r14
    0x21fbc36: call   QWORD PTR [rax+0xe8]
    0x21fbc3c: mov    rdi,rbx
    0x21fbc3f: mov    rsi,rax
    0x21fbc42: call   1e9f540 <GameCore::Definition::GovernorPromotionCondition::SetEarliestGameEra(char const*)@plt>
    0x21fbc47: mov    rax,QWORD PTR [r14]
    0x21fbc4a: mov    esi,0x2
    0x21fbc4f: mov    rdi,r14
    0x21fbc52: call   QWORD PTR [rax+0xe8]
    0x21fbc58: mov    rdi,rbx
    0x21fbc5b: mov    rsi,rax
    0x21fbc5e: call   1ece480 <GameCore::Definition::GovernorPromotionCondition::SetGovernorPromotionType(char const*)@plt>
    0x21fbc63: mov    rax,QWORD PTR [r14]
    0x21fbc66: mov    esi,0x3
    0x21fbc6b: mov    rdi,r14
    0x21fbc6e: call   QWORD PTR [rax+0xf0]
    0x21fbc74: movzx  esi,al
    0x21fbc77: mov    rdi,rbx
    0x21fbc7a: call   1fb3530 <GameCore::Definition::GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool)@plt>
    0x21fbc7f: mov    rax,rbx
    0x21fbc82: add    rsp,0x8
    0x21fbc86: pop    rbx
    0x21fbc87: pop    r14
    0x21fbc89: ret
    0x21fbc8a: mov    r14,rax
    0x21fbc8d: mov    rdi,rbx
    0x21fbc90: call   1e79f60 <operator delete(void*)@plt>
    0x21fbc95: mov    rdi,r14
    0x21fbc98: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fbbc0";
}
// XP2 pending 0x21fbca0
const char * GameCore::Definition::GovernorPromotionConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbca0: lea    rax,[rip+0xc3ffdb]        # 2e3bc82 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6062>
    0x21fbca7: ret
    */
    throw "TODO: reconstruct 0x21fbca0";
}
// XP2 pending 0x21fbcb0
const char * GameCore::Definition::GovernorPromotionConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbcb0: lea    rax,[rip+0xc3fffc]        # 2e3bcb3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6093>
    0x21fbcb7: ret
    */
    throw "TODO: reconstruct 0x21fbcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder
// XP2 pending 0x22959f0
const char * GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22959f0: lea    rax,[rip+0xbb7dd8]        # 2e4d7cf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17baf>
    0x22959f7: ret
    */
    throw "TODO: reconstruct 0x22959f0";
}
// XP2 pending 0x2295a30
void GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference) {
    /* XP2 assembly
    0x2295a30: jmp    1e5cb30 <GameCore::Definition::GovernorPromotionCondition::SetEarliestGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2295a30";
}
#endif // XP2 scaffold

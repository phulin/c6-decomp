
#if 0 // XP2 scaffold
// GameCore::Definition::ResourceIndustry
// XP2 pending 0x226c420
GameCore::Definition::ResourceIndustry::ResourceIndustry() {
    /* XP2 assembly
    0x226c420: push   r15
    0x226c422: push   r14
    0x226c424: push   r12
    0x226c426: push   rbx
    0x226c427: push   rax
    0x226c428: mov    rbx,rdi
    0x226c42b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c430: mov    rax,QWORD PTR [rip+0x18b40a1]        # 3b204d8 <vtable for GameCore::Definition::ResourceIndustry+0xf93b0>
    0x226c437: add    rax,0x10
    0x226c43b: mov    QWORD PTR [rbx],rax
    0x226c43e: lea    r14,[rbx+0x20]
    0x226c442: mov    rdi,r14
    0x226c445: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c44a: lea    r12,[rbx+0x28]
    0x226c44e: mov    rdi,r12
    0x226c451: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c456: lea    rdi,[rbx+0x38]
    0x226c45a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c45f: add    rsp,0x8
    0x226c463: pop    rbx
    0x226c464: pop    r12
    0x226c466: pop    r14
    0x226c468: pop    r15
    0x226c46a: ret
    0x226c46b: mov    r15,rax
    0x226c46e: mov    rdi,r12
    0x226c471: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226c476: jmp    226c47b
    0x226c478: mov    r15,rax
    0x226c47b: mov    rdi,r14
    0x226c47e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c483: jmp    226c488
    0x226c485: mov    r15,rax
    0x226c488: mov    rdi,rbx
    0x226c48b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c490: mov    rdi,r15
    0x226c493: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c420";
}
// XP2 pending 0x227fd20
GameCore::Definition::ResourceIndustry::~ResourceIndustry() {
    /* XP2 assembly
    0x227fd20: push   rbx
    0x227fd21: mov    rbx,rdi
    0x227fd24: mov    rax,QWORD PTR [rip+0x18a07ad]        # 3b204d8 <vtable for GameCore::Definition::ResourceIndustry+0xf93b0>
    0x227fd2b: add    rax,0x10
    0x227fd2f: mov    QWORD PTR [rbx],rax
    0x227fd32: lea    rdi,[rbx+0x38]
    0x227fd36: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fd3b: lea    rdi,[rbx+0x28]
    0x227fd3f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fd44: lea    rdi,[rbx+0x20]
    0x227fd48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fd4d: mov    rdi,rbx
    0x227fd50: pop    rbx
    0x227fd51: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227fd20";
}
// XP2 pending 0x227fd60
GameCore::Definition::ResourceIndustry::~ResourceIndustry() {
    /* XP2 assembly
    0x227fd60: push   rbx
    0x227fd61: mov    rbx,rdi
    0x227fd64: call   1f5cb60 <GameCore::Definition::ResourceIndustry::~ResourceIndustry()@plt>
    0x227fd69: mov    rdi,rbx
    0x227fd6c: pop    rbx
    0x227fd6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fd60";
}
// XP2 pending 0x226c4a0
void GameCore::Definition::ResourceIndustry::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226c4a0: mov    DWORD PTR [rdi+0x10],esi
    0x226c4a3: ret
    */
    throw "TODO: reconstruct 0x226c4a0";
}
// XP2 pending 0x2300240
void GameCore::Definition::ResourceIndustry::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2300240: mov    DWORD PTR [rdi+0x14],esi
    0x2300243: ret
    */
    throw "TODO: reconstruct 0x2300240";
}
// XP2 pending 0x231e070
const char * GameCore::Definition::ResourceIndustry::GetTypeName() const {
    /* XP2 assembly
    0x231e070: add    rdi,0x20
    0x231e074: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e070";
}
// XP2 pending 0x2215760
void GameCore::Definition::ResourceIndustry::SetResourceEffect(const char * resourceEffect) {
    /* XP2 assembly
    0x2215760: push   r14
    0x2215762: push   rbx
    0x2215763: push   rax
    0x2215764: mov    rbx,rdi
    0x2215767: test   rsi,rsi
    0x221576a: je     2215796
    0x221576c: mov    r14,rsp
    0x221576f: mov    rdi,r14
    0x2215772: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2215777: add    rbx,0x28
    0x221577b: mov    rdi,rbx
    0x221577e: mov    rsi,r14
    0x2215781: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2215786: mov    rdi,rsp
    0x2215789: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221578e: add    rsp,0x8
    0x2215792: pop    rbx
    0x2215793: pop    r14
    0x2215795: ret
    0x2215796: add    rbx,0x28
    0x221579a: mov    rdi,rbx
    0x221579d: add    rsp,0x8
    0x22157a1: pop    rbx
    0x22157a2: pop    r14
    0x22157a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22157a9: mov    rbx,rax
    0x22157ac: mov    rdi,rsp
    0x22157af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22157b4: mov    rdi,rbx
    0x22157b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215760";
}
// XP2 pending 0x22157c0
void GameCore::Definition::ResourceIndustry::SetResourceEffectTExt(const char * resourceEffectTExt) {
    /* XP2 assembly
    0x22157c0: push   r14
    0x22157c2: push   rbx
    0x22157c3: push   rax
    0x22157c4: mov    rbx,rdi
    0x22157c7: test   rsi,rsi
    0x22157ca: je     22157f6
    0x22157cc: mov    r14,rsp
    0x22157cf: mov    rdi,r14
    0x22157d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22157d7: add    rbx,0x38
    0x22157db: mov    rdi,rbx
    0x22157de: mov    rsi,r14
    0x22157e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22157e6: mov    rdi,rsp
    0x22157e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22157ee: add    rsp,0x8
    0x22157f2: pop    rbx
    0x22157f3: pop    r14
    0x22157f5: ret
    0x22157f6: add    rbx,0x38
    0x22157fa: mov    rdi,rbx
    0x22157fd: add    rsp,0x8
    0x2215801: pop    rbx
    0x2215802: pop    r14
    0x2215804: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2215809: mov    rbx,rax
    0x221580c: mov    rdi,rsp
    0x221580f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2215814: mov    rdi,rbx
    0x2215817: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22157c0";
}
// XP2 pending 0x2215820
void GameCore::Definition::ResourceIndustry::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2215820: push   r14
    0x2215822: push   rbx
    0x2215823: push   rax
    0x2215824: mov    rbx,rsi
    0x2215827: mov    r14,rdi
    0x221582a: lea    rdi,[r14+0x20]
    0x221582e: test   rbx,rbx
    0x2215831: je     2215845
    0x2215833: mov    rsi,rbx
    0x2215836: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221583b: mov    rdi,rbx
    0x221583e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2215843: jmp    221584c
    0x2215845: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221584a: xor    eax,eax
    0x221584c: mov    DWORD PTR [r14+0x18],eax
    0x2215850: add    rsp,0x8
    0x2215854: pop    rbx
    0x2215855: pop    r14
    0x2215857: ret
    */
    throw "TODO: reconstruct 0x2215820";
}
// XP2 pending 0x231e040
void GameCore::Definition::ResourceIndustry::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e040: push   r14
    0x231e042: push   rbx
    0x231e043: push   rax
    0x231e044: mov    r14,rsi
    0x231e047: mov    rbx,rdi
    0x231e04a: call   1e24140 <GameCore::Definition::ResourceIndustry::GetTypeName() const@plt>
    0x231e04f: mov    rdi,rbx
    0x231e052: mov    rsi,r14
    0x231e055: mov    rdx,rax
    0x231e058: add    rsp,0x8
    0x231e05c: pop    rbx
    0x231e05d: pop    r14
    0x231e05f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResourceIndustryCollectionBuilder
// XP2 pending 0x2215860
GameCore::Definition::ResourceIndustry * GameCore::Definition::ResourceIndustryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215860: push   r14
    0x2215862: push   rbx
    0x2215863: push   rax
    0x2215864: mov    r14,rdi
    0x2215867: mov    edi,0x48
    0x221586c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215871: mov    rbx,rax
    0x2215874: xorps  xmm0,xmm0
    0x2215877: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221587b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221587f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2215883: movaps XMMWORD PTR [rbx],xmm0
    0x2215886: mov    QWORD PTR [rbx+0x40],0x0
    0x221588e: mov    rdi,rbx
    0x2215891: call   1f7b6f0 <GameCore::Definition::ResourceIndustry::ResourceIndustry()@plt>
    0x2215896: mov    rax,QWORD PTR [r14]
    0x2215899: xor    esi,esi
    0x221589b: mov    rdi,r14
    0x221589e: call   QWORD PTR [rax+0xf8]
    0x22158a4: mov    rdi,rbx
    0x22158a7: mov    esi,eax
    0x22158a9: call   1f7ff00 <GameCore::Definition::ResourceIndustry::SetDatabaseRowId(int)@plt>
    0x22158ae: mov    rax,QWORD PTR [r14]
    0x22158b1: mov    esi,0x1
    0x22158b6: mov    rdi,r14
    0x22158b9: call   QWORD PTR [rax+0xd0]
    0x22158bf: cmp    eax,0x5
    0x22158c2: jne    22158cb
    0x22158c4: xor    esi,esi
    0x22158c6: mov    rdi,rbx
    0x22158c9: jmp    22158e2
    0x22158cb: mov    rax,QWORD PTR [r14]
    0x22158ce: mov    esi,0x1
    0x22158d3: mov    rdi,r14
    0x22158d6: call   QWORD PTR [rax+0xe8]
    0x22158dc: mov    rdi,rbx
    0x22158df: mov    rsi,rax
    0x22158e2: call   1e38da0 <GameCore::Definition::ResourceIndustry::SetResourceEffect(char const*)@plt>
    0x22158e7: mov    rax,QWORD PTR [r14]
    0x22158ea: mov    esi,0x2
    0x22158ef: mov    rdi,r14
    0x22158f2: call   QWORD PTR [rax+0xd0]
    0x22158f8: cmp    eax,0x5
    0x22158fb: jne    2215904
    0x22158fd: xor    esi,esi
    0x22158ff: mov    rdi,rbx
    0x2215902: jmp    221591b
    0x2215904: mov    rax,QWORD PTR [r14]
    0x2215907: mov    esi,0x2
    0x221590c: mov    rdi,r14
    0x221590f: call   QWORD PTR [rax+0xe8]
    0x2215915: mov    rdi,rbx
    0x2215918: mov    rsi,rax
    0x221591b: call   1f1c6c0 <GameCore::Definition::ResourceIndustry::SetResourceEffectTExt(char const*)@plt>
    0x2215920: mov    rax,QWORD PTR [r14]
    0x2215923: mov    esi,0x3
    0x2215928: mov    rdi,r14
    0x221592b: call   QWORD PTR [rax+0xe8]
    0x2215931: mov    rdi,rbx
    0x2215934: mov    rsi,rax
    0x2215937: call   1ed54e0 <GameCore::Definition::ResourceIndustry::SetResourceType(char const*)@plt>
    0x221593c: mov    rax,rbx
    0x221593f: add    rsp,0x8
    0x2215943: pop    rbx
    0x2215944: pop    r14
    0x2215946: ret
    0x2215947: mov    r14,rax
    0x221594a: mov    rdi,rbx
    0x221594d: call   1e79f60 <operator delete(void*)@plt>
    0x2215952: mov    rdi,r14
    0x2215955: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215860";
}
// XP2 pending 0x2215960
const char * GameCore::Definition::ResourceIndustryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215960: lea    rax,[rip+0xc2b01d]        # 2e40984 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xad64>
    0x2215967: ret
    */
    throw "TODO: reconstruct 0x2215960";
}
// XP2 pending 0x2215970
const char * GameCore::Definition::ResourceIndustryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215970: lea    rax,[rip+0xc2b035]        # 2e409ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xad8c>
    0x2215977: ret
    */
    throw "TODO: reconstruct 0x2215970";
}
#endif // XP2 scaffold

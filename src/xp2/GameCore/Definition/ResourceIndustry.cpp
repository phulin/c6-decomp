#include "xp2/GameCore/Definition/ResourceIndustry.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215760
void ResourceIndustry::SetResourceEffect(const char * resourceEffect) {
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
    xp2::unimplemented(0x2215760);
}

// XP2 pending 0x22157c0
void ResourceIndustry::SetResourceEffectTExt(const char * resourceEffectTExt) {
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
    xp2::unimplemented(0x22157c0);
}

// XP2 pending 0x2215820
void ResourceIndustry::SetResourceType(const char * resourceType) {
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
    xp2::unimplemented(0x2215820);
}

// XP2 pending 0x226c420
ResourceIndustry::ResourceIndustry() {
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
    xp2::unimplemented(0x226c420);
}

// XP2 pending 0x226c4a0
void ResourceIndustry::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226c4a0: mov    DWORD PTR [rdi+0x10],esi
    0x226c4a3: ret
    */
    xp2::unimplemented(0x226c4a0);
}

// XP2 pending 0x227fd20
// XP2 pending 0x227fd60
ResourceIndustry::~ResourceIndustry() {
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
    /* XP2 assembly
    0x227fd60: push   rbx
    0x227fd61: mov    rbx,rdi
    0x227fd64: call   1f5cb60 <GameCore::Definition::ResourceIndustry::~ResourceIndustry()@plt>
    0x227fd69: mov    rdi,rbx
    0x227fd6c: pop    rbx
    0x227fd6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fd20);
}

// XP2 pending 0x2300240
void ResourceIndustry::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2300240: mov    DWORD PTR [rdi+0x14],esi
    0x2300243: ret
    */
    xp2::unimplemented(0x2300240);
}

// XP2 pending 0x231e040
void ResourceIndustry::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    xp2::unimplemented(0x231e040);
}

// XP2 pending 0x231e070
const char * ResourceIndustry::GetTypeName() const {
    /* XP2 assembly
    0x231e070: add    rdi,0x20
    0x231e074: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e070);
}

} // namespace xp2::GameCore::Definition

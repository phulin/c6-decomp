#include "GameCore/Definition/ResourceCorporation.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2215540
void ResourceCorporation::SetResourceEffect(const char * resourceEffect) {
    /* XP2 assembly
    0x2215540: push   r14
    0x2215542: push   rbx
    0x2215543: push   rax
    0x2215544: mov    rbx,rdi
    0x2215547: test   rsi,rsi
    0x221554a: je     2215576
    0x221554c: mov    r14,rsp
    0x221554f: mov    rdi,r14
    0x2215552: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2215557: add    rbx,0x28
    0x221555b: mov    rdi,rbx
    0x221555e: mov    rsi,r14
    0x2215561: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2215566: mov    rdi,rsp
    0x2215569: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221556e: add    rsp,0x8
    0x2215572: pop    rbx
    0x2215573: pop    r14
    0x2215575: ret
    0x2215576: add    rbx,0x28
    0x221557a: mov    rdi,rbx
    0x221557d: add    rsp,0x8
    0x2215581: pop    rbx
    0x2215582: pop    r14
    0x2215584: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2215589: mov    rbx,rax
    0x221558c: mov    rdi,rsp
    0x221558f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2215594: mov    rdi,rbx
    0x2215597: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2215540);
}

// XP2 pending 0x22155a0
void ResourceCorporation::SetResourceEffectTExt(const char * resourceEffectTExt) {
    /* XP2 assembly
    0x22155a0: push   r14
    0x22155a2: push   rbx
    0x22155a3: push   rax
    0x22155a4: mov    rbx,rdi
    0x22155a7: test   rsi,rsi
    0x22155aa: je     22155d6
    0x22155ac: mov    r14,rsp
    0x22155af: mov    rdi,r14
    0x22155b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22155b7: add    rbx,0x38
    0x22155bb: mov    rdi,rbx
    0x22155be: mov    rsi,r14
    0x22155c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22155c6: mov    rdi,rsp
    0x22155c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22155ce: add    rsp,0x8
    0x22155d2: pop    rbx
    0x22155d3: pop    r14
    0x22155d5: ret
    0x22155d6: add    rbx,0x38
    0x22155da: mov    rdi,rbx
    0x22155dd: add    rsp,0x8
    0x22155e1: pop    rbx
    0x22155e2: pop    r14
    0x22155e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22155e9: mov    rbx,rax
    0x22155ec: mov    rdi,rsp
    0x22155ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22155f4: mov    rdi,rbx
    0x22155f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22155a0);
}

// XP2 pending 0x2215600
void ResourceCorporation::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2215600: push   r14
    0x2215602: push   rbx
    0x2215603: push   rax
    0x2215604: mov    rbx,rsi
    0x2215607: mov    r14,rdi
    0x221560a: lea    rdi,[r14+0x20]
    0x221560e: test   rbx,rbx
    0x2215611: je     2215625
    0x2215613: mov    rsi,rbx
    0x2215616: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221561b: mov    rdi,rbx
    0x221561e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2215623: jmp    221562c
    0x2215625: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221562a: xor    eax,eax
    0x221562c: mov    DWORD PTR [r14+0x18],eax
    0x2215630: add    rsp,0x8
    0x2215634: pop    rbx
    0x2215635: pop    r14
    0x2215637: ret
    */
    xp2::unimplemented(0x2215600);
}

// Linux XP2 RVA 0x226c390
ResourceCorporation::ResourceCorporation() = default;

// XP2 pending 0x226c410
void ResourceCorporation::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226c410: mov    DWORD PTR [rdi+0x10],esi
    0x226c413: ret
    */
    xp2::unimplemented(0x226c410);
}

// Linux XP2 RVA 0x227fcc0
// Linux XP2 RVA 0x227fd00
ResourceCorporation::~ResourceCorporation() = default;

// XP2 pending 0x22ffa10
void ResourceCorporation::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ffa10: mov    DWORD PTR [rdi+0x14],esi
    0x22ffa13: ret
    */
    xp2::unimplemented(0x22ffa10);
}

// XP2 pending 0x22fff40
uint32_t ResourceCorporation::GetTypeHash() const {
    /* XP2 assembly
    0x22fff40: mov    eax,DWORD PTR [rdi+0x18]
    0x22fff43: ret
    */
    xp2::unimplemented(0x22fff40);
}

// XP2 pending 0x231dfe0
void ResourceCorporation::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dfe0: push   r14
    0x231dfe2: push   rbx
    0x231dfe3: push   rax
    0x231dfe4: mov    r14,rsi
    0x231dfe7: mov    rbx,rdi
    0x231dfea: call   1f764f0 <GameCore::Definition::ResourceCorporation::GetTypeName() const@plt>
    0x231dfef: mov    rdi,rbx
    0x231dff2: mov    rsi,r14
    0x231dff5: mov    rdx,rax
    0x231dff8: add    rsp,0x8
    0x231dffc: pop    rbx
    0x231dffd: pop    r14
    0x231dfff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231dfe0);
}

// XP2 pending 0x231e010
const char * ResourceCorporation::GetTypeName() const {
    /* XP2 assembly
    0x231e010: add    rdi,0x20
    0x231e014: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e010);
}

// XP2 pending 0x2d98840
const char * ResourceCorporation::GetResourceEffectTExt() const {
    /* XP2 assembly
    0x2d98840: push   rbx
    0x2d98841: mov    rbx,rdi
    0x2d98844: add    rbx,0x38
    0x2d98848: mov    rdi,rbx
    0x2d9884b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2d98850: test   al,al
    0x2d98852: je     2d98865
    0x2d98854: mov    rdi,rbx
    0x2d98857: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2d9885c: mov    rdi,rax
    0x2d9885f: pop    rbx
    0x2d98860: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d98865: xor    eax,eax
    0x2d98867: pop    rbx
    0x2d98868: ret
    */
    xp2::unimplemented(0x2d98840);
}

} // namespace GameCore::Definition

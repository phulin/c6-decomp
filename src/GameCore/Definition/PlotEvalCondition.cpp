#include "GameCore/Definition/PlotEvalCondition.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2113000
uint32_t PlotEvalCondition::GetCollectionIndex() const {
    /* XP2 assembly
    0x2113000: mov    eax,DWORD PTR [rdi+0x14]
    0x2113003: ret
    */
    xp2::unimplemented(0x2113000);
}

// XP2 pending 0x2113010
int32_t PlotEvalCondition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2113010: mov    eax,DWORD PTR [rdi+0x10]
    0x2113013: ret
    */
    xp2::unimplemented(0x2113010);
}

// XP2 pending 0x2126b90
const char * PlotEvalCondition::GetPoorTooltipString() const {
    /* XP2 assembly
    0x2126b90: push   rbx
    0x2126b91: mov    rbx,rdi
    0x2126b94: add    rbx,0x40
    0x2126b98: mov    rdi,rbx
    0x2126b9b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2126ba0: test   al,al
    0x2126ba2: je     2126bb5
    0x2126ba4: mov    rdi,rbx
    0x2126ba7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2126bac: mov    rdi,rax
    0x2126baf: pop    rbx
    0x2126bb0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2126bb5: xor    eax,eax
    0x2126bb7: pop    rbx
    0x2126bb8: ret
    */
    xp2::unimplemented(0x2126b90);
}

// XP2 pending 0x2126bc0
int32_t PlotEvalCondition::GetPoorValue() const {
    /* XP2 assembly
    0x2126bc0: mov    eax,DWORD PTR [rdi+0x20]
    0x2126bc3: ret
    */
    xp2::unimplemented(0x2126bc0);
}

// XP2 pending 0x2126cc0
int32_t PlotEvalCondition::GetGoodValue() const {
    /* XP2 assembly
    0x2126cc0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2126cc3: ret
    */
    xp2::unimplemented(0x2126cc0);
}

// XP2 pending 0x2126cd0
const char * PlotEvalCondition::GetGoodTooltipString() const {
    /* XP2 assembly
    0x2126cd0: push   rbx
    0x2126cd1: mov    rbx,rdi
    0x2126cd4: add    rbx,0x30
    0x2126cd8: mov    rdi,rbx
    0x2126cdb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2126ce0: test   al,al
    0x2126ce2: je     2126cf5
    0x2126ce4: mov    rdi,rbx
    0x2126ce7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2126cec: mov    rdi,rax
    0x2126cef: pop    rbx
    0x2126cf0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2126cf5: xor    eax,eax
    0x2126cf7: pop    rbx
    0x2126cf8: ret
    */
    xp2::unimplemented(0x2126cd0);
}

// XP2 pending 0x22050b0
void PlotEvalCondition::SetConditionType(const char * conditionType) {
    /* XP2 assembly
    0x22050b0: push   r14
    0x22050b2: push   rbx
    0x22050b3: push   rax
    0x22050b4: mov    rbx,rsi
    0x22050b7: mov    r14,rdi
    0x22050ba: lea    rdi,[r14+0x28]
    0x22050be: test   rbx,rbx
    0x22050c1: je     22050d5
    0x22050c3: mov    rsi,rbx
    0x22050c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22050cb: mov    rdi,rbx
    0x22050ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22050d3: jmp    22050dc
    0x22050d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22050da: xor    eax,eax
    0x22050dc: mov    DWORD PTR [r14+0x18],eax
    0x22050e0: add    rsp,0x8
    0x22050e4: pop    rbx
    0x22050e5: pop    r14
    0x22050e7: ret
    */
    xp2::unimplemented(0x22050b0);
}

// XP2 pending 0x22050f0
void PlotEvalCondition::SetGoodTooltipString(const char * goodTooltipString) {
    /* XP2 assembly
    0x22050f0: push   r14
    0x22050f2: push   rbx
    0x22050f3: push   rax
    0x22050f4: mov    rbx,rdi
    0x22050f7: test   rsi,rsi
    0x22050fa: je     2205126
    0x22050fc: mov    r14,rsp
    0x22050ff: mov    rdi,r14
    0x2205102: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205107: add    rbx,0x30
    0x220510b: mov    rdi,rbx
    0x220510e: mov    rsi,r14
    0x2205111: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205116: mov    rdi,rsp
    0x2205119: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220511e: add    rsp,0x8
    0x2205122: pop    rbx
    0x2205123: pop    r14
    0x2205125: ret
    0x2205126: add    rbx,0x30
    0x220512a: mov    rdi,rbx
    0x220512d: add    rsp,0x8
    0x2205131: pop    rbx
    0x2205132: pop    r14
    0x2205134: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205139: mov    rbx,rax
    0x220513c: mov    rdi,rsp
    0x220513f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205144: mov    rdi,rbx
    0x2205147: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22050f0);
}

// XP2 pending 0x2205150
void PlotEvalCondition::SetPoorTooltipString(const char * poorTooltipString) {
    /* XP2 assembly
    0x2205150: push   r14
    0x2205152: push   rbx
    0x2205153: push   rax
    0x2205154: mov    rbx,rdi
    0x2205157: test   rsi,rsi
    0x220515a: je     2205186
    0x220515c: mov    r14,rsp
    0x220515f: mov    rdi,r14
    0x2205162: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205167: add    rbx,0x40
    0x220516b: mov    rdi,rbx
    0x220516e: mov    rsi,r14
    0x2205171: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205176: mov    rdi,rsp
    0x2205179: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220517e: add    rsp,0x8
    0x2205182: pop    rbx
    0x2205183: pop    r14
    0x2205185: ret
    0x2205186: add    rbx,0x40
    0x220518a: mov    rdi,rbx
    0x220518d: add    rsp,0x8
    0x2205191: pop    rbx
    0x2205192: pop    r14
    0x2205194: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205199: mov    rbx,rax
    0x220519c: mov    rdi,rsp
    0x220519f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22051a4: mov    rdi,rbx
    0x22051a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205150);
}

// Linux XP2 RVA 0x22415a0
PlotEvalCondition::PlotEvalCondition() = default;

// XP2 pending 0x2241620
void PlotEvalCondition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241620: mov    DWORD PTR [rdi+0x10],esi
    0x2241623: ret
    */
    xp2::unimplemented(0x2241620);
}

// XP2 pending 0x2241630
void PlotEvalCondition::SetGoodValue(int32_t goodValue) {
    /* XP2 assembly
    0x2241630: mov    DWORD PTR [rdi+0x1c],esi
    0x2241633: ret
    */
    xp2::unimplemented(0x2241630);
}

// XP2 pending 0x2241640
void PlotEvalCondition::SetPoorValue(int32_t poorValue) {
    /* XP2 assembly
    0x2241640: mov    DWORD PTR [rdi+0x20],esi
    0x2241643: ret
    */
    xp2::unimplemented(0x2241640);
}

// XP2 pending 0x2241650
void PlotEvalCondition::SetValue(int32_t value) {
    /* XP2 assembly
    0x2241650: mov    DWORD PTR [rdi+0x24],esi
    0x2241653: ret
    */
    xp2::unimplemented(0x2241650);
}

// Linux XP2 RVA 0x227e820
// Linux XP2 RVA 0x227e860
PlotEvalCondition::~PlotEvalCondition() = default;

// XP2 pending 0x22ef000
void PlotEvalCondition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ef000: mov    DWORD PTR [rdi+0x14],esi
    0x22ef003: ret
    */
    xp2::unimplemented(0x22ef000);
}

// XP2 pending 0x22ef520
uint32_t PlotEvalCondition::GetTypeHash() const {
    /* XP2 assembly
    0x22ef520: mov    eax,DWORD PTR [rdi+0x18]
    0x22ef523: ret
    */
    xp2::unimplemented(0x22ef520);
}

// XP2 pending 0x231d410
void PlotEvalCondition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d410: push   r14
    0x231d412: push   rbx
    0x231d413: push   rax
    0x231d414: mov    r14,rsi
    0x231d417: mov    rbx,rdi
    0x231d41a: call   1ec0960 <GameCore::Definition::PlotEvalCondition::GetTypeName() const@plt>
    0x231d41f: mov    rdi,rbx
    0x231d422: mov    rsi,r14
    0x231d425: mov    rdx,rax
    0x231d428: add    rsp,0x8
    0x231d42c: pop    rbx
    0x231d42d: pop    r14
    0x231d42f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d410);
}

// XP2 pending 0x231d440
const char * PlotEvalCondition::GetTypeName() const {
    /* XP2 assembly
    0x231d440: add    rdi,0x28
    0x231d444: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231d440);
}

} // namespace GameCore::Definition

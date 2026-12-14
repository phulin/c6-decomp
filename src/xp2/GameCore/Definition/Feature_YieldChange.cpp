#include "xp2/GameCore/Definition/Feature_YieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21d6760
const GameCore::Definition::Yield * Feature_YieldChange::GetYieldReference() const {
    /* XP2 assembly
    0x21d6760: mov    rax,QWORD PTR [rdi+0x38]
    0x21d6764: ret
    */
    xp2::unimplemented(0x21d6760);
}

// XP2 pending 0x21f9800
void Feature_YieldChange::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9800: push   r14
    0x21f9802: push   rbx
    0x21f9803: push   rax
    0x21f9804: mov    rbx,rsi
    0x21f9807: mov    r14,rdi
    0x21f980a: lea    rdi,[r14+0x28]
    0x21f980e: test   rbx,rbx
    0x21f9811: je     21f9825
    0x21f9813: mov    rsi,rbx
    0x21f9816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f981b: mov    rdi,rbx
    0x21f981e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9823: jmp    21f982c
    0x21f9825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f982a: xor    eax,eax
    0x21f982c: mov    DWORD PTR [r14+0x18],eax
    0x21f9830: add    rsp,0x8
    0x21f9834: pop    rbx
    0x21f9835: pop    r14
    0x21f9837: ret
    */
    xp2::unimplemented(0x21f9800);
}

// XP2 pending 0x21f9840
void Feature_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f9840: push   r14
    0x21f9842: push   rbx
    0x21f9843: push   rax
    0x21f9844: mov    rbx,rsi
    0x21f9847: mov    r14,rdi
    0x21f984a: lea    rdi,[r14+0x30]
    0x21f984e: test   rbx,rbx
    0x21f9851: je     21f9865
    0x21f9853: mov    rsi,rbx
    0x21f9856: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f985b: mov    rdi,rbx
    0x21f985e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9863: jmp    21f986c
    0x21f9865: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f986a: xor    eax,eax
    0x21f986c: mov    DWORD PTR [r14+0x1c],eax
    0x21f9870: add    rsp,0x8
    0x21f9874: pop    rbx
    0x21f9875: pop    r14
    0x21f9877: ret
    */
    xp2::unimplemented(0x21f9840);
}

// XP2 pending 0x2234ed0
Feature_YieldChange::Feature_YieldChange() {
    /* XP2 assembly
    0x2234ed0: push   r15
    0x2234ed2: push   r14
    0x2234ed4: push   rbx
    0x2234ed5: mov    rbx,rdi
    0x2234ed8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234edd: mov    rax,QWORD PTR [rip+0x18eb92c]        # 3b20810 <vtable for GameCore::Definition::Feature_YieldChange+0xfb868>
    0x2234ee4: add    rax,0x10
    0x2234ee8: mov    QWORD PTR [rbx],rax
    0x2234eeb: lea    r14,[rbx+0x28]
    0x2234eef: mov    rdi,r14
    0x2234ef2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234ef7: lea    rdi,[rbx+0x30]
    0x2234efb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234f00: pop    rbx
    0x2234f01: pop    r14
    0x2234f03: pop    r15
    0x2234f05: ret
    0x2234f06: mov    r15,rax
    0x2234f09: mov    rdi,r14
    0x2234f0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2234f11: jmp    2234f16
    0x2234f13: mov    r15,rax
    0x2234f16: mov    rdi,rbx
    0x2234f19: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234f1e: mov    rdi,r15
    0x2234f21: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2234ed0);
}

// XP2 pending 0x2234f30
void Feature_YieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2234f30: mov    DWORD PTR [rdi+0x10],esi
    0x2234f33: ret
    */
    xp2::unimplemented(0x2234f30);
}

// XP2 pending 0x2234f40
void Feature_YieldChange::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x2234f40: mov    DWORD PTR [rdi+0x20],esi
    0x2234f43: ret
    */
    xp2::unimplemented(0x2234f40);
}

// XP2 pending 0x227c040
// XP2 pending 0x227c070
Feature_YieldChange::~Feature_YieldChange() {
    /* XP2 assembly
    0x227c040: push   rbx
    0x227c041: mov    rbx,rdi
    0x227c044: mov    rax,QWORD PTR [rip+0x18a47c5]        # 3b20810 <vtable for GameCore::Definition::Feature_YieldChange+0xfb868>
    0x227c04b: add    rax,0x10
    0x227c04f: mov    QWORD PTR [rbx],rax
    0x227c052: lea    rdi,[rbx+0x30]
    0x227c056: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c05b: lea    rdi,[rbx+0x28]
    0x227c05f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c064: mov    rdi,rbx
    0x227c067: pop    rbx
    0x227c068: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c070: push   rbx
    0x227c071: mov    rbx,rdi
    0x227c074: call   1e9a270 <GameCore::Definition::Feature_YieldChange::~Feature_YieldChange()@plt>
    0x227c079: mov    rdi,rbx
    0x227c07c: pop    rbx
    0x227c07d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c040);
}

// XP2 pending 0x2293650
int32_t Feature_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2293650: mov    eax,DWORD PTR [rdi+0x10]
    0x2293653: ret
    */
    xp2::unimplemented(0x2293650);
}

// XP2 pending 0x2293a40
void Feature_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2293a40: mov    QWORD PTR [rdi+0x38],rsi
    0x2293a44: ret
    */
    xp2::unimplemented(0x2293a40);
}

// XP2 pending 0x22cd270
void Feature_YieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cd270: mov    DWORD PTR [rdi+0x14],esi
    0x22cd273: ret
    */
    xp2::unimplemented(0x22cd270);
}

// XP2 pending 0x231c070
void Feature_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c070: ret
    */
    xp2::unimplemented(0x231c070);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/District_TradeRouteYield.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5a70
void District_TradeRouteYield::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5a70: add    rdi,0x28
    0x21f5a74: test   rsi,rsi
    0x21f5a77: je     21f5a7e
    0x21f5a79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5a7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5a70);
}

// XP2 pending 0x21f5a90
void District_TradeRouteYield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f5a90: add    rdi,0x30
    0x21f5a94: test   rsi,rsi
    0x21f5a97: je     21f5a9e
    0x21f5a99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5a9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5a90);
}

// XP2 pending 0x2230b90
District_TradeRouteYield::District_TradeRouteYield() {
    /* XP2 assembly
    0x2230b90: push   r15
    0x2230b92: push   r14
    0x2230b94: push   rbx
    0x2230b95: mov    rbx,rdi
    0x2230b98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2230b9d: mov    rax,QWORD PTR [rip+0x18ddb94]        # 3b0e738 <vtable for GameCore::Definition::District_TradeRouteYield+0xe9d50>
    0x2230ba4: add    rax,0x10
    0x2230ba8: mov    QWORD PTR [rbx],rax
    0x2230bab: lea    r14,[rbx+0x28]
    0x2230baf: mov    rdi,r14
    0x2230bb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230bb7: lea    rdi,[rbx+0x30]
    0x2230bbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230bc0: pop    rbx
    0x2230bc1: pop    r14
    0x2230bc3: pop    r15
    0x2230bc5: ret
    0x2230bc6: mov    r15,rax
    0x2230bc9: mov    rdi,r14
    0x2230bcc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230bd1: jmp    2230bd6
    0x2230bd3: mov    r15,rax
    0x2230bd6: mov    rdi,rbx
    0x2230bd9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2230bde: mov    rdi,r15
    0x2230be1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2230b90);
}

// XP2 pending 0x2230bf0
void District_TradeRouteYield::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2230bf0: mov    DWORD PTR [rdi+0x10],esi
    0x2230bf3: ret
    */
    xp2::unimplemented(0x2230bf0);
}

// XP2 pending 0x2230c00
void District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination) {
    /* XP2 assembly
    0x2230c00: movss  DWORD PTR [rdi+0x18],xmm0
    0x2230c05: ret
    */
    xp2::unimplemented(0x2230c00);
}

// XP2 pending 0x2230c10
void District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination) {
    /* XP2 assembly
    0x2230c10: movss  DWORD PTR [rdi+0x1c],xmm0
    0x2230c15: ret
    */
    xp2::unimplemented(0x2230c10);
}

// XP2 pending 0x2230c20
void District_TradeRouteYield::SetYieldChangeAsOrigin(float yieldChangeAsOrigin) {
    /* XP2 assembly
    0x2230c20: movss  DWORD PTR [rdi+0x20],xmm0
    0x2230c25: ret
    */
    xp2::unimplemented(0x2230c20);
}

// XP2 pending 0x227b280
// XP2 pending 0x227b2b0
District_TradeRouteYield::~District_TradeRouteYield() {
    /* XP2 assembly
    0x227b280: push   rbx
    0x227b281: mov    rbx,rdi
    0x227b284: mov    rax,QWORD PTR [rip+0x18934ad]        # 3b0e738 <vtable for GameCore::Definition::District_TradeRouteYield+0xe9d50>
    0x227b28b: add    rax,0x10
    0x227b28f: mov    QWORD PTR [rbx],rax
    0x227b292: lea    rdi,[rbx+0x30]
    0x227b296: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b29b: lea    rdi,[rbx+0x28]
    0x227b29f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b2a4: mov    rdi,rbx
    0x227b2a7: pop    rbx
    0x227b2a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b2b0: push   rbx
    0x227b2b1: mov    rbx,rdi
    0x227b2b4: call   1f6f6b0 <GameCore::Definition::District_TradeRouteYield::~District_TradeRouteYield()@plt>
    0x227b2b9: mov    rdi,rbx
    0x227b2bc: pop    rbx
    0x227b2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227b280);
}

// XP2 pending 0x228f650
int32_t District_TradeRouteYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228f650: mov    eax,DWORD PTR [rdi+0x10]
    0x228f653: ret
    */
    xp2::unimplemented(0x228f650);
}

// XP2 pending 0x228fc70
void District_TradeRouteYield::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fc70: mov    QWORD PTR [rdi+0x38],rsi
    0x228fc74: ret
    */
    xp2::unimplemented(0x228fc70);
}

// XP2 pending 0x228fca0
void District_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228fca0: mov    QWORD PTR [rdi+0x40],rsi
    0x228fca4: ret
    */
    xp2::unimplemented(0x228fca0);
}

// XP2 pending 0x22c4250
void District_TradeRouteYield::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c4250: mov    DWORD PTR [rdi+0x14],esi
    0x22c4253: ret
    */
    xp2::unimplemented(0x22c4250);
}

// XP2 pending 0x231bad0
void District_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bad0: ret
    */
    xp2::unimplemented(0x231bad0);
}

} // namespace xp2::GameCore::Definition

#include "xp2/GameCore/Definition/Resource_TradeRouteYield.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216500
void Resource_TradeRouteYield::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216500: add    rdi,0x20
    0x2216504: test   rsi,rsi
    0x2216507: je     221650e
    0x2216509: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221650e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216500);
}

// XP2 pending 0x2216520
void Resource_TradeRouteYield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2216520: add    rdi,0x28
    0x2216524: test   rsi,rsi
    0x2216527: je     221652e
    0x2216529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221652e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216520);
}

// XP2 pending 0x226cda0
Resource_TradeRouteYield::Resource_TradeRouteYield() {
    /* XP2 assembly
    0x226cda0: push   r15
    0x226cda2: push   r14
    0x226cda4: push   rbx
    0x226cda5: mov    rbx,rdi
    0x226cda8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cdad: mov    rax,QWORD PTR [rip+0x18abb74]        # 3b18928 <vtable for GameCore::Definition::Resource_TradeRouteYield+0xf1640>
    0x226cdb4: add    rax,0x10
    0x226cdb8: mov    QWORD PTR [rbx],rax
    0x226cdbb: lea    r14,[rbx+0x20]
    0x226cdbf: mov    rdi,r14
    0x226cdc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cdc7: lea    rdi,[rbx+0x28]
    0x226cdcb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cdd0: pop    rbx
    0x226cdd1: pop    r14
    0x226cdd3: pop    r15
    0x226cdd5: ret
    0x226cdd6: mov    r15,rax
    0x226cdd9: mov    rdi,r14
    0x226cddc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226cde1: jmp    226cde6
    0x226cde3: mov    r15,rax
    0x226cde6: mov    rdi,rbx
    0x226cde9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226cdee: mov    rdi,r15
    0x226cdf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226cda0);
}

// XP2 pending 0x226ce00
void Resource_TradeRouteYield::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226ce00: mov    DWORD PTR [rdi+0x10],esi
    0x226ce03: ret
    */
    xp2::unimplemented(0x226ce00);
}

// XP2 pending 0x226ce10
void Resource_TradeRouteYield::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x226ce10: mov    DWORD PTR [rdi+0x18],esi
    0x226ce13: ret
    */
    xp2::unimplemented(0x226ce10);
}

// XP2 pending 0x227fee0
// XP2 pending 0x227ff10
Resource_TradeRouteYield::~Resource_TradeRouteYield() {
    /* XP2 assembly
    0x227fee0: push   rbx
    0x227fee1: mov    rbx,rdi
    0x227fee4: mov    rax,QWORD PTR [rip+0x1898a3d]        # 3b18928 <vtable for GameCore::Definition::Resource_TradeRouteYield+0xf1640>
    0x227feeb: add    rax,0x10
    0x227feef: mov    QWORD PTR [rbx],rax
    0x227fef2: lea    rdi,[rbx+0x28]
    0x227fef6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fefb: lea    rdi,[rbx+0x20]
    0x227feff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff04: mov    rdi,rbx
    0x227ff07: pop    rbx
    0x227ff08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ff10: push   rbx
    0x227ff11: mov    rbx,rdi
    0x227ff14: call   1e169e0 <GameCore::Definition::Resource_TradeRouteYield::~Resource_TradeRouteYield()@plt>
    0x227ff19: mov    rdi,rbx
    0x227ff1c: pop    rbx
    0x227ff1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fee0);
}

// XP2 pending 0x22ff0f0
void Resource_TradeRouteYield::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ff0f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ff0f3: ret
    */
    xp2::unimplemented(0x22ff0f0);
}

// XP2 pending 0x231df50
void Resource_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df50: ret
    */
    xp2::unimplemented(0x231df50);
}

// XP2 pending 0x231fde0
int32_t Resource_TradeRouteYield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x231fde0: mov    eax,DWORD PTR [rdi+0x10]
    0x231fde3: ret
    */
    xp2::unimplemented(0x231fde0);
}

// XP2 pending 0x23205a0
void Resource_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23205a0: mov    QWORD PTR [rdi+0x30],rsi
    0x23205a4: ret
    */
    xp2::unimplemented(0x23205a0);
}

} // namespace xp2::GameCore::Definition

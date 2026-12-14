#include "GameCore/Definition/Resource_TradeRouteYield.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x226cda0
Resource_TradeRouteYield::Resource_TradeRouteYield() = default;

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

// Linux XP2 RVA 0x227fee0
// Linux XP2 RVA 0x227ff10
Resource_TradeRouteYield::~Resource_TradeRouteYield() = default;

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

} // namespace GameCore::Definition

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

// Linux XP2 RVA 0x227fee0
// Linux XP2 RVA 0x227ff10
Resource_TradeRouteYield::~Resource_TradeRouteYield() = default;

// XP2 pending 0x231df50
void Resource_TradeRouteYield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231df50: ret
    */
    xp2::unimplemented(0x231df50);
}

} // namespace GameCore::Definition

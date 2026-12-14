#include "xp2/GameCore/AI/Trade/TradeAiRecruiter.hpp"

namespace xp2::GameCore::AI::Trade {

// XP2 pending 0x21b6ed0
TradeAiRecruiter::TradeAiRecruiter() {
    /* XP2 assembly
    0x21b6ed0: push   rbx
    0x21b6ed1: mov    rbx,rdi
    0x21b6ed4: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x21b6ed9: mov    rax,QWORD PTR [rip+0x19502b0]        # 3b07190 <vtable for GameCore::AI::Trade::TradeAiRecruiter+0xe5348>
    0x21b6ee0: add    rax,0x10
    0x21b6ee4: mov    QWORD PTR [rbx],rax
    0x21b6ee7: pop    rbx
    0x21b6ee8: ret
    */
    xp2::unimplemented(0x21b6ed0);
}

// XP2 pending 0x21b6ff0
bool TradeAiRecruiter::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x21b6ff0: push   r15
    0x21b6ff2: push   r14
    0x21b6ff4: push   rbx
    0x21b6ff5: mov    r14,rsi
    0x21b6ff8: mov    rdi,r14
    0x21b6ffb: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b7000: mov    rbx,rax
    0x21b7003: jmp    21b7014
    0x21b7005: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7010: add    rbx,0x8
    0x21b7014: mov    rdi,r14
    0x21b7017: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b701c: cmp    rbx,rax
    0x21b701f: je     21b706c
    0x21b7021: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21b7026: mov    r15,rax
    0x21b7029: mov    rdi,QWORD PTR [rbx]
    0x21b702c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21b7031: mov    rdi,r15
    0x21b7034: mov    esi,eax
    0x21b7036: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21b703b: mov    rdi,rax
    0x21b703e: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x21b7043: test   al,al
    0x21b7045: je     21b705b
    0x21b7047: mov    rdi,QWORD PTR [rbx]
    0x21b704a: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x21b704f: mov    rdi,rax
    0x21b7052: call   1e50bc0 <GameCore::Unit::Trade::IsOnActiveRoute() const@plt>
    0x21b7057: test   al,al
    0x21b7059: je     21b7010
    0x21b705b: mov    rsi,rbx
    0x21b705e: lea    rbx,[rbx-0x8]
    0x21b7062: mov    rdi,r14
    0x21b7065: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x21b706a: jmp    21b7010
    0x21b706c: mov    rdi,r14
    0x21b706f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b7074: test   eax,eax
    0x21b7076: setne  al
    0x21b7079: pop    rbx
    0x21b707a: pop    r14
    0x21b707c: pop    r15
    0x21b707e: ret
    */
    xp2::unimplemented(0x21b6ff0);
}

} // namespace xp2::GameCore::AI::Trade

#include "GameCore/AI/Operation/TeamDefinition.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215ce90
TeamDefinition::TeamDefinition()
    : MinUnits(-1), MaxUnits(-1), StrengthAdvantage(0), OngoingStrengthAdvantage(0),
      SafeRallyPoint(false), ConditionHash(UINT32_MAX) {}

// XP2 pending 0x2168ba0
TeamDefinition::TeamDefinition(GameCore::AI::Operation::TeamDefinition &&) {
    /* XP2 assembly
    0x2168ba0: mov    rax,QWORD PTR [rsi+0x10]
    0x2168ba4: mov    QWORD PTR [rdi+0x10],rax
    0x2168ba8: movups xmm0,XMMWORD PTR [rsi]
    0x2168bab: movups XMMWORD PTR [rdi],xmm0
    0x2168bae: add    rdi,0x18
    0x2168bb2: add    rsi,0x18
    0x2168bb6: jmp    1f5f980 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    xp2::unimplemented(0x2168ba0);
}

// XP2 pending 0x2169260
TeamDefinition::TeamDefinition(const GameCore::AI::Operation::TeamDefinition &) {
    /* XP2 assembly
    0x2169260: mov    rax,QWORD PTR [rsi+0x10]
    0x2169264: mov    QWORD PTR [rdi+0x10],rax
    0x2169268: movups xmm0,XMMWORD PTR [rsi]
    0x216926b: movups XMMWORD PTR [rdi],xmm0
    0x216926e: add    rdi,0x18
    0x2169272: add    rsi,0x18
    0x2169276: jmp    1e02840 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    xp2::unimplemented(0x2169260);
}

} // namespace GameCore::AI::Operation

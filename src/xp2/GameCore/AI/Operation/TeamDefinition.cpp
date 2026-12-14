#include "xp2/GameCore/AI/Operation/TeamDefinition.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x21592b0
TeamDefinition::~TeamDefinition() {
    /* XP2 assembly
    0x21592b0: add    rdi,0x18
    0x21592b4: jmp    1e8b260 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x21592b0);
}

// XP2 pending 0x215ce90
TeamDefinition::TeamDefinition() {
    /* XP2 assembly
    0x215ce90: mov    QWORD PTR [rdi],0xffffffffffffffff
    0x215ce97: mov    BYTE PTR [rdi+0x10],0x0
    0x215ce9b: mov    QWORD PTR [rdi+0x8],0x0
    0x215cea3: mov    DWORD PTR [rdi+0x14],0xffffffff
    0x215ceaa: add    rdi,0x18
    0x215ceae: jmp    1f75900 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x215ce90);
}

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

} // namespace xp2::GameCore::AI::Operation

#include "xp2/GameCore/Pathfinder/ResultNodeArray.hpp"

namespace xp2::GameCore::Pathfinder {

// XP2 pending 0x26b0da0
ResultNodeArray::ResultNodeArray() {
    /* XP2 assembly
    0x26b0da0: jmp    1e3d090 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b0da0);
}

// XP2 pending 0x29436d0
GameCore::Pathfinder::ResultNodeArray & ResultNodeArray::operator=(GameCore::Pathfinder::ResultNodeArray &&) {
    /* XP2 assembly
    0x29436d0: push   rbx
    0x29436d1: mov    rbx,rdi
    0x29436d4: call   1eef280 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x29436d9: mov    rax,rbx
    0x29436dc: pop    rbx
    0x29436dd: ret
    */
    xp2::unimplemented(0x29436d0);
}

// XP2 pending 0x2a53a30
xp2::Type<"AutoVariableString"> ResultNodeArray::toString() const {
    /* XP2 assembly
    0x2a53a30: push   r14
    0x2a53a32: push   rbx
    0x2a53a33: push   rax
    0x2a53a34: mov    r14,rsi
    0x2a53a37: mov    rbx,rdi
    0x2a53a3a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a53a3f: mov    rdi,rbx
    0x2a53a42: mov    rsi,r14
    0x2a53a45: call   1ee59d0 <AutoVariableString& AutoVariable::toStringVec<GameCore::Pathfinder::ResultNodeArray>(AutoVariableString&, GameCore::Pathfinder::ResultNodeArray const&)@plt>
    0x2a53a4a: mov    rax,rbx
    0x2a53a4d: add    rsp,0x8
    0x2a53a51: pop    rbx
    0x2a53a52: pop    r14
    0x2a53a54: ret
    0x2a53a55: mov    r14,rax
    0x2a53a58: mov    rdi,rbx
    0x2a53a5b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a53a60: mov    rdi,r14
    0x2a53a63: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a53a30);
}

// XP2 pending 0x2c04f80
ResultNodeArray::ResultNodeArray(const GameCore::Pathfinder::ResultNodeArray &) {
    /* XP2 assembly
    0x2c04f80: jmp    1e64a60 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    xp2::unimplemented(0x2c04f80);
}

} // namespace xp2::GameCore::Pathfinder

#include "xp2/GameCore/City/Growth.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x288c220
void Growth::RestoreVisualState() {
    /* XP2 assembly
    0x288c220: jmp    1ebcf60 <GameCore::City::Growth::BroadcastPopulationChange()@plt>
    */
    xp2::unimplemented(0x288c220);
}

// XP2 pending 0x288c230
xp2::Type<"AutoVariableString"> Growth::toString() const {
    /* XP2 assembly
    0x288c230: push   rbp
    0x288c231: push   r14
    0x288c233: push   rbx
    0x288c234: sub    rsp,0x10
    0x288c238: mov    rbx,rsi
    0x288c23b: mov    r14,rdi
    0x288c23e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x288c243: mov    esi,0x40
    0x288c248: mov    rdi,r14
    0x288c24b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x288c250: mov    rdi,rbx
    0x288c253: sub    rdi,0xffffffffffffff80
    0x288c257: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x288c25c: mov    ebp,eax
    0x288c25e: mov    rdi,rsp
    0x288c261: mov    esi,0x64
    0x288c266: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x288c26b: lea    rsi,[rbx+0x84]
    0x288c272: lea    rdi,[rsp+0x8]
    0x288c277: mov    rdx,rsp
    0x288c27a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x288c27f: lea    rdi,[rsp+0x8]
    0x288c284: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x288c289: mov    ecx,eax
    0x288c28b: lea    rsi,[rip+0x696754]        # 2f229e6 <typeinfo name for GameCore::City::Growth::GetAmenitiesFromLuxuries() const::$_0+0x1b6>
    0x288c292: xor    eax,eax
    0x288c294: mov    rdi,r14
    0x288c297: mov    edx,ebp
    0x288c299: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x288c29e: lea    rsi,[rip+0x696767]        # 2f22a0c <typeinfo name for GameCore::City::Growth::GetAmenitiesFromLuxuries() const::$_0+0x1dc>
    0x288c2a5: mov    rdi,r14
    0x288c2a8: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x288c2ad: add    rbx,0x8
    0x288c2b1: mov    rdi,r14
    0x288c2b4: mov    rsi,rbx
    0x288c2b7: call   1eb2630 <AutoVariableString& operator<< <GameCore::City::FeatureAppealModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::FeatureAppealModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x288c2bc: mov    rax,r14
    0x288c2bf: add    rsp,0x10
    0x288c2c3: pop    rbx
    0x288c2c4: pop    r14
    0x288c2c6: pop    rbp
    0x288c2c7: ret
    0x288c2c8: jmp    288c2ca
    0x288c2ca: mov    rbx,rax
    0x288c2cd: mov    rdi,r14
    0x288c2d0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288c2d5: mov    rdi,rbx
    0x288c2d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x288c230);
}

} // namespace xp2::GameCore::City

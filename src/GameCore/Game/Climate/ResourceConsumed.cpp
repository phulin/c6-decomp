#include "GameCore/Game/Climate/ResourceConsumed.hpp"

namespace GameCore::Game::Climate {

// XP2 pending 0x2974fe0
AutoVariableString ResourceConsumed::toString() const {
    /* XP2 assembly
    0x2974fe0: push   rbp
    0x2974fe1: push   r15
    0x2974fe3: push   r14
    0x2974fe5: push   rbx
    0x2974fe6: push   rax
    0x2974fe7: mov    rbx,rsi
    0x2974fea: mov    r14,rdi
    0x2974fed: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2974ff2: mov    esi,0x100
    0x2974ff7: mov    rdi,r14
    0x2974ffa: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2974fff: mov    r15d,DWORD PTR [rbx]
    0x2975002: mov    ebp,DWORD PTR [rbx+0x4]
    0x2975005: add    rbx,0x8
    0x2975009: mov    rdi,rbx
    0x297500c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2975011: mov    ebx,eax
    0x2975013: lea    rsi,[rip+0x5c2017]        # 2f37031 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x7f1>
    0x297501a: xor    eax,eax
    0x297501c: mov    rdi,r14
    0x297501f: mov    edx,r15d
    0x2975022: mov    ecx,ebp
    0x2975024: mov    r8d,ebx
    0x2975027: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x297502c: mov    rax,r14
    0x297502f: add    rsp,0x8
    0x2975033: pop    rbx
    0x2975034: pop    r14
    0x2975036: pop    r15
    0x2975038: pop    rbp
    0x2975039: ret
    0x297503a: mov    rbx,rax
    0x297503d: mov    rdi,r14
    0x2975040: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2975045: mov    rdi,rbx
    0x2975048: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2974fe0);
}

// Linux XP2 RVA 0x273a1a0
ResourceConsumed::ResourceConsumed() : weighted_q8(0), turn_weighted_q8(0), amount_q8(0), turn_amount_q8(0) {}

ResourceConsumed::ResourceConsumed(std::int32_t player, std::int32_t type, std::int32_t weighted,
                 std::int32_t turn_weighted, std::int32_t raw, std::int32_t turn_raw)
    : owner(player), resource(type), weighted_q8(weighted), turn_weighted_q8(turn_weighted),
      amount_q8(raw), turn_amount_q8(turn_raw) {}

} // namespace GameCore::Game::Climate

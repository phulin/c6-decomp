#include "xp2/GameCore/Player/DiplomaticModifierTracker.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ac9cd0
DiplomaticModifierTracker::~DiplomaticModifierTracker() {
    /* XP2 assembly
    0x2ac9cd0: add    rdi,0x10
    0x2ac9cd4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2ac9cd0);
}

// XP2 pending 0x2adae60
xp2::Type<"AutoVariableString"> DiplomaticModifierTracker::toString() const {
    /* XP2 assembly
    0x2adae60: push   r15
    0x2adae62: push   r14
    0x2adae64: push   r12
    0x2adae66: push   rbx
    0x2adae67: push   rax
    0x2adae68: mov    rbx,rsi
    0x2adae6b: mov    r14,rdi
    0x2adae6e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2adae73: mov    esi,0x100
    0x2adae78: mov    rdi,r14
    0x2adae7b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2adae80: lea    rdi,[rbx+0x10]
    0x2adae84: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adae89: mov    r15,rax
    0x2adae8c: cmp    BYTE PTR [rbx],0x0
    0x2adae8f: lea    rax,[rip+0x322d50]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x2adae96: lea    r12,[rip+0x33be44]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x2adae9d: cmove  r12,rax
    0x2adaea1: add    rbx,0x4
    0x2adaea5: mov    rdi,rbx
    0x2adaea8: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adaead: cvtss2sd xmm0,xmm0
    0x2adaeb1: lea    rsi,[rip+0x482660]        # 2f5d518 <Serialization::CurrentVersion+0x1c>
    0x2adaeb8: mov    al,0x1
    0x2adaeba: mov    rdi,r14
    0x2adaebd: mov    rdx,r15
    0x2adaec0: mov    rcx,r12
    0x2adaec3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2adaec8: mov    rax,r14
    0x2adaecb: add    rsp,0x8
    0x2adaecf: pop    rbx
    0x2adaed0: pop    r12
    0x2adaed2: pop    r14
    0x2adaed4: pop    r15
    0x2adaed6: ret
    0x2adaed7: mov    rbx,rax
    0x2adaeda: mov    rdi,r14
    0x2adaedd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2adaee2: mov    rdi,rbx
    0x2adaee5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2adae60);
}

} // namespace xp2::GameCore::Player

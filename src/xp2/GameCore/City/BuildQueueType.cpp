#include "xp2/GameCore/City/BuildQueueType.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x270bae0
GameCore::City::BuildQueueType & BuildQueueType::operator=(const GameCore::City::BuildQueueType &) {
    /* XP2 assembly
    0x270bae0: push   rbx
    0x270bae1: mov    rbx,rdi
    0x270bae4: call   1e54c60 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::operator=(GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> const&)@plt>
    0x270bae9: mov    rax,rbx
    0x270baec: pop    rbx
    0x270baed: ret
    */
    xp2::unimplemented(0x270bae0);
}

// XP2 pending 0x270bbc0
BuildQueueType::BuildQueueType() {
    /* XP2 assembly
    0x270bbc0: jmp    1f3b0c0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::Queue()@plt>
    */
    xp2::unimplemented(0x270bbc0);
}

// XP2 pending 0x285f3c0
GameCore::City::BuildQueueType & BuildQueueType::operator=(GameCore::City::BuildQueueType &&) {
    /* XP2 assembly
    0x285f3c0: push   rbx
    0x285f3c1: mov    rbx,rdi
    0x285f3c4: call   1ecf550 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::operator=(GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>&&)@plt>
    0x285f3c9: mov    rax,rbx
    0x285f3cc: pop    rbx
    0x285f3cd: ret
    */
    xp2::unimplemented(0x285f3c0);
}

// XP2 pending 0x28607e0
xp2::Type<"AutoVariableString"> BuildQueueType::toString() const {
    /* XP2 assembly
    0x28607e0: push   r14
    0x28607e2: push   rbx
    0x28607e3: push   rax
    0x28607e4: mov    r14,rsi
    0x28607e7: mov    rbx,rdi
    0x28607ea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28607ef: mov    esi,0x20
    0x28607f4: mov    rdi,rbx
    0x28607f7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28607fc: mov    rdi,r14
    0x28607ff: call   1e9c2c0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::GetSize() const@plt>
    0x2860804: mov    ecx,eax
    0x2860806: lea    rsi,[rip+0x6c092c]        # 2f21139 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xbc9>
    0x286080d: xor    eax,eax
    0x286080f: mov    rdi,rbx
    0x2860812: mov    edx,ecx
    0x2860814: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2860819: mov    rax,rbx
    0x286081c: add    rsp,0x8
    0x2860820: pop    rbx
    0x2860821: pop    r14
    0x2860823: ret
    0x2860824: mov    r14,rax
    0x2860827: mov    rdi,rbx
    0x286082a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286082f: mov    rdi,r14
    0x2860832: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28607e0);
}

} // namespace xp2::GameCore::City

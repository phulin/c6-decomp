#include "GameCore/AI/TargetList.hpp"

#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x20def50
unsigned int TargetList::size() const {
    return unsigned(m_targets.size());
}

// Linux XP2 RVA 0x20e2eb0
TargetList::const_iterator TargetList::begin() const { return m_targets.data(); }

// Linux XP2 RVA 0x20e2ec0
TargetList::const_iterator TargetList::end() const { return m_targets.data() + m_targets.size(); }

// XP2 pending 0x21a8680
AutoVariableString TargetList::toString() const {
    /* XP2 assembly
    0x21a8680: push   r14
    0x21a8682: push   rbx
    0x21a8683: push   rax
    0x21a8684: mov    r14,rsi
    0x21a8687: mov    rbx,rdi
    0x21a868a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21a868f: mov    esi,0x40
    0x21a8694: mov    rdi,rbx
    0x21a8697: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21a869c: add    r14,0x8
    0x21a86a0: mov    rdi,r14
    0x21a86a3: call   1e74d70 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a86a8: mov    ecx,eax
    0x21a86aa: lea    rsi,[rip+0xc887e7]        # 2e30e98 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xf8>
    0x21a86b1: xor    eax,eax
    0x21a86b3: mov    rdi,rbx
    0x21a86b6: mov    edx,ecx
    0x21a86b8: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21a86bd: mov    rdi,rbx
    0x21a86c0: mov    rsi,r14
    0x21a86c3: call   1ea7430 <AutoVariableString& operator<< <GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21a86c8: mov    rax,rbx
    0x21a86cb: add    rsp,0x8
    0x21a86cf: pop    rbx
    0x21a86d0: pop    r14
    0x21a86d2: ret
    0x21a86d3: mov    r14,rax
    0x21a86d6: mov    rdi,rbx
    0x21a86d9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21a86de: mov    rdi,r14
    0x21a86e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21a8680);
}

// Linux XP2 RVA 0x21a8c80
TargetList::TargetList() = default;

// Linux XP2 RVA 0x21a8cc0 (deleting destructor)
// Linux XP2 RVA 0x21a8ca0
TargetList::~TargetList() = default;

// Linux XP2 RVA 0x21a8ce0
TargetList::TargetList(TargetList&& rhs) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x21a8d30
TargetList& TargetList::operator=(TargetList&& rhs) {
    if (this != &rhs) m_targets = std::move(rhs.m_targets);
    return *this;
}

// Linux XP2 RVA 0x21ac5f0
void TargetList::reserve(unsigned int elements) {
    m_targets.reserve(elements);
}

// Linux XP2 RVA 0x21ac690
void TargetList::clear() {
    m_targets.clear();
}

// Linux XP2 RVA 0x21ac990
void TargetList::push_back(GameCore::AI::AiTarget & target) {
    m_targets.push_back(target);
}

// Linux XP2 RVA 0x21acb30
TargetList::iterator TargetList::begin() {
    return m_targets.data();
}

// Linux XP2 RVA 0x21acb40
TargetList::iterator TargetList::end() {
    return m_targets.data() + m_targets.size();
}

// XP2 pending 0x21ad8c0
GameCore::AI::TargetList & TargetList::operator=(const GameCore::AI::TargetList & rhs) {
    /* XP2 assembly
    0x21ad8c0: push   rbx
    0x21ad8c1: mov    rbx,rdi
    0x21ad8c4: lea    rdi,[rbx+0x8]
    0x21ad8c8: add    rsi,0x8
    0x21ad8cc: call   1e5b2f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21ad8d1: mov    rax,rbx
    0x21ad8d4: pop    rbx
    0x21ad8d5: ret
    */
    xp2::unimplemented(0x21ad8c0);
}

// XP2 pending 0x26f4a90
const GameCore::AI::AiTarget & TargetList::operator[](unsigned int i) const {
    /* XP2 assembly
    0x26f4a90: add    rdi,0x8
    0x26f4a94: mov    esi,esi
    0x26f4a96: jmp    1ea0130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    */
    xp2::unimplemented(0x26f4a90);
}

} // namespace GameCore::AI

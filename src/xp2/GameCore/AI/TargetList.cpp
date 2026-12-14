#include "xp2/GameCore/AI/TargetList.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20def50
unsigned int TargetList::size() const {
    /* XP2 assembly
    0x20def50: add    rdi,0x8
    0x20def54: jmp    1e74d70 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x20def50);
}

// XP2 pending 0x20e2eb0
xp2::Type<"GameCore::AI::TargetList::const_iterator"> TargetList::begin() const {
    /* XP2 assembly
    0x20e2eb0: add    rdi,0x8
    0x20e2eb4: jmp    1fa5600 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x20e2eb0);
}

// XP2 pending 0x20e2ec0
xp2::Type<"GameCore::AI::TargetList::const_iterator"> TargetList::end() const {
    /* XP2 assembly
    0x20e2ec0: add    rdi,0x8
    0x20e2ec4: jmp    1e3b1e0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x20e2ec0);
}

// XP2 pending 0x21a8680
xp2::Type<"AutoVariableString"> TargetList::toString() const {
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

// XP2 pending 0x21a8c80
TargetList::TargetList() {
    /* XP2 assembly
    0x21a8c80: mov    rax,QWORD PTR [rip+0x1971b19]        # 3b1a7a0 <vtable for GameCore::AI::TargetList+0xf9510>
    0x21a8c87: add    rax,0x10
    0x21a8c8b: mov    QWORD PTR [rdi],rax
    0x21a8c8e: add    rdi,0x8
    0x21a8c92: jmp    1edc4f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x21a8c80);
}

// XP2 pending 0x21a8ca0
// XP2 pending 0x21a8cc0
TargetList::~TargetList() {
    /* XP2 assembly
    0x21a8ca0: mov    rax,QWORD PTR [rip+0x1971af9]        # 3b1a7a0 <vtable for GameCore::AI::TargetList+0xf9510>
    0x21a8ca7: add    rax,0x10
    0x21a8cab: mov    QWORD PTR [rdi],rax
    0x21a8cae: add    rdi,0x8
    0x21a8cb2: jmp    1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    /* XP2 assembly
    0x21a8cc0: push   rbx
    0x21a8cc1: mov    rbx,rdi
    0x21a8cc4: call   1f5eaa0 <GameCore::AI::TargetList::~TargetList()@plt>
    0x21a8cc9: mov    rdi,rbx
    0x21a8ccc: pop    rbx
    0x21a8ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x21a8ca0);
}

// XP2 pending 0x21a8ce0
TargetList::TargetList(GameCore::AI::TargetList && rhs) {
    /* XP2 assembly
    0x21a8ce0: push   r15
    0x21a8ce2: push   r14
    0x21a8ce4: push   rbx
    0x21a8ce5: mov    r15,rsi
    0x21a8ce8: mov    rbx,rdi
    0x21a8ceb: mov    rax,QWORD PTR [rip+0x1971aae]        # 3b1a7a0 <vtable for GameCore::AI::TargetList+0xf9510>
    0x21a8cf2: add    rax,0x10
    0x21a8cf6: mov    QWORD PTR [rbx],rax
    0x21a8cf9: lea    r14,[rbx+0x8]
    0x21a8cfd: mov    rdi,r14
    0x21a8d00: call   1edc4f0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21a8d05: mov    rdi,rbx
    0x21a8d08: mov    rsi,r15
    0x21a8d0b: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x21a8d10: pop    rbx
    0x21a8d11: pop    r14
    0x21a8d13: pop    r15
    0x21a8d15: ret
    0x21a8d16: mov    rbx,rax
    0x21a8d19: mov    rdi,r14
    0x21a8d1c: call   1ec7130 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21a8d21: mov    rdi,rbx
    0x21a8d24: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21a8ce0);
}

// XP2 pending 0x21a8d30
GameCore::AI::TargetList & TargetList::operator=(GameCore::AI::TargetList && rhs) {
    /* XP2 assembly
    0x21a8d30: push   rbx
    0x21a8d31: mov    rbx,rdi
    0x21a8d34: add    rsi,0x8
    0x21a8d38: lea    rdi,[rbx+0x8]
    0x21a8d3c: call   1f066d0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21a8d41: mov    rax,rbx
    0x21a8d44: pop    rbx
    0x21a8d45: ret
    */
    xp2::unimplemented(0x21a8d30);
}

// XP2 pending 0x21ac5f0
void TargetList::reserve(unsigned int elements) {
    /* XP2 assembly
    0x21ac5f0: add    rdi,0x8
    0x21ac5f4: mov    esi,esi
    0x21ac5f6: jmp    1f931c0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    */
    xp2::unimplemented(0x21ac5f0);
}

// XP2 pending 0x21ac690
void TargetList::clear() {
    /* XP2 assembly
    0x21ac690: add    rdi,0x8
    0x21ac694: jmp    1f92260 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x21ac690);
}

// XP2 pending 0x21ac990
void TargetList::push_back(GameCore::AI::AiTarget & target) {
    /* XP2 assembly
    0x21ac990: add    rdi,0x8
    0x21ac994: jmp    1fb1ab0 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::AiTarget const&)@plt>
    */
    xp2::unimplemented(0x21ac990);
}

// XP2 pending 0x21acb30
xp2::Type<"GameCore::AI::TargetList::iterator"> TargetList::begin() {
    /* XP2 assembly
    0x21acb30: add    rdi,0x8
    0x21acb34: jmp    1ed6a60 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x21acb30);
}

// XP2 pending 0x21acb40
xp2::Type<"GameCore::AI::TargetList::iterator"> TargetList::end() {
    /* XP2 assembly
    0x21acb40: add    rdi,0x8
    0x21acb44: jmp    1e0f700 <Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x21acb40);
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

} // namespace xp2::GameCore::AI

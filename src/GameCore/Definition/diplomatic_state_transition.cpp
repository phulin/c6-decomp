#include "GameCore/Definition/diplomatic_state_transition.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2096a90
const char * DiplomaticStateTransition::GetTransitionState() const {
    /* XP2 assembly
    0x2096a90: add    rdi,0x50
    0x2096a94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2096a90);
}

// XP2 pending 0x2096b50
const char * DiplomaticStateTransition::GetAllowTransitionCheck() const {
    /* XP2 assembly
    0x2096b50: push   rbx
    0x2096b51: mov    rbx,rdi
    0x2096b54: add    rbx,0x58
    0x2096b58: mov    rdi,rbx
    0x2096b5b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2096b60: test   al,al
    0x2096b62: je     2096b75
    0x2096b64: mov    rdi,rbx
    0x2096b67: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2096b6c: mov    rdi,rax
    0x2096b6f: pop    rbx
    0x2096b70: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2096b75: xor    eax,eax
    0x2096b77: pop    rbx
    0x2096b78: ret
    */
    ::xp2::unimplemented(0x2096b50);
}

// XP2 pending 0x2096b90
const char * DiplomaticStateTransition::GetOnTransitionAction() const {
    /* XP2 assembly
    0x2096b90: push   rbx
    0x2096b91: mov    rbx,rdi
    0x2096b94: add    rbx,0x68
    0x2096b98: mov    rdi,rbx
    0x2096b9b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2096ba0: test   al,al
    0x2096ba2: je     2096bb5
    0x2096ba4: mov    rdi,rbx
    0x2096ba7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2096bac: mov    rdi,rax
    0x2096baf: pop    rbx
    0x2096bb0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2096bb5: xor    eax,eax
    0x2096bb7: pop    rbx
    0x2096bb8: ret
    */
    ::xp2::unimplemented(0x2096b90);
}

// XP2 pending 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char * allowTransitionCheck) {
    /* XP2 assembly
    0x21f37b0: push   r15
    0x21f37b2: push   r14
    0x21f37b4: push   rbx
    0x21f37b5: sub    rsp,0x10
    0x21f37b9: mov    rbx,rsi
    0x21f37bc: mov    r14,rdi
    0x21f37bf: test   rbx,rbx
    0x21f37c2: je     21f37f4
    0x21f37c4: lea    r15,[rsp+0x8]
    0x21f37c9: mov    rdi,r15
    0x21f37cc: mov    rsi,rbx
    0x21f37cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f37d4: lea    rdi,[r14+0x58]
    0x21f37d8: mov    rsi,r15
    0x21f37db: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f37e0: lea    rdi,[rsp+0x8]
    0x21f37e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f37ea: mov    rdi,rbx
    0x21f37ed: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f37f2: jmp    21f37ff
    0x21f37f4: lea    rdi,[r14+0x58]
    0x21f37f8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f37fd: xor    eax,eax
    0x21f37ff: mov    DWORD PTR [r14+0x18],eax
    0x21f3803: add    rsp,0x10
    0x21f3807: pop    rbx
    0x21f3808: pop    r14
    0x21f380a: pop    r15
    0x21f380c: ret
    0x21f380d: mov    rbx,rax
    0x21f3810: lea    rdi,[rsp+0x8]
    0x21f3815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f381a: mov    rdi,rbx
    0x21f381d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f37b0);
}

// XP2 pending 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char * baseState) {
    /* XP2 assembly
    0x21f3830: add    rdi,0x48
    0x21f3834: test   rsi,rsi
    0x21f3837: je     21f383e
    0x21f3839: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f383e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f3830);
}

// XP2 pending 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char * onTransitionAction) {
    /* XP2 assembly
    0x21f3850: push   r15
    0x21f3852: push   r14
    0x21f3854: push   rbx
    0x21f3855: sub    rsp,0x10
    0x21f3859: mov    rbx,rsi
    0x21f385c: mov    r14,rdi
    0x21f385f: test   rbx,rbx
    0x21f3862: je     21f3894
    0x21f3864: lea    r15,[rsp+0x8]
    0x21f3869: mov    rdi,r15
    0x21f386c: mov    rsi,rbx
    0x21f386f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f3874: lea    rdi,[r14+0x68]
    0x21f3878: mov    rsi,r15
    0x21f387b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f3880: lea    rdi,[rsp+0x8]
    0x21f3885: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f388a: mov    rdi,rbx
    0x21f388d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3892: jmp    21f389f
    0x21f3894: lea    rdi,[r14+0x68]
    0x21f3898: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f389d: xor    eax,eax
    0x21f389f: mov    DWORD PTR [r14+0x1c],eax
    0x21f38a3: add    rsp,0x10
    0x21f38a7: pop    rbx
    0x21f38a8: pop    r14
    0x21f38aa: pop    r15
    0x21f38ac: ret
    0x21f38ad: mov    rbx,rax
    0x21f38b0: lea    rdi,[rsp+0x8]
    0x21f38b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f38ba: mov    rdi,rbx
    0x21f38bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f3850);
}

// XP2 pending 0x21f38d0
void DiplomaticStateTransition::SetTransitionState(const char * transitionState) {
    /* XP2 assembly
    0x21f38d0: add    rdi,0x50
    0x21f38d4: test   rsi,rsi
    0x21f38d7: je     21f38de
    0x21f38d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f38de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f38d0);
}

// Linux XP2 RVA 0x222d0d0
DiplomaticStateTransition::DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x227a980
// Linux XP2 RVA 0x227a9c0
DiplomaticStateTransition::~DiplomaticStateTransition() = default;

// XP2 pending 0x231b900
void DiplomaticStateTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b900: ret
    */
    ::xp2::unimplemented(0x231b900);
}

} // namespace GameCore::Definition

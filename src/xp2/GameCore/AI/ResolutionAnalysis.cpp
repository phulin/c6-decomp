#include "xp2/GameCore/AI/ResolutionAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2028af0
void ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2028af0: push   rbp
    0x2028af1: push   r14
    0x2028af3: push   rbx
    0x2028af4: mov    r14,rdx
    0x2028af7: mov    ebp,esi
    0x2028af9: mov    rbx,rdi
    0x2028afc: cmp    ebp,0xffffffff
    0x2028aff: je     2028b10
    0x2028b01: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2028b06: mov    rdi,rax
    0x2028b09: mov    esi,ebp
    0x2028b0b: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2028b10: mov    DWORD PTR [rbx],ebp
    0x2028b12: mov    QWORD PTR [rbx+0x8],r14
    0x2028b16: lea    rdi,[rbx+0x10]
    0x2028b1a: xor    esi,esi
    0x2028b1c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2028b21: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2028b28: lea    rdi,[rbx+0x18]
    0x2028b2c: xor    esi,esi
    0x2028b2e: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2028b33: add    rbx,0x1c
    0x2028b37: xor    esi,esi
    0x2028b39: mov    rdi,rbx
    0x2028b3c: pop    rbx
    0x2028b3d: pop    r14
    0x2028b3f: pop    rbp
    0x2028b40: jmp    1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    */
    xp2::unimplemented(0x2028af0);
}

// XP2 pending 0x202a6a0
xp2::Type<"AutoVariableString"> ResolutionAnalysis::toString() const {
    /* XP2 assembly
    0x202a6a0: push   rbp
    0x202a6a1: push   r14
    0x202a6a3: push   rbx
    0x202a6a4: mov    rbx,rsi
    0x202a6a7: mov    r14,rdi
    0x202a6aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a6af: mov    esi,0x80
    0x202a6b4: mov    rdi,r14
    0x202a6b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a6bc: mov    ebp,DWORD PTR [rbx]
    0x202a6be: add    rbx,0x10
    0x202a6c2: mov    rdi,rbx
    0x202a6c5: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a6ca: cvtss2sd xmm0,xmm0
    0x202a6ce: lea    rsi,[rip+0xdd728d]        # 2e01962 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x132>
    0x202a6d5: mov    al,0x1
    0x202a6d7: mov    rdi,r14
    0x202a6da: mov    edx,ebp
    0x202a6dc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a6e1: mov    rax,r14
    0x202a6e4: pop    rbx
    0x202a6e5: pop    r14
    0x202a6e7: pop    rbp
    0x202a6e8: ret
    0x202a6e9: mov    rbx,rax
    0x202a6ec: mov    rdi,r14
    0x202a6ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a6f4: mov    rdi,rbx
    0x202a6f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a6a0);
}

// XP2 pending 0x202b270
ResolutionAnalysis::ResolutionAnalysis() {
    /* XP2 assembly
    0x202b270: push   rbx
    0x202b271: mov    rbx,rdi
    0x202b274: mov    DWORD PTR [rbx],0xffffffff
    0x202b27a: mov    QWORD PTR [rbx+0x8],0x0
    0x202b282: lea    rdi,[rbx+0x10]
    0x202b286: mov    esi,0xffffffff
    0x202b28b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b290: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x202b297: lea    rdi,[rbx+0x18]
    0x202b29b: xor    esi,esi
    0x202b29d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b2a2: add    rbx,0x1c
    0x202b2a6: xor    esi,esi
    0x202b2a8: mov    rdi,rbx
    0x202b2ab: pop    rbx
    0x202b2ac: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    xp2::unimplemented(0x202b270);
}

// XP2 pending 0x202b2c0
void ResolutionAnalysis::Execute() {
    /* XP2 assembly
    0x202b2c0: push   rbp
    0x202b2c1: push   r15
    0x202b2c3: push   r14
    0x202b2c5: push   r13
    0x202b2c7: push   r12
    0x202b2c9: push   rbx
    0x202b2ca: sub    rsp,0x28
    0x202b2ce: mov    rbx,rdi
    0x202b2d1: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b2d5: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202b2da: lea    r15,[rsp+0x20]
    0x202b2df: mov    rdi,r15
    0x202b2e2: mov    rsi,rax
    0x202b2e5: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202b2ea: mov    ebp,DWORD PTR [rbx]
    0x202b2ec: lea    r14,[rsp+0x18]
    0x202b2f1: mov    rdi,r14
    0x202b2f4: mov    rsi,r15
    0x202b2f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b2fc: mov    rax,QWORD PTR [rbx+0x8]
    0x202b300: mov    QWORD PTR [rsp],rax
    0x202b304: lea    r12,[rsp+0x8]
    0x202b309: mov    edx,0x1
    0x202b30e: xor    r8d,r8d
    0x202b311: mov    r9d,0x1e
    0x202b317: mov    esi,ebp
    0x202b319: mov    rdi,r12
    0x202b31c: mov    rcx,r14
    0x202b31f: call   1f19020 <GameCore::AI::ValueManager::Value(GameCore::ResolutionTypes, int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x202b324: lea    r14,[rbx+0x18]
    0x202b328: mov    rdi,r14
    0x202b32b: mov    rsi,r12
    0x202b32e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b333: mov    ebp,DWORD PTR [rbx]
    0x202b335: lea    r12,[rsp+0x10]
    0x202b33a: mov    rdi,r12
    0x202b33d: mov    rsi,r15
    0x202b340: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b345: mov    rax,QWORD PTR [rbx+0x8]
    0x202b349: mov    QWORD PTR [rsp],rax
    0x202b34d: lea    r13,[rsp+0x8]
    0x202b352: mov    edx,0x2
    0x202b357: xor    r8d,r8d
    0x202b35a: mov    r9d,0x1e
    0x202b360: mov    esi,ebp
    0x202b362: mov    rdi,r13
    0x202b365: mov    rcx,r12
    0x202b368: call   1f19020 <GameCore::AI::ValueManager::Value(GameCore::ResolutionTypes, int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x202b36d: lea    r15,[rbx+0x1c]
    0x202b371: mov    rdi,r15
    0x202b374: mov    rsi,r13
    0x202b377: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b37c: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b380: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b385: mov    esi,DWORD PTR [rbx]
    0x202b387: mov    rdi,rax
    0x202b38a: call   1e93260 <GameCore::AI::CultureAi::IsResolutionFavored(GameCore::ResolutionTypes) const@plt>
    0x202b38f: test   al,al
    0x202b391: je     202b39c
    0x202b393: mov    DWORD PTR [rbx+0x14],0x1
    0x202b39a: jmp    202b3ef
    0x202b39c: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b3a0: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b3a5: mov    esi,DWORD PTR [rbx]
    0x202b3a7: mov    rdi,rax
    0x202b3aa: call   1ec4640 <GameCore::AI::CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes) const@plt>
    0x202b3af: test   al,al
    0x202b3b1: je     202b3c6
    0x202b3b3: mov    DWORD PTR [rbx+0x14],0x2
    0x202b3ba: add    rbx,0x10
    0x202b3be: mov    rdi,rbx
    0x202b3c1: mov    rsi,r15
    0x202b3c4: jmp    202b3f9
    0x202b3c6: mov    rdi,r14
    0x202b3c9: mov    rsi,r15
    0x202b3cc: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x202b3d1: movzx  eax,al
    0x202b3d4: mov    ecx,0x2
    0x202b3d9: sub    ecx,eax
    0x202b3db: mov    DWORD PTR [rbx+0x14],ecx
    0x202b3de: mov    rdi,r14
    0x202b3e1: mov    rsi,r15
    0x202b3e4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202b3e9: test   al,al
    0x202b3eb: cmovne r14,r15
    0x202b3ef: add    rbx,0x10
    0x202b3f3: mov    rdi,rbx
    0x202b3f6: mov    rsi,r14
    0x202b3f9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b3fe: add    rsp,0x28
    0x202b402: pop    rbx
    0x202b403: pop    r12
    0x202b405: pop    r13
    0x202b407: pop    r14
    0x202b409: pop    r15
    0x202b40b: pop    rbp
    0x202b40c: ret
    */
    xp2::unimplemented(0x202b2c0);
}

// XP2 pending 0x2037ab0
GameCore::FixedPoint ResolutionAnalysis::Value() const {
    /* XP2 assembly
    0x2037ab0: push   rbx
    0x2037ab1: mov    rbx,rdi
    0x2037ab4: add    rsi,0x10
    0x2037ab8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2037abd: mov    rax,rbx
    0x2037ac0: pop    rbx
    0x2037ac1: ret
    */
    xp2::unimplemented(0x2037ab0);
}

// XP2 pending 0x2037ad0
int ResolutionAnalysis::BestOption() const {
    /* XP2 assembly
    0x2037ad0: mov    eax,DWORD PTR [rdi+0x14]
    0x2037ad3: ret
    */
    xp2::unimplemented(0x2037ad0);
}

// XP2 pending 0x203d650
GameCore::AI::ResolutionAnalysis & ResolutionAnalysis::operator=(const GameCore::AI::ResolutionAnalysis &) {
    /* XP2 assembly
    0x203d650: push   r14
    0x203d652: push   rbx
    0x203d653: push   rax
    0x203d654: mov    rbx,rsi
    0x203d657: mov    r14,rdi
    0x203d65a: movups xmm0,XMMWORD PTR [rbx]
    0x203d65d: movups XMMWORD PTR [r14],xmm0
    0x203d661: lea    rdi,[r14+0x10]
    0x203d665: lea    rsi,[rbx+0x10]
    0x203d669: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d66e: mov    eax,DWORD PTR [rbx+0x14]
    0x203d671: mov    DWORD PTR [r14+0x14],eax
    0x203d675: lea    rdi,[r14+0x18]
    0x203d679: lea    rsi,[rbx+0x18]
    0x203d67d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d682: lea    rdi,[r14+0x1c]
    0x203d686: add    rbx,0x1c
    0x203d68a: mov    rsi,rbx
    0x203d68d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d692: mov    rax,r14
    0x203d695: add    rsp,0x8
    0x203d699: pop    rbx
    0x203d69a: pop    r14
    0x203d69c: ret
    */
    xp2::unimplemented(0x203d650);
}

// XP2 pending 0x204a100
ResolutionAnalysis::ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&) {
    /* XP2 assembly
    0x204a100: push   r14
    0x204a102: push   rbx
    0x204a103: push   rax
    0x204a104: mov    r14,rsi
    0x204a107: mov    rbx,rdi
    0x204a10a: movups xmm0,XMMWORD PTR [r14]
    0x204a10e: movups XMMWORD PTR [rbx],xmm0
    0x204a111: lea    rdi,[rbx+0x10]
    0x204a115: lea    rsi,[r14+0x10]
    0x204a119: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x204a11e: mov    eax,DWORD PTR [r14+0x14]
    0x204a122: mov    DWORD PTR [rbx+0x14],eax
    0x204a125: lea    rdi,[rbx+0x18]
    0x204a129: lea    rsi,[r14+0x18]
    0x204a12d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x204a132: add    rbx,0x1c
    0x204a136: add    r14,0x1c
    0x204a13a: mov    rdi,rbx
    0x204a13d: mov    rsi,r14
    0x204a140: add    rsp,0x8
    0x204a144: pop    rbx
    0x204a145: pop    r14
    0x204a147: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x204a100);
}

// XP2 pending 0x20526b0
ResolutionAnalysis::ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &) {
    /* XP2 assembly
    0x20526b0: push   r14
    0x20526b2: push   rbx
    0x20526b3: push   rax
    0x20526b4: mov    r14,rsi
    0x20526b7: mov    rbx,rdi
    0x20526ba: movups xmm0,XMMWORD PTR [r14]
    0x20526be: movups XMMWORD PTR [rbx],xmm0
    0x20526c1: lea    rdi,[rbx+0x10]
    0x20526c5: lea    rsi,[r14+0x10]
    0x20526c9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20526ce: mov    eax,DWORD PTR [r14+0x14]
    0x20526d2: mov    DWORD PTR [rbx+0x14],eax
    0x20526d5: lea    rdi,[rbx+0x18]
    0x20526d9: lea    rsi,[r14+0x18]
    0x20526dd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20526e2: add    rbx,0x1c
    0x20526e6: add    r14,0x1c
    0x20526ea: mov    rdi,rbx
    0x20526ed: mov    rsi,r14
    0x20526f0: add    rsp,0x8
    0x20526f4: pop    rbx
    0x20526f5: pop    r14
    0x20526f7: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x20526b0);
}

} // namespace xp2::GameCore::AI

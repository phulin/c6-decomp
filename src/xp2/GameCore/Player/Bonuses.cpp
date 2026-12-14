#include "xp2/GameCore/Player/Bonuses.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a56710
// XP2 pending 0x2a56780
Bonuses::~Bonuses() {
    /* XP2 assembly
    0x2a56710: push   r14
    0x2a56712: push   rbx
    0x2a56713: push   rax
    0x2a56714: mov    rbx,rdi
    0x2a56717: mov    rax,QWORD PTR [rip+0x10c8932]        # 3b1f050 <vtable for GameCore::Player::Bonuses+0x49620>
    0x2a5671e: add    rax,0x10
    0x2a56722: mov    QWORD PTR [rbx],rax
    0x2a56725: call   1f0ae60 <GameCore::Player::Bonuses::Uninitialize()@plt>
    0x2a5672a: lea    rdi,[rbx+0xb0]
    0x2a56731: call   1f66c20 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>::~FAutoVariable()@plt>
    0x2a56736: lea    rdi,[rbx+0x18]
    0x2a5673a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a5673f: mov    rdi,rbx
    0x2a56742: add    rsp,0x8
    0x2a56746: pop    rbx
    0x2a56747: pop    r14
    0x2a56749: jmp    1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2a5674e: mov    r14,rax
    0x2a56751: lea    rdi,[rbx+0xb0]
    0x2a56758: call   1f66c20 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>::~FAutoVariable()@plt>
    0x2a5675d: lea    rdi,[rbx+0x18]
    0x2a56761: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a56766: mov    rdi,rbx
    0x2a56769: call   1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2a5676e: mov    rdi,r14
    0x2a56771: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2a56780: push   rbx
    0x2a56781: mov    rbx,rdi
    0x2a56784: call   1f81690 <GameCore::Player::Bonuses::~Bonuses()@plt>
    0x2a56789: mov    rdi,rbx
    0x2a5678c: pop    rbx
    0x2a5678d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a56710);
}

// XP2 pending 0x2a567a0
GameCore::Player::Bonuses & Bonuses::operator=(const GameCore::Player::Bonuses & rhs) {
    /* XP2 assembly
    0x2a567a0: push   rbx
    0x2a567a1: mov    rbx,rdi
    0x2a567a4: lea    rdi,[rbx+0xb0]
    0x2a567ab: add    rsi,0xc0
    0x2a567b2: call   1f563c0 <void CopyAssignment<eastl::vector<int, eastl::allocator>, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses> >(FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2a567b7: mov    rax,rbx
    0x2a567ba: pop    rbx
    0x2a567bb: ret
    */
    xp2::unimplemented(0x2a567a0);
}

} // namespace xp2::GameCore::Player

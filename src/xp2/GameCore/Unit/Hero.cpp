#include "xp2/GameCore/Unit/Hero.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x265af40
Hero::Hero(const GameCore::Unit::Hero &) {
    /* XP2 assembly
    0x265af40: push   r14
    0x265af42: push   rbx
    0x265af43: push   rax
    0x265af44: mov    rbx,rsi
    0x265af47: mov    r14,rdi
    0x265af4a: call   1e63020 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x265af4f: mov    eax,DWORD PTR [rbx+0x8]
    0x265af52: mov    DWORD PTR [r14+0x8],eax
    0x265af56: lea    rdi,[r14+0x10]
    0x265af5a: add    rbx,0x10
    0x265af5e: mov    rsi,rbx
    0x265af61: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x265af66: add    rsp,0x8
    0x265af6a: pop    rbx
    0x265af6b: pop    r14
    0x265af6d: ret
    0x265af6e: mov    rbx,rax
    0x265af71: mov    rdi,r14
    0x265af74: call   1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    0x265af79: mov    rdi,rbx
    0x265af7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x265af40);
}

// XP2 pending 0x265afb0
Hero::~Hero() {
    /* XP2 assembly
    0x265afb0: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x265afb0);
}

// XP2 pending 0x265b2c0
const GameCore::Unit::Instance * Hero::GetUnit() const {
    /* XP2 assembly
    0x265b2c0: jmp    1e49db0 <GameCore::ParentPtr<GameCore::Unit::Instance>::get() const@plt>
    */
    xp2::unimplemented(0x265b2c0);
}

// XP2 pending 0x2c1bbe0
Hero::Hero() {
    /* XP2 assembly
    0x2c1bbe0: push   r14
    0x2c1bbe2: push   rbx
    0x2c1bbe3: push   rax
    0x2c1bbe4: mov    rbx,rdi
    0x2c1bbe7: xor    esi,esi
    0x2c1bbe9: call   1f65840 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::Unit::Instance*)@plt>
    0x2c1bbee: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2c1bbf5: lea    rdi,[rbx+0x10]
    0x2c1bbf9: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2c1bbfe: mov    rdi,rbx
    0x2c1bc01: call   1faa820 <GameCore::Unit::Hero::Reset()@plt>
    0x2c1bc06: add    rsp,0x8
    0x2c1bc0a: pop    rbx
    0x2c1bc0b: pop    r14
    0x2c1bc0d: ret
    0x2c1bc0e: mov    r14,rax
    0x2c1bc11: mov    rdi,rbx
    0x2c1bc14: call   1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    0x2c1bc19: mov    rdi,r14
    0x2c1bc1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c1bbe0);
}

// XP2 pending 0x2c1bd40
xp2::Type<"AutoVariableString"> Hero::toString() const {
    /* XP2 assembly
    0x2c1bd40: push   r14
    0x2c1bd42: push   rbx
    0x2c1bd43: push   rax
    0x2c1bd44: mov    r14,rsi
    0x2c1bd47: mov    rbx,rdi
    0x2c1bd4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c1bd4f: mov    esi,0x200
    0x2c1bd54: mov    rdi,rbx
    0x2c1bd57: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c1bd5c: mov    edx,DWORD PTR [r14+0x8]
    0x2c1bd60: lea    rsi,[rip+0x355cd9]        # 2f71a40 <Serialization::CurrentVersion+0x4>
    0x2c1bd67: xor    eax,eax
    0x2c1bd69: mov    rdi,rbx
    0x2c1bd6c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c1bd71: mov    rax,rbx
    0x2c1bd74: add    rsp,0x8
    0x2c1bd78: pop    rbx
    0x2c1bd79: pop    r14
    0x2c1bd7b: ret
    0x2c1bd7c: mov    r14,rax
    0x2c1bd7f: mov    rdi,rbx
    0x2c1bd82: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c1bd87: mov    rdi,r14
    0x2c1bd8a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c1bd40);
}

// XP2 pending 0x2c2d5d0
GameCore::Unit::Hero & Hero::operator=(const GameCore::Unit::Hero &) {
    /* XP2 assembly
    0x2c2d5d0: push   r14
    0x2c2d5d2: push   rbx
    0x2c2d5d3: push   rax
    0x2c2d5d4: mov    rbx,rsi
    0x2c2d5d7: mov    r14,rdi
    0x2c2d5da: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c2d5df: mov    eax,DWORD PTR [rbx+0x8]
    0x2c2d5e2: mov    DWORD PTR [r14+0x8],eax
    0x2c2d5e6: lea    rdi,[r14+0x10]
    0x2c2d5ea: add    rbx,0x10
    0x2c2d5ee: mov    rsi,rbx
    0x2c2d5f1: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2c2d5f6: mov    rax,r14
    0x2c2d5f9: add    rsp,0x8
    0x2c2d5fd: pop    rbx
    0x2c2d5fe: pop    r14
    0x2c2d600: ret
    */
    xp2::unimplemented(0x2c2d5d0);
}

// XP2 pending 0x2c40820
GameCore::Unit::Hero & Hero::operator=(GameCore::Unit::Hero &&) {
    /* XP2 assembly
    0x2c40820: push   r14
    0x2c40822: push   rbx
    0x2c40823: push   rax
    0x2c40824: mov    rbx,rsi
    0x2c40827: mov    r14,rdi
    0x2c4082a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c4082f: mov    eax,DWORD PTR [rbx+0x8]
    0x2c40832: mov    DWORD PTR [r14+0x8],eax
    0x2c40836: lea    rdi,[r14+0x10]
    0x2c4083a: add    rbx,0x10
    0x2c4083e: mov    rsi,rbx
    0x2c40841: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2c40846: mov    rax,r14
    0x2c40849: add    rsp,0x8
    0x2c4084d: pop    rbx
    0x2c4084e: pop    r14
    0x2c40850: ret
    */
    xp2::unimplemented(0x2c40820);
}

} // namespace xp2::GameCore::Unit

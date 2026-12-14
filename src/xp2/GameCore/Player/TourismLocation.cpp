#include "xp2/GameCore/Player/TourismLocation.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2a81580
TourismLocation::TourismLocation() {
    /* XP2 assembly
    0x2a81580: add    rdi,0x8
    0x2a81584: jmp    1e23410 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x2a81580);
}

// XP2 pending 0x2a815e0
TourismLocation::~TourismLocation() {
    /* XP2 assembly
    0x2a815e0: add    rdi,0x8
    0x2a815e4: jmp    1f834f0 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2a815e0);
}

// XP2 pending 0x2a81b20
xp2::Type<"AutoVariableString"> TourismLocation::toString() const {
    /* XP2 assembly
    0x2a81b20: push   r14
    0x2a81b22: push   rbx
    0x2a81b23: push   rax
    0x2a81b24: mov    r14,rsi
    0x2a81b27: mov    rbx,rdi
    0x2a81b2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81b2f: mov    esi,0x20
    0x2a81b34: mov    rdi,rbx
    0x2a81b37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81b3c: mov    edx,DWORD PTR [r14]
    0x2a81b3f: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81b43: lea    rsi,[rip+0x4d737e]        # 2f58ec8 <Serialization::CurrentVersion+0xf6c>
    0x2a81b4a: xor    eax,eax
    0x2a81b4c: mov    rdi,rbx
    0x2a81b4f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81b54: mov    rax,rbx
    0x2a81b57: add    rsp,0x8
    0x2a81b5b: pop    rbx
    0x2a81b5c: pop    r14
    0x2a81b5e: ret
    0x2a81b5f: mov    r14,rax
    0x2a81b62: mov    rdi,rbx
    0x2a81b65: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81b6a: mov    rdi,r14
    0x2a81b6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a81b20);
}

// XP2 pending 0x2a8edc0
TourismLocation::TourismLocation(GameCore::Player::TourismLocation &&) {
    /* XP2 assembly
    0x2a8edc0: mov    rax,QWORD PTR [rsi]
    0x2a8edc3: mov    QWORD PTR [rdi],rax
    0x2a8edc6: add    rdi,0x8
    0x2a8edca: add    rsi,0x8
    0x2a8edce: jmp    1e7a930 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::vector(eastl::vector<GameCore::Player::TouristCount, eastl::allocator>&&)@plt>
    */
    xp2::unimplemented(0x2a8edc0);
}

// XP2 pending 0x2a8f140
GameCore::Player::TourismLocation & TourismLocation::operator=(GameCore::Player::TourismLocation &&) {
    /* XP2 assembly
    0x2a8f140: push   rbx
    0x2a8f141: mov    rbx,rdi
    0x2a8f144: mov    rax,QWORD PTR [rsi]
    0x2a8f147: mov    QWORD PTR [rbx],rax
    0x2a8f14a: lea    rdi,[rbx+0x8]
    0x2a8f14e: add    rsi,0x8
    0x2a8f152: call   1f66350 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::operator=(eastl::vector<GameCore::Player::TouristCount, eastl::allocator>&&)@plt>
    0x2a8f157: mov    rax,rbx
    0x2a8f15a: pop    rbx
    0x2a8f15b: ret
    */
    xp2::unimplemented(0x2a8f140);
}

// XP2 pending 0x2a98c90
GameCore::Player::TourismLocation & TourismLocation::operator=(const GameCore::Player::TourismLocation &) {
    /* XP2 assembly
    0x2a98c90: push   rbx
    0x2a98c91: mov    rbx,rdi
    0x2a98c94: mov    rax,QWORD PTR [rsi]
    0x2a98c97: mov    QWORD PTR [rbx],rax
    0x2a98c9a: lea    rdi,[rbx+0x8]
    0x2a98c9e: add    rsi,0x8
    0x2a98ca2: call   1e56950 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::operator=(eastl::vector<GameCore::Player::TouristCount, eastl::allocator> const&)@plt>
    0x2a98ca7: mov    rax,rbx
    0x2a98caa: pop    rbx
    0x2a98cab: ret
    */
    xp2::unimplemented(0x2a98c90);
}

// XP2 pending 0x2a98fd0
TourismLocation::TourismLocation(const GameCore::Player::TourismLocation &) {
    /* XP2 assembly
    0x2a98fd0: mov    rax,QWORD PTR [rsi]
    0x2a98fd3: mov    QWORD PTR [rdi],rax
    0x2a98fd6: add    rdi,0x8
    0x2a98fda: add    rsi,0x8
    0x2a98fde: jmp    1ec1b50 <eastl::vector<GameCore::Player::TouristCount, eastl::allocator>::vector(eastl::vector<GameCore::Player::TouristCount, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x2a98fd0);
}

} // namespace xp2::GameCore::Player

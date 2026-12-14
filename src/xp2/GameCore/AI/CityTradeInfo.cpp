#include "xp2/GameCore/AI/CityTradeInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fffbe0
void CityTradeInfo::Clear() {
    /* XP2 assembly
    0x1fffbe0: push   rbp
    0x1fffbe1: push   r15
    0x1fffbe3: push   r14
    0x1fffbe5: push   rbx
    0x1fffbe6: sub    rsp,0x18
    0x1fffbea: mov    rbx,rdi
    0x1fffbed: call   1ec5f80 <GameCore::Player::ComponentID::Reset()@plt>
    0x1fffbf2: lea    rdi,[rbx+0x8]
    0x1fffbf6: call   1ec5f80 <GameCore::Player::ComponentID::Reset()@plt>
    0x1fffbfb: lea    r14,[rbx+0x10]
    0x1fffbff: mov    rdi,r14
    0x1fffc02: call   1ec34f0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::clear()@plt>
    0x1fffc07: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fffc0c: mov    rdi,rax
    0x1fffc0f: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fffc14: mov    ebp,eax
    0x1fffc16: lea    r15,[rsp+0x10]
    0x1fffc1b: xor    esi,esi
    0x1fffc1d: mov    rdi,r15
    0x1fffc20: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffc25: mov    rdi,r14
    0x1fffc28: mov    esi,ebp
    0x1fffc2a: mov    rdx,r15
    0x1fffc2d: call   1e699c0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fffc32: lea    rbp,[rbx+0x30]
    0x1fffc36: mov    rdi,rbp
    0x1fffc39: call   1ec34f0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::clear()@plt>
    0x1fffc3e: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fffc43: mov    rdi,rax
    0x1fffc46: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fffc4b: mov    r14d,eax
    0x1fffc4e: lea    r15,[rsp+0x8]
    0x1fffc53: xor    esi,esi
    0x1fffc55: mov    rdi,r15
    0x1fffc58: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffc5d: mov    rdi,rbp
    0x1fffc60: mov    esi,r14d
    0x1fffc63: mov    rdx,r15
    0x1fffc66: call   1e699c0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::resize(unsigned int, FixedPointT<8u> const&)@plt>
    0x1fffc6b: mov    QWORD PTR [rbx+0x50],0xffffffffffffffff
    0x1fffc73: add    rbx,0x58
    0x1fffc77: xor    esi,esi
    0x1fffc79: mov    rdi,rbx
    0x1fffc7c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1fffc81: add    rsp,0x18
    0x1fffc85: pop    rbx
    0x1fffc86: pop    r14
    0x1fffc88: pop    r15
    0x1fffc8a: pop    rbp
    0x1fffc8b: ret
    */
    xp2::unimplemented(0x1fffbe0);
}

// XP2 pending 0x20038b0
CityTradeInfo::CityTradeInfo() {
    /* XP2 assembly
    0x20038b0: push   r15
    0x20038b2: push   r14
    0x20038b4: push   rbx
    0x20038b5: mov    rbx,rdi
    0x20038b8: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x20038bd: lea    rdi,[rbx+0x8]
    0x20038c1: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x20038c6: lea    r14,[rbx+0x10]
    0x20038ca: mov    rdi,r14
    0x20038cd: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x20038d2: lea    r15,[rbx+0x30]
    0x20038d6: mov    rdi,r15
    0x20038d9: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x20038de: lea    rdi,[rbx+0x58]
    0x20038e2: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20038e7: mov    rdi,rbx
    0x20038ea: call   1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    0x20038ef: pop    rbx
    0x20038f0: pop    r14
    0x20038f2: pop    r15
    0x20038f4: ret
    0x20038f5: mov    rbx,rax
    0x20038f8: mov    rdi,r15
    0x20038fb: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2003900: jmp    2003905
    0x2003902: mov    rbx,rax
    0x2003905: mov    rdi,r14
    0x2003908: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x200390d: mov    rdi,rbx
    0x2003910: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20038b0);
}

// XP2 pending 0x2003920
CityTradeInfo::~CityTradeInfo() {
    /* XP2 assembly
    0x2003920: push   rbx
    0x2003921: mov    rbx,rdi
    0x2003924: lea    rdi,[rbx+0x30]
    0x2003928: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x200392d: add    rbx,0x10
    0x2003931: mov    rdi,rbx
    0x2003934: pop    rbx
    0x2003935: jmp    1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2003920);
}

// XP2 pending 0x2003a70
GameCore::AI::CityTradeInfo & CityTradeInfo::operator=(GameCore::AI::CityTradeInfo &&) {
    /* XP2 assembly
    0x2003a70: push   r14
    0x2003a72: push   rbx
    0x2003a73: push   rax
    0x2003a74: mov    rbx,rsi
    0x2003a77: mov    r14,rdi
    0x2003a7a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2003a7f: lea    rdi,[r14+0x8]
    0x2003a83: lea    rsi,[rbx+0x8]
    0x2003a87: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2003a8c: lea    rdi,[r14+0x10]
    0x2003a90: lea    rsi,[rbx+0x10]
    0x2003a94: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2003a99: lea    rdi,[r14+0x30]
    0x2003a9d: lea    rsi,[rbx+0x30]
    0x2003aa1: call   1f8e360 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator>&&)@plt>
    0x2003aa6: mov    rax,QWORD PTR [rbx+0x50]
    0x2003aaa: mov    QWORD PTR [r14+0x50],rax
    0x2003aae: lea    rdi,[r14+0x58]
    0x2003ab2: add    rbx,0x58
    0x2003ab6: mov    rsi,rbx
    0x2003ab9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2003abe: mov    rax,r14
    0x2003ac1: add    rsp,0x8
    0x2003ac5: pop    rbx
    0x2003ac6: pop    r14
    0x2003ac8: ret
    */
    xp2::unimplemented(0x2003a70);
}

// XP2 pending 0x21b1330
GameCore::AI::CityTradeInfo & CityTradeInfo::operator=(const GameCore::AI::CityTradeInfo &) {
    /* XP2 assembly
    0x21b1330: push   r14
    0x21b1332: push   rbx
    0x21b1333: push   rax
    0x21b1334: mov    rbx,rsi
    0x21b1337: mov    r14,rdi
    0x21b133a: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x21b133f: lea    rdi,[r14+0x8]
    0x21b1343: lea    rsi,[rbx+0x8]
    0x21b1347: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x21b134c: lea    rdi,[r14+0x10]
    0x21b1350: lea    rsi,[rbx+0x10]
    0x21b1354: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x21b1359: lea    rdi,[r14+0x30]
    0x21b135d: lea    rsi,[rbx+0x30]
    0x21b1361: call   1f1c820 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator=(eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x21b1366: mov    rax,QWORD PTR [rbx+0x50]
    0x21b136a: mov    QWORD PTR [r14+0x50],rax
    0x21b136e: lea    rdi,[r14+0x58]
    0x21b1372: add    rbx,0x58
    0x21b1376: mov    rsi,rbx
    0x21b1379: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b137e: mov    rax,r14
    0x21b1381: add    rsp,0x8
    0x21b1385: pop    rbx
    0x21b1386: pop    r14
    0x21b1388: ret
    */
    xp2::unimplemented(0x21b1330);
}

} // namespace xp2::GameCore::AI

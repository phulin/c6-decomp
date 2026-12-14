#include "xp2/GameCore/AI/Trade/CityTradeConnection.hpp"

namespace xp2::GameCore::AI::Trade {

// XP2 pending 0x1ff2070
CityTradeConnection::CityTradeConnection(const GameCore::AI::Trade::CityTradeConnection &) {
    /* XP2 assembly
    0x1ff2070: push   r14
    0x1ff2072: push   rbx
    0x1ff2073: push   rax
    0x1ff2074: mov    r14,rsi
    0x1ff2077: mov    rbx,rdi
    0x1ff207a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x1ff207f: mov    al,BYTE PTR [r14+0x8]
    0x1ff2083: mov    BYTE PTR [rbx+0x8],al
    0x1ff2086: add    rbx,0xc
    0x1ff208a: add    r14,0xc
    0x1ff208e: mov    rdi,rbx
    0x1ff2091: mov    rsi,r14
    0x1ff2094: add    rsp,0x8
    0x1ff2098: pop    rbx
    0x1ff2099: pop    r14
    0x1ff209b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x1ff2070);
}

// XP2 pending 0x1ff2120
CityTradeConnection::CityTradeConnection(GameCore::AI::Trade::CityTradeConnection &&) {
    /* XP2 assembly
    0x1ff2120: push   r14
    0x1ff2122: push   rbx
    0x1ff2123: push   rax
    0x1ff2124: mov    r14,rsi
    0x1ff2127: mov    rbx,rdi
    0x1ff212a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x1ff212f: mov    al,BYTE PTR [r14+0x8]
    0x1ff2133: mov    BYTE PTR [rbx+0x8],al
    0x1ff2136: add    rbx,0xc
    0x1ff213a: add    r14,0xc
    0x1ff213e: mov    rdi,rbx
    0x1ff2141: mov    rsi,r14
    0x1ff2144: add    rsp,0x8
    0x1ff2148: pop    rbx
    0x1ff2149: pop    r14
    0x1ff214b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x1ff2120);
}

// XP2 pending 0x21b6e50
CityTradeConnection::CityTradeConnection(const GameCore::Player::CityID & id) {
    /* XP2 assembly
    0x21b6e50: push   rbx
    0x21b6e51: mov    rbx,rdi
    0x21b6e54: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21b6e59: mov    BYTE PTR [rbx+0x8],0x0
    0x21b6e5d: add    rbx,0xc
    0x21b6e61: xor    esi,esi
    0x21b6e63: mov    rdi,rbx
    0x21b6e66: pop    rbx
    0x21b6e67: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    xp2::unimplemented(0x21b6e50);
}

// XP2 pending 0x21b7210
CityTradeConnection::CityTradeConnection() {
    /* XP2 assembly
    0x21b7210: push   rbx
    0x21b7211: mov    rbx,rdi
    0x21b7214: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x21b7219: mov    BYTE PTR [rbx+0x8],0x0
    0x21b721d: add    rbx,0xc
    0x21b7221: xor    esi,esi
    0x21b7223: mov    rdi,rbx
    0x21b7226: pop    rbx
    0x21b7227: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    xp2::unimplemented(0x21b7210);
}

// XP2 pending 0x21b7230
GameCore::AI::Trade::CityTradeConnection & CityTradeConnection::operator=(GameCore::AI::Trade::CityTradeConnection &&) {
    /* XP2 assembly
    0x21b7230: push   r14
    0x21b7232: push   rbx
    0x21b7233: push   rax
    0x21b7234: mov    rbx,rsi
    0x21b7237: mov    r14,rdi
    0x21b723a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21b723f: mov    al,BYTE PTR [rbx+0x8]
    0x21b7242: mov    BYTE PTR [r14+0x8],al
    0x21b7246: lea    rdi,[r14+0xc]
    0x21b724a: add    rbx,0xc
    0x21b724e: mov    rsi,rbx
    0x21b7251: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b7256: mov    rax,r14
    0x21b7259: add    rsp,0x8
    0x21b725d: pop    rbx
    0x21b725e: pop    r14
    0x21b7260: ret
    */
    xp2::unimplemented(0x21b7230);
}

} // namespace xp2::GameCore::AI::Trade

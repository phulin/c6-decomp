#include "xp2/GameCore/Map/StartPosInfo.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2d134e0
GameCore::Map::StartPosInfo StartPosInfo::None() {
    /* XP2 assembly
    0x2d134e0: push   rax
    0x2d134e1: mov    rdi,rsp
    0x2d134e4: xor    esi,esi
    0x2d134e6: call   1f83aa0 <GameCore::Map::StartPosInfo::StartPosInfo(GameCore::Map::StartPosType)@plt>
    0x2d134eb: mov    rax,QWORD PTR [rsp]
    0x2d134ef: pop    rcx
    0x2d134f0: ret
    */
    xp2::unimplemented(0x2d134e0);
}

// XP2 pending 0x2d14250
StartPosInfo::StartPosInfo() {
    /* XP2 assembly
    0x2d14250: movabs rax,0xffffffff00000000
    0x2d1425a: mov    QWORD PTR [rdi],rax
    0x2d1425d: ret
    */
    xp2::unimplemented(0x2d14250);
}

} // namespace xp2::GameCore::Map

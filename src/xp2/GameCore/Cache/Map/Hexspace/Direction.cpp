#include "xp2/GameCore/Cache/Map/Hexspace/Direction.hpp"

namespace xp2::GameCore::Cache::Map::Hexspace {

// XP2 pending 0x278b0e0
const int Direction::X(GameCore::DirectionTypes eDirection) {
    /* XP2 assembly
    0x278b0e0: movsxd rax,edi
    0x278b0e3: mov    rcx,QWORD PTR [rip+0x1386cae]        # 3b11d98 <GameCore::Cache::Map::Hexspace::Direction::ms_iHexDirectionX-0xedf68>
    0x278b0ea: mov    eax,DWORD PTR [rcx+rax*4]
    0x278b0ed: ret
    */
    xp2::unimplemented(0x278b0e0);
}

// XP2 pending 0x278b0f0
const int Direction::Y(GameCore::DirectionTypes eDirection) {
    /* XP2 assembly
    0x278b0f0: movsxd rax,edi
    0x278b0f3: mov    rcx,QWORD PTR [rip+0x1380fa6]        # 3b0c0a0 <GameCore::Cache::Map::Hexspace::Direction::ms_iHexDirectionY-0xf3c80>
    0x278b0fa: mov    eax,DWORD PTR [rcx+rax*4]
    0x278b0fd: ret
    */
    xp2::unimplemented(0x278b0f0);
}

} // namespace xp2::GameCore::Cache::Map::Hexspace

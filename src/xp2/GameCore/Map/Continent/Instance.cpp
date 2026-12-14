#include "xp2/GameCore/Map/Continent/Instance.hpp"

namespace xp2::GameCore::Map::Continent {

// XP2 pending 0x2d01810
Instance::Instance() {
    /* XP2 assembly
    0x2d01810: mov    eax,0xffffffff
    0x2d01815: mov    QWORD PTR [rdi+0x4],rax
    0x2d01819: mov    DWORD PTR [rdi+0xc],0x0
    0x2d01820: add    rdi,0x10
    0x2d01824: jmp    1e6af70 <GameCore::Map::Area::Boundaries::Boundaries()@plt>
    */
    xp2::unimplemented(0x2d01810);
}

// XP2 pending 0x2d01830
Instance::~Instance() {
    /* XP2 assembly
    0x2d01830: ret
    */
    xp2::unimplemented(0x2d01830);
}

// XP2 pending 0x2d01840
void Instance::Initialize(int iID, bool bWater) {
    /* XP2 assembly
    0x2d01840: mov    DWORD PTR [rdi],esi
    0x2d01842: mov    eax,0xffffffff
    0x2d01847: mov    QWORD PTR [rdi+0x4],rax
    0x2d0184b: mov    DWORD PTR [rdi+0xc],0x0
    0x2d01852: ret
    */
    xp2::unimplemented(0x2d01840);
}

} // namespace xp2::GameCore::Map::Continent

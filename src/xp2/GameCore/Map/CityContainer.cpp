#include "xp2/GameCore/Map/CityContainer.hpp"
#include "xp2/GameCore/Player/ComponentID.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a415f0
CityContainer::CityContainer(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2a415f0: mov    QWORD PTR [rdi+0x8],rsi
    0x2a415f4: mov    QWORD PTR [rdi],0x0
    0x2a415fb: ret
    */
    xp2::unimplemented(0x2a415f0);
}

// XP2 pending 0x2a41600
CityContainer::~CityContainer() {
    /* XP2 assembly
    0x2a41600: ret
    */
    xp2::unimplemented(0x2a41600);
}

// XP2 pending 0x2a41610
void CityContainer::Initialize(unsigned int uiWidth, unsigned int uiHeight) {
    /* XP2 assembly
    0x2a41610: mov    DWORD PTR [rdi],esi
    0x2a41612: mov    DWORD PTR [rdi+0x4],edx
    0x2a41615: ret
    */
    xp2::unimplemented(0x2a41610);
}

// XP2 pending 0x2a41620
void CityContainer::Uninitialize() {
    /* XP2 assembly
    0x2a41620: ret
    */
    xp2::unimplemented(0x2a41620);
}

// XP2 pending 0x2a41800
void CityContainer::AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2a41800: ret
    */
    xp2::unimplemented(0x2a41800);
}

// XP2 pending 0x2a41810
void CityContainer::RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2a41810: ret
    */
    xp2::unimplemented(0x2a41810);
}

// XP2 pending 0x2a41820
void CityContainer::Clear() {
    /* XP2 assembly
    0x2a41820: ret
    */
    xp2::unimplemented(0x2a41820);
}

// XP2 pending 0x2c8a870
GameCore::Player::ComponentID CityContainer::GetCity(int iX, int iY) const {
    /* XP2 assembly
    0x2c8a870: push   r15
    0x2c8a872: push   r14
    0x2c8a874: push   rbx
    0x2c8a875: sub    rsp,0x10
    0x2c8a879: mov    r14,rsi
    0x2c8a87c: mov    rbx,rdi
    0x2c8a87f: lea    r15,[rsp+0x8]
    0x2c8a884: mov    rdi,r15
    0x2c8a887: mov    esi,edx
    0x2c8a889: mov    edx,ecx
    0x2c8a88b: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2c8a890: mov    rdi,rbx
    0x2c8a893: mov    rsi,r14
    0x2c8a896: mov    rdx,r15
    0x2c8a899: call   1e1a5f0 <GameCore::Map::CityContainer::GetCity(GameCore::PlotCoord const&) const@plt>
    0x2c8a89e: mov    rax,rbx
    0x2c8a8a1: add    rsp,0x10
    0x2c8a8a5: pop    rbx
    0x2c8a8a6: pop    r14
    0x2c8a8a8: pop    r15
    0x2c8a8aa: ret
    */
    xp2::unimplemented(0x2c8a870);
}

} // namespace xp2::GameCore::Map

#include "xp2/GameCore/WorldBuilder/Rivers/RiverLocation.hpp"
#include "xp2/GameCore/WorldBuilder/Rivers/RiverID.hpp"

namespace xp2::GameCore::WorldBuilder::Rivers {

// XP2 pending 0x2d723c0
RiverLocation::RiverLocation(GameCore::WorldBuilder::Rivers::RiverID riverID) {
    /* XP2 assembly
    0x2d723c0: push   rbp
    0x2d723c1: push   r14
    0x2d723c3: push   rbx
    0x2d723c4: sub    rsp,0x10
    0x2d723c8: mov    rbx,rdi
    0x2d723cb: mov    DWORD PTR [rsp+0x8],esi
    0x2d723cf: lea    r14,[rsp+0x8]
    0x2d723d4: mov    rdi,r14
    0x2d723d7: call   1ee8e40 <GameCore::WorldBuilder::Rivers::RiverID::GetPlotID() const@plt>
    0x2d723dc: mov    ebp,eax
    0x2d723de: mov    rdi,r14
    0x2d723e1: call   1e7c8c0 <GameCore::WorldBuilder::Rivers::RiverID::GetEdge() const@plt>
    0x2d723e6: mov    rdi,rbx
    0x2d723e9: mov    esi,ebp
    0x2d723eb: mov    edx,eax
    0x2d723ed: call   1f095a0 <GameCore::WorldBuilder::Rivers::RiverLocation::RiverLocation(int, GameCore::DirectionTypes)@plt>
    0x2d723f2: add    rsp,0x10
    0x2d723f6: pop    rbx
    0x2d723f7: pop    r14
    0x2d723f9: pop    rbp
    0x2d723fa: ret
    */
    xp2::unimplemented(0x2d723c0);
}

// XP2 pending 0x2d72440
RiverLocation::RiverLocation(int iPlot, GameCore::DirectionTypes eEdge) {
    /* XP2 assembly
    0x2d72440: mov    DWORD PTR [rdi],esi
    0x2d72442: mov    DWORD PTR [rdi+0x4],edx
    0x2d72445: ret
    */
    xp2::unimplemented(0x2d72440);
}

} // namespace xp2::GameCore::WorldBuilder::Rivers

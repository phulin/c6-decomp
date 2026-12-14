#include "GameCore/WorldBuilder/Rivers/RiverExitEntry.hpp"
#include "GameCore/WorldBuilder/Rivers/RiverLocation.hpp"

namespace GameCore::WorldBuilder::Rivers {

// XP2 pending 0x2d72480
RiverExitEntry::RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation) : kLocation(theLocation) {
    /* XP2 assembly
    0x2d72480: mov    DWORD PTR [rdi],esi
    0x2d72482: mov    QWORD PTR [rdi+0x4],rdx
    0x2d72486: ret
    */
    xp2::unimplemented(0x2d72480);
}

} // namespace GameCore::WorldBuilder::Rivers

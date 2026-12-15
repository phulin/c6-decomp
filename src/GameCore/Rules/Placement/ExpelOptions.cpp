#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Rules::Placement {

// XP2 pending 0x2882f80
void ExpelOptions::Destruct() {
    /* XP2 assembly
    0x2882f80: push   rbx
    0x2882f81: mov    rbx,rdi
    0x2882f84: lea    rdi,[rbx+0x30]
    0x2882f88: call   1e45d90 <std::__1::function<bool (GameCore::Rules::Placement::ExpelOptions*, GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2882f8d: mov    rdi,rbx
    0x2882f90: pop    rbx
    0x2882f91: jmp    1e27bc0 <std::__1::function<GameCore::Rules::Placement::ExpelOptions::FailureAction (GameCore::Unit::Instance*, GameCore::PlotCoord, GameCore::Rules::Placement::ExpelOptions*)>::~function()@plt>
    */
    ::xp2::unimplemented(0x2882f80);
}

} // namespace GameCore::Rules::Placement

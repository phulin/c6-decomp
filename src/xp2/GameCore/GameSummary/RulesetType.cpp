#include "xp2/GameCore/GameSummary/RulesetType.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2d371f0
RulesetType::RulesetType() {
    /* XP2 assembly
    0x2d371f0: push   rbx
    0x2d371f1: mov    rbx,rdi
    0x2d371f4: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d371f9: lea    rdi,[rbx+0x8]
    0x2d371fd: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d37202: lea    rdi,[rbx+0x10]
    0x2d37206: call   1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    0x2d3720b: add    rbx,0x18
    0x2d3720f: mov    rdi,rbx
    0x2d37212: pop    rbx
    0x2d37213: jmp    1f9c5c0 <GameCore::GameSummary::InternedString::InternedString()@plt>
    */
    xp2::unimplemented(0x2d371f0);
}

} // namespace xp2::GameCore::GameSummary

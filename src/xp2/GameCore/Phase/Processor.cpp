#include "xp2/GameCore/Phase/Processor.hpp"

namespace xp2::GameCore::Phase {

// XP2 pending 0x2a54850
void Processor::Uninitialize() {
    /* XP2 assembly
    0x2a54850: ret
    */
    xp2::unimplemented(0x2a54850);
}

// XP2 pending 0x2a55340
const char * Processor::GetPhaseSound() {
    /* XP2 assembly
    0x2a55340: push   rax
    0x2a55341: call   1f26780 <GameCore::Phase::Processor::GetCurrentPhaseDefinition()@plt>
    0x2a55346: test   rax,rax
    0x2a55349: je     2a55361
    0x2a5534b: mov    rdi,rax
    0x2a5534e: call   1f2dc70 <GameCore::Definition::TurnPhase::GetActiveSegment() const@plt>
    0x2a55353: test   rax,rax
    0x2a55356: je     2a55361
    0x2a55358: mov    rdi,rax
    0x2a5535b: pop    rax
    0x2a5535c: jmp    1e0d3d0 <GameCore::Definition::TurnSegment::GetSound() const@plt>
    0x2a55361: xor    eax,eax
    0x2a55363: pop    rcx
    0x2a55364: ret
    */
    xp2::unimplemented(0x2a55340);
}

// XP2 pending 0x2a553d0
const char * Processor::GetCurrentTurnSegmentName() {
    /* XP2 assembly
    0x2a553d0: push   rax
    0x2a553d1: call   1f26780 <GameCore::Phase::Processor::GetCurrentPhaseDefinition()@plt>
    0x2a553d6: test   rax,rax
    0x2a553d9: je     2a553f1
    0x2a553db: mov    rdi,rax
    0x2a553de: call   1f2dc70 <GameCore::Definition::TurnPhase::GetActiveSegment() const@plt>
    0x2a553e3: test   rax,rax
    0x2a553e6: je     2a553f1
    0x2a553e8: mov    rdi,rax
    0x2a553eb: pop    rax
    0x2a553ec: jmp    1f25890 <GameCore::Definition::TurnSegment::GetName() const@plt>
    0x2a553f1: xor    eax,eax
    0x2a553f3: pop    rcx
    0x2a553f4: ret
    */
    xp2::unimplemented(0x2a553d0);
}

} // namespace xp2::GameCore::Phase

#include "xp2/GameCore/Censorship/functions.hpp"

namespace xp2::GameCore::Censorship {

// XP2 pending 0x2d32200
bool IsCivilizationAllowed(GameCore::Definition::CivilizationReference hCiv) {
    /* XP2 assembly
    0x2d32200: test   rdi,rdi
    0x2d32203: setne  al
    0x2d32206: ret
    */
    xp2::unimplemented(0x2d32200);
}

// XP2 pending 0x2d32210
bool IsTargetedGUID(const xp2::Types::GUID & kGUID) {
    /* XP2 assembly
    0x2d32210: xor    eax,eax
    0x2d32212: ret
    */
    xp2::unimplemented(0x2d32210);
}

} // namespace xp2::GameCore::Censorship

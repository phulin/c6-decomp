#include "GameCore/Censorship/functions.hpp"

namespace GameCore::Censorship {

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
bool IsTargetedGUID(const ::Types::GUID & kGUID) {
    /* XP2 assembly
    0x2d32210: xor    eax,eax
    0x2d32212: ret
    */
    xp2::unimplemented(0x2d32210);
}

} // namespace GameCore::Censorship

#include "xp2/GameCore/Reporting/Event/Type.hpp"

namespace xp2::GameCore::Reporting::Event {

// XP2 pending 0x2021020
Type::Type(unsigned int hType) {
    /* XP2 assembly
    0x2021020: mov    DWORD PTR [rdi],esi
    0x2021022: mov    DWORD PTR [rdi+0x4],0x0
    0x2021029: ret
    */
    xp2::unimplemented(0x2021020);
}

// XP2 pending 0x206dd00
Type::Type(unsigned int hType, unsigned int hSubType) {
    /* XP2 assembly
    0x206dd00: mov    DWORD PTR [rdi],esi
    0x206dd02: mov    DWORD PTR [rdi+0x4],edx
    0x206dd05: ret
    */
    xp2::unimplemented(0x206dd00);
}

} // namespace xp2::GameCore::Reporting::Event

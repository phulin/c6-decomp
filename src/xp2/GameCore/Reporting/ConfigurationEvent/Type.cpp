#include "xp2/GameCore/Reporting/ConfigurationEvent/Type.hpp"

namespace xp2::GameCore::Reporting::ConfigurationEvent {

// XP2 pending 0x263d870
Type::Type(unsigned int hType, unsigned int hSubType) {
    /* XP2 assembly
    0x263d870: mov    DWORD PTR [rdi],esi
    0x263d872: mov    DWORD PTR [rdi+0x4],edx
    0x263d875: ret
    */
    xp2::unimplemented(0x263d870);
}

} // namespace xp2::GameCore::Reporting::ConfigurationEvent

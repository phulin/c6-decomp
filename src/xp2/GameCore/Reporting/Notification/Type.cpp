#include "xp2/GameCore/Reporting/Notification/Type.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x242b880
Type::Type(unsigned int hType) {
    /* XP2 assembly
    0x242b880: mov    DWORD PTR [rdi],esi
    0x242b882: mov    DWORD PTR [rdi+0x4],0x0
    0x242b889: ret
    */
    xp2::unimplemented(0x242b880);
}

} // namespace xp2::GameCore::Reporting::Notification

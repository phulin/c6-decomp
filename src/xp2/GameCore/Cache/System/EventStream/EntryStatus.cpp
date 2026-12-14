#include "xp2/GameCore/Cache/System/EventStream/EntryStatus.hpp"

namespace xp2::GameCore::Cache::System::EventStream {

// XP2 pending 0x2706dc0
EntryStatus::EntryStatus() {
    /* XP2 assembly
    0x2706dc0: xorps  xmm0,xmm0
    0x2706dc3: movups XMMWORD PTR [rdi],xmm0
    0x2706dc6: mov    QWORD PTR [rdi+0x10],0x0
    0x2706dce: ret
    */
    xp2::unimplemented(0x2706dc0);
}

} // namespace xp2::GameCore::Cache::System::EventStream

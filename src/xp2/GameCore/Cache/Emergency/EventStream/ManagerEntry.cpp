#include "xp2/GameCore/Cache/Emergency/EventStream/ManagerEntry.hpp"

namespace xp2::GameCore::Cache::Emergency::EventStream {

// XP2 pending 0x2729150
ManagerEntry::ManagerEntry() {
    /* XP2 assembly
    0x2729150: jmp    1f9fea0 <GameCore::Cache::Emergency::Manager::Values::Values()@plt>
    */
    xp2::unimplemented(0x2729150);
}

// XP2 pending 0x27291d0
ManagerEntry::~ManagerEntry() {
    /* XP2 assembly
    0x27291d0: jmp    1f17090 <GameCore::Cache::Emergency::Manager::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27291d0);
}

// XP2 pending 0x272a440
ManagerEntry::ManagerEntry(GameCore::Cache::Emergency::EventStream::ManagerEntry &&) {
    /* XP2 assembly
    0x272a440: jmp    1e64e30 <GameCore::Cache::Emergency::Manager::Values::Values(GameCore::Cache::Emergency::Manager::Values&&)@plt>
    */
    xp2::unimplemented(0x272a440);
}

// XP2 pending 0x272b1d0
ManagerEntry::ManagerEntry(const GameCore::Cache::Emergency::EventStream::ManagerEntry &) {
    /* XP2 assembly
    0x272b1d0: jmp    1e0baa0 <GameCore::Cache::Emergency::Manager::Values::Values(GameCore::Cache::Emergency::Manager::Values const&)@plt>
    */
    xp2::unimplemented(0x272b1d0);
}

} // namespace xp2::GameCore::Cache::Emergency::EventStream

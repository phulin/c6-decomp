#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Emergency/Manager.hpp"

namespace GameCore::Cache::Emergency::EventStream {

class ManagerEntry {
public:
    // XP2 declaration 0x2729150
    ManagerEntry();
    // XP2 declaration 0x27291d0
    ~ManagerEntry();
    // XP2 declaration 0x272a440
    ManagerEntry(GameCore::Cache::Emergency::EventStream::ManagerEntry &&);
    // XP2 declaration 0x272b1d0
    ManagerEntry(const GameCore::Cache::Emergency::EventStream::ManagerEntry &);
private:
    GameCore::Cache::Emergency::Manager::Values m_kVariants;  // 0x0
};

} // namespace GameCore::Cache::Emergency::EventStream

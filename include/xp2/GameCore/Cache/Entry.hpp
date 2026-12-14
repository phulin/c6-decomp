#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache {

class Entry {
public:
    // XP2 declaration 0x27245d0
    // DWARF: Entry(GameCore::Cache::Dispatcher::SendEventHandler kSendHandler, GameCore::Cache::Dispatcher::CacheEventHandler kCacheHandler);
    Entry(xp2::Type<"GameCore::Cache::Dispatcher::SendEventHandler"> kSendHandler, xp2::Type<"GameCore::Cache::Dispatcher::CacheEventHandler"> kCacheHandler);
    // XP2 declaration 0x2725350
    Entry(GameCore::Cache::Entry &&);
    // XP2 declaration 0x27254b0
    GameCore::Cache::Entry & operator=(GameCore::Cache::Entry &&);
    // XP2 declaration 0x2725970
    Entry(const GameCore::Cache::Entry &);
private:
    xp2::Type<"GameCore::Cache::Dispatcher::SendEventHandler"> m_kSendHandler;  // 0x0
    xp2::Type<"GameCore::Cache::Dispatcher::CacheEventHandler"> m_kCacheHandler;  // 0x18
};

} // namespace xp2::GameCore::Cache

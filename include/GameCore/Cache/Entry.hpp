#pragma once

#include "GameCore/Cache/Dispatcher.hpp"

namespace GameCore::Cache {

class Entry {
public:
    Entry(Dispatcher::SendEventHandler kSendHandler, Dispatcher::CacheEventHandler kCacheHandler);
    Entry(GameCore::Cache::Entry &&);
    GameCore::Cache::Entry & operator=(GameCore::Cache::Entry &&);
    Entry(const GameCore::Cache::Entry &);
    Dispatcher::SendEventHandler m_kSendHandler;  // 0x0
    Dispatcher::CacheEventHandler m_kCacheHandler;  // 0x18
};

} // namespace GameCore::Cache

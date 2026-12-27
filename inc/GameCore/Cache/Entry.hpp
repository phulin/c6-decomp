#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Dispatcher.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "fastdelegate/FastDelegate3.hpp"

namespace GameCore::Cache {

struct Entry {
    GameCore::Cache::Dispatcher::SendEventHandler m_kSendHandler;
    GameCore::Cache::Dispatcher::CacheEventHandler m_kCacheHandler;
    Entry();
    // XP2 declaration 0x27245d0
    Entry(GameCore::Cache::Dispatcher::SendEventHandler kSendHandler, GameCore::Cache::Dispatcher::CacheEventHandler kCacheHandler);
};

} // namespace GameCore::Cache

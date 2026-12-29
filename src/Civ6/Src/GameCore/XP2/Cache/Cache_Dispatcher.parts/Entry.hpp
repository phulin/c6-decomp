#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameCore::Cache {

struct Entry {
    GameCore::Cache::Dispatcher::SendEventHandler m_kSendHandler;
    GameCore::Cache::Dispatcher::CacheEventHandler m_kCacheHandler;
    Entry();
    // XP2 declaration 0x27245d0
    Entry(GameCore::Cache::Dispatcher::SendEventHandler kSendHandler, GameCore::Cache::Dispatcher::CacheEventHandler kCacheHandler);
};

} // namespace GameCore::Cache

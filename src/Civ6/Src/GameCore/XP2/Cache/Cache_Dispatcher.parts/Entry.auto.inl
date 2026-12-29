#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.hpp"
namespace GameCore::Cache {
inline Entry::Entry(Dispatcher::SendEventHandler kSendHandler, Dispatcher::CacheEventHandler kCacheHandler)
    : m_kSendHandler(kSendHandler), m_kCacheHandler(kCacheHandler) {}
}

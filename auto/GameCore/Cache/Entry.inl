#pragma once
#include "GameCore/Cache/Entry.hpp"
namespace GameCore::Cache {
inline Entry::Entry(Dispatcher::SendEventHandler kSendHandler, Dispatcher::CacheEventHandler kCacheHandler)
    : m_kSendHandler(kSendHandler), m_kCacheHandler(kCacheHandler) {}
}

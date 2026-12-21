#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"
#include "GameCore/Cache/Entry.hpp"

namespace GameCore::Cache {

// Linux XP2 RVA 0x27245d0
Entry::Entry(Dispatcher::SendEventHandler kSendHandler, Dispatcher::CacheEventHandler kCacheHandler)
    : m_kSendHandler(kSendHandler), m_kCacheHandler(kCacheHandler) {}

} // namespace GameCore::Cache

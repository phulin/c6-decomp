#include "GameCore/Cache/Entry.hpp"

namespace GameCore::Cache {

// Linux XP2 RVA 0x27245d0
Entry::Entry(Dispatcher::SendEventHandler send, Dispatcher::CacheEventHandler cache)
    : m_kSendHandler(send), m_kCacheHandler(cache) {}

// Linux XP2 RVA 0x2725350
Entry::Entry(Entry&& other)
    : m_kSendHandler(other.m_kSendHandler), m_kCacheHandler(other.m_kCacheHandler) {}

// Linux XP2 RVA 0x27254b0
Entry& Entry::operator=(Entry&& other) {
    m_kSendHandler = other.m_kSendHandler;
    m_kCacheHandler = other.m_kCacheHandler;
    return *this;
}

// Linux XP2 RVA 0x2725970
Entry::Entry(const Entry& other)
    : m_kSendHandler(other.m_kSendHandler), m_kCacheHandler(other.m_kCacheHandler) {}

} // namespace GameCore::Cache

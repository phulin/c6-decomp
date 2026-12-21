#include <EASTL/hash_map.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>
#include <cstring>
#include <list>
#include <utility>

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Entry.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/StaticHeapAllocator.inl"
#include "String/PaletteAllocator.inl"

namespace Platform {
char * strcpy(char * destination, const char * source);
int strcmp(const char * left, const char * right);
}

namespace String {
static std::size_t Length(const char * text);
static char * Copy(char * destination, const char * source);
static int Compare(const char * left, const char * right);

static std::size_t Length(const char * text) {
    return std::strlen(text);
}

static char * Copy(char * destination, const char * source) {
    return Platform::strcpy(destination, source);
}

static int Compare(const char * left, const char * right) {
    return Platform::strcmp(left, right);
}
}

namespace GameCore::Cache {

using ComponentManagerPtr = std::unique_ptr<System::EventStream::IComponentManager>;
static std::list<ComponentManagerPtr> ms_kComponentManagers;
eastl::map<unsigned int, const char *> ms_mKeyToName;
String::PaletteAllocator<1024u, Platform::StaticHeapAllocator<5, 0>> ms_kNameBufferAllocator;
static bool ms_bEventStreamCacheUpdatesEnabled = true;
static eastl::hash_map<unsigned int, eastl::vector<Entry>> ms_mHandlers;
void GetEventData(const Data::TypedVariantMap & parameters, Events::EventData1 & data);

// Linux XP2 RVA 0x27231f0
void Dispatcher::RegisterEntryType(unsigned int hType, const char * pszName) {
    if (!pszName || !*pszName) return;

    const auto found = ms_mKeyToName.find(hType);
    if (found == ms_mKeyToName.end()) {
        const unsigned int length = String::Length(pszName);
        char * name = static_cast<char *>(ms_kNameBufferAllocator.Alloc(length + 1, 1));
        if (!name) return;

        String::Copy(name, pszName);
        ms_mKeyToName[hType] = name;
    } else {
        String::Compare(pszName, (*found).second);
    }
}

// Linux XP2 RVA 0x27232f0
void Dispatcher::RegisterEntryType(const char * pszName) {
    if (pszName && *pszName) RegisterEntryType(GameCore::Utilities::MakeHash(pszName), pszName);
}

// Linux XP2 RVA 0x2723320
const char * Dispatcher::GetEntryTypeName(unsigned int uiType) {
    eastl::map<unsigned int, const char *>::const_iterator found = ms_mKeyToName.find(uiType);
    if (found != ms_mKeyToName.end()) return (*found).second;
    return "";
}

// Linux XP2 RVA 0x27233a0
void Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager * pkComponentManager) {
    ms_kComponentManagers.push_back(ComponentManagerPtr(pkComponentManager));
}

// Linux XP2 RVA 0x2723400
void Dispatcher::Register(unsigned int hEvent, Dispatcher::SendEventHandler kSendEventHandler, Dispatcher::CacheEventHandler kCacheEventHandler) {
    const auto found = ms_mHandlers.find(hEvent);
    eastl::vector<Entry> * entries;
    if (found != ms_mHandlers.end()) {
        entries = &(*found).second;
    } else {
        eastl::vector<Entry> empty;
        eastl::pair<const unsigned int, eastl::vector<Entry>> pair(
            static_cast<const unsigned int &>(hEvent),
            static_cast<const eastl::vector<Entry> &>(empty));
        const auto inserted = ms_mHandlers.insert(pair);
        entries = &inserted.first->second;
    }
    entries->push_back(Entry(kSendEventHandler, kCacheEventHandler));
}

// Linux XP2 RVA 0x2723550
void Dispatcher::Send(unsigned int hEvent, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!AreUpdatesEnabled()) return;

    const auto found = ms_mHandlers.find(hEvent);
    if (found != ms_mHandlers.end()) {
        Events::EventData1 data;
        if (pkEventVariantMap) GetEventData(*pkEventVariantMap, data);

        auto & entries = (*found).second;
        for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
            if (!entry->m_kSendHandler.empty())
                entry->m_kSendHandler(hEvent, &data, pkEventVariantMap);
        }
    }
}

// Linux XP2 RVA 0x2723640
bool Dispatcher::AreUpdatesEnabled() {
    return ms_bEventStreamCacheUpdatesEnabled;
}

// Linux XP2 RVA 0x2723e40
void Dispatcher::Receive(const GameCore::Events::CacheEventData & kEvent) {
    const auto found = ms_mHandlers.find(kEvent.hType);
    if (found != ms_mHandlers.end()) {
        auto & entries = (*found).second;
        for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
            if (!entry->m_kCacheHandler.empty()) entry->m_kCacheHandler(kEvent);
        }
    }
}

// Linux XP2 RVA 0x2723ef0
bool Dispatcher::EnableUpdates(bool bState) {
    return std::exchange(ms_bEventStreamCacheUpdatesEnabled, bState);
}

static unsigned ms_uiMaxIdleReserveBytes = 32768;

// Linux XP2 RVA 0x2723f00
unsigned int Dispatcher::GetMaxIdleReserveBytes() {
    return ms_uiMaxIdleReserveBytes;
}

// Linux XP2 RVA 0x2723f10
void Dispatcher::SetMaxIdleReserveBytes(unsigned int bytes) {
    ms_uiMaxIdleReserveBytes = bytes;
}

// Linux XP2 RVA 0x2723f20
unsigned int Dispatcher::GetMaxIdleReserveEntries(unsigned int entrySize) {
    const unsigned bytes = GetMaxIdleReserveBytes();
    return entrySize && bytes ? bytes / entrySize : 0;
}

} // namespace GameCore::Cache

#include "String/Buffer.inl"
#include "GameCore/Cache/Game/Economic/EventStream/Manager.hpp"
#include "GameCore/Cache/GameHeroesManager/EventStream/Manager.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Manager.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Manager.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/Manager.hpp"
#include "GameCore/Cache/Emergency/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/Manager.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Manager.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Manager.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Manager.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Manager.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Manager.hpp"
#include "GameCore/Cache/Unit/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerAi/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.hpp"
#include "GameCore/Cache/Player/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "GameCore/Cache/Map/EventStream/Manager.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/Manager.hpp"
#include "GameCore/Cache/GameEras/EventStream/Manager.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/Manager.hpp"
#include "GameCore/Cache/GameVictory/EventStream/Manager.hpp"
#include "GameCore/Cache/GameReligion/EventStream/Manager.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/Manager.hpp"
#include "GameCore/Cache/GameNationalParks/EventStream/Manager.hpp"
#include "GameCore/Cache/GameGreatPeople/EventStream/Manager.hpp"
#include "GameCore/Cache/Game/EventStream/Manager.hpp"
#include "GameCore/Cache/District/EventStream/Manager.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Manager.hpp"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"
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
#include "au/GameCore/Cache/Dispatcher.cpp.h"

namespace Platform {
char * strcpy(char * destination, const char * source);
int strcmp(const char * left, const char * right);
}

namespace String {
static char * Copy(char * destination, const char * source);
static int Compare(const char * left, const char * right);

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

// Linux XP2 RVA 0x2723650
static void GetEventData(const Data::TypedVariantMap & parameters, Events::EventData1 & data) {
    for (auto iterator = parameters.Begin(); iterator != parameters.End(); ++iterator) {
        const unsigned int key = (*iterator).first;
        switch (key) {
        case 0xa1e5a149:
            data.hSubType = static_cast<unsigned int>((*iterator).second.GetValue());
            break;
        case 0xd6fcf3e4:
            if ((*iterator).second.GetType() == Data::VariantValueType::dvt_Float)
                data.fData1 = static_cast<float>((*iterator).second.GetValue());
            else
                data.iData1 = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0xa1fbc372:
            if ((*iterator).second.GetType() == Data::VariantValueType::dvt_Float)
                data.fData2 = static_cast<float>((*iterator).second.GetValue());
            else
                data.iData2 = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0xc4d568d1:
            if ((*iterator).second.GetType() == Data::VariantValueType::dvt_char8 && (*iterator).second.GetElementCount())
                data.pszMessage = static_cast<const char *>((*iterator).second.GetValue());
            break;
        case 0x8c468e3c:
            data.kLocation = *(*iterator).second.GetValue().GetAs<GameCore::PlotCoord>();
            break;
        case 0x53777b05:
            data.kLocation.x = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0x4a6c4a44:
            data.kLocation.y = static_cast<int>((*iterator).second.GetValue());
            break;
        case 0xf0548bb7: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::UnitID>();
            data.kUnit1.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x8753bb21: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::UnitID>();
            data.kUnit2.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x23739f42: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::CityID>();
            data.kCity1.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x5474afd4: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::CityID>();
            data.kCity2.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0xf343dc5a: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::DistrictID>();
            data.kDistrict1.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0x8444eccc: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::DistrictID>();
            data.kDistrict2.ComponentID::Set(source->GetOwner(), source->GetID());
            break;
        }
        case 0xd6ee6f87:
            data.kUnit1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x1a446f19:
            data.kUnit2.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x438a2440:
            data.kUnit1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0xfb364325:
            data.kUnit2.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x3fefdf17:
            data.kCity1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0xf345df89:
            data.kCity2.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x7b21f796:
            data.kCity1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0xc39d90f3:
            data.kCity2.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x65677463:
            data.kDistrict1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0xa9cd74fd:
            data.kDistrict2.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            break;
        case 0x949929e4:
            data.kDistrict1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x2c254e81:
            data.kDistrict2.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            break;
        case 0x064207e2: {
            const auto * source = (*iterator).second.GetValue().GetAs<GameCore::Player::ComponentID>();
            data.kComponentID1.Set(source->GetOwner(), source->GetID());
            data.kComponentID1.SetType(GameCore::Player::ComponentID::IMPROVEMENT);
            break;
        }
        case 0x82dc566d:
            data.kComponentID1.SetOwner(static_cast<GameCore::PlayerTypes>(static_cast<int>((*iterator).second.GetValue())));
            data.kComponentID1.SetType(GameCore::Player::ComponentID::IMPROVEMENT);
            break;
        case 0x4a1faafb:
            data.kComponentID1.SetID(static_cast<unsigned int>((*iterator).second.GetValue()));
            data.kComponentID1.SetType(GameCore::Player::ComponentID::IMPROVEMENT);
            break;
        }
    }
}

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
    if (found != ms_mHandlers.end()) {
        (*found).second.push_back(Entry(kSendEventHandler, kCacheEventHandler));
    } else {
        using Entries = eastl::vector<Entry>;
        using HandlerPair = eastl::pair<const unsigned int, Entries>;
        const auto inserted = ms_mHandlers.insert(static_cast<const HandlerPair&>(
            HandlerPair(static_cast<const unsigned int&>(hEvent), static_cast<const Entries&>(Entries()))));
        inserted.first->second.push_back(Entry(kSendEventHandler, kCacheEventHandler));
    }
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

// Linux XP2 RVA 0x2723fe0
void GameCore::Cache::Dispatcher::DoProfile() { LogStatus(); }

namespace GameCore::Cache {

// Linux XP2 RVA 0x2723f40
void Dispatcher::LogStatus() {
    auto* log = GetLogFile();
    if (!log || !log->IsEnabled()) return;
    log->Message("Turn: %d", Game::GetInstance().GetCurrentGameTurn());
    for (auto& manager : ms_kComponentManagers) manager->LogStatus();
}

} // namespace GameCore::Cache

namespace GameCore::Cache {

// Linux XP2 RVA 0x2723fc0
Interfaces::ILogFile1* Dispatcher::GetLogFile() {
    return GameCore::Context::Globals::GetLogging()->GetLogFile(0x81646182u);
}

// Linux XP2 RVA 0x27230d0
void Dispatcher::Uninitialize() {
    ms_bEventStreamCacheUpdatesEnabled = false;
    AiGrandStrategic::EventStream::Manager::Uninitialize();
    CityBuildings::EventStream::Manager::Uninitialize();
    CityBuildQueue::EventStream::Manager::Uninitialize();
    CityCitizens::EventStream::Manager::Uninitialize();
    City::EventStream::Manager::Uninitialize();
    District::EventStream::Manager::Uninitialize();
    Game::EventStream::Manager::Uninitialize();
    GameGreatPeople::EventStream::Manager::Uninitialize();
    GameNationalParks::EventStream::Manager::Uninitialize();
    Game::Fallout::EventStream::Manager::Uninitialize();
    GameReligion::EventStream::Manager::Uninitialize();
    GameVictory::EventStream::Manager::Uninitialize();
    GameHistoryManager::EventStream::Manager::Uninitialize();
    GameEras::EventStream::Manager::Uninitialize();
    ObjectPairing::EventStream::Manager::Uninitialize();
    Map::EventStream::Manager::Uninitialize();
    PlayerCulture::EventStream::Manager::Uninitialize();
    Player::EventStream::Manager::Uninitialize();
    PlayerGreatPeoplePoints::EventStream::Manager::Uninitialize();
    PlayerInfluence::EventStream::Manager::Uninitialize();
    PlayerInfluenceMap::EventStream::Manager::Uninitialize();
    PlayerReligion::EventStream::Manager::Uninitialize();
    PlayerTechs::EventStream::Manager::Uninitialize();
    PlayerResources::EventStream::Manager::Uninitialize();
    PlayerStats::EventStream::Manager::Uninitialize();
    PlayerTrade::EventStream::Manager::Uninitialize();
    PlayerTreasury::EventStream::Manager::Uninitialize();
    PlayerDiplomacy::EventStream::Manager::Uninitialize();
    PlayerAi::EventStream::Manager::Uninitialize();
    Unit::EventStream::Manager::Uninitialize();
    UnitGreatPerson::EventStream::Manager::Uninitialize();
    UnitRockBand::EventStream::Manager::Uninitialize();
    UnitExperience::EventStream::Manager::Uninitialize();
    UnitTrade::EventStream::Manager::Uninitialize();
    UnitArchaeology::EventStream::Manager::Uninitialize();
    PlayerWMDs::EventStream::Manager::Uninitialize();
    PlayerImprovements::EventStream::Manager::Uninitialize();
    PlayerGovernors::EventStream::Manager::Uninitialize();
    Emergency::EventStream::Manager::Uninitialize();
    Map::Terrain::EventStream::Manager::Uninitialize();
    Game::Climate::EventStream::Manager::Uninitialize();
    UnitAbility::EventStream::Manager::Uninitialize();
    GameHeroesManager::EventStream::Manager::Uninitialize();
    Game::Economic::EventStream::Manager::Uninitialize();
    ms_mHandlers.clear();
    ms_kComponentManagers.clear();
    ms_mKeyToName.clear();
    ms_kNameBufferAllocator.Release();
}

} // namespace GameCore::Cache

#ifdef _MSC_VER
void GameCore::Cache::Dispatcher::CachingEventPlaybackComplete() {
    for (auto& manager : ms_kComponentManagers) manager->CachingEventPlaybackComplete();
}
#endif

#ifdef _MSC_VER

#include "auto/GameCore/Cache/Game/Economic/EventStream/Manager.inl"
#include "auto/GameCore/Cache/GameHeroesManager/EventStream/Manager.inl"
namespace GameCore::Cache {
void Dispatcher::Initialize() {
    auto* logging = GameCore::Context::Globals::GetLogging();
    logging->SetLogFileName(0x81646182u, L"CacheDispatcher.csv", 0, nullptr);
    logging->SetTypeEnabled(0x81646182u, logging->IsEnabled(0x949cdc80u));
    Uninitialize();
    AiGrandStrategic::EventStream::Manager::Initialize();
    CityBuildings::EventStream::Manager::Initialize();
    CityBuildQueue::EventStream::Manager::Initialize();
    CityCitizens::EventStream::Manager::Initialize();
    City::EventStream::Manager::Initialize();
    District::EventStream::Manager::Initialize();
    Game::EventStream::Manager::Initialize();
    GameGreatPeople::EventStream::Manager::Initialize();
    GameNationalParks::EventStream::Manager::Initialize();
    Game::Fallout::EventStream::Manager::Initialize();
    GameReligion::EventStream::Manager::Initialize();
    GameVictory::EventStream::Manager::Initialize();
    GameHistoryManager::EventStream::Manager::Initialize();
    GameEras::EventStream::Manager::Initialize();
    ObjectPairing::EventStream::Manager::Initialize();
    Map::EventStream::Manager::Initialize();
    PlayerCulture::EventStream::Manager::Initialize();
    Player::EventStream::Manager::Initialize();
    PlayerGreatPeoplePoints::EventStream::Manager::Initialize();
    PlayerInfluence::EventStream::Manager::Initialize();
    PlayerInfluenceMap::EventStream::Manager::Initialize();
    PlayerReligion::EventStream::Manager::Initialize();
    PlayerTechs::EventStream::Manager::Initialize();
    PlayerResources::EventStream::Manager::Initialize();
    PlayerStats::EventStream::Manager::Initialize();
    PlayerTrade::EventStream::Manager::Initialize();
    PlayerTreasury::EventStream::Manager::Initialize();
    PlayerDiplomacy::EventStream::Manager::Initialize();
    PlayerAi::EventStream::Manager::Initialize();
    Unit::EventStream::Manager::Initialize();
    UnitGreatPerson::EventStream::Manager::Initialize();
    UnitRockBand::EventStream::Manager::Initialize();
    UnitExperience::EventStream::Manager::Initialize();
    UnitTrade::EventStream::Manager::Initialize();
    UnitArchaeology::EventStream::Manager::Initialize();
    PlayerWMDs::EventStream::Manager::Initialize();
    PlayerImprovements::EventStream::Manager::Initialize();
    PlayerGovernors::EventStream::Manager::Initialize();
    Emergency::EventStream::Manager::Initialize();
    Map::Terrain::EventStream::Manager::Initialize();
    Game::Climate::EventStream::Manager::Initialize();
    UnitAbility::EventStream::Manager::Initialize();
    GameHeroesManager::EventStream::Manager::Initialize();
    Game::Economic::EventStream::Manager::Initialize();
    ms_bEventStreamCacheUpdatesEnabled = true;
}

} // namespace GameCore::Cache
#endif

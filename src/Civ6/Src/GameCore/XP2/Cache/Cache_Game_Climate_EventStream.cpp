#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273cbc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_Climate_EventStream.cpp"),
        48, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_CLIMATE_EVENT");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_RESOURCE_CONSUMED");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_STORM");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_DROUGHT");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_CARBON_SEQUESTERED");
    RegisterEvents();
}

// Linux XP2 RVA 0x273ce80
const char * Manager::GetName() const {
    return "GameClimate";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ClimateEventEntry>, 1152> ms_aClimateEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ResourceConsumedEntry>, 768> ms_aResourceConsumedInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<StormEntry>, 2176> ms_aStormInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<DroughtEntry>, 1664> ms_aDroughtInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<CarbonSequesteredEntry>, 512> ms_aCarbonSequesteredInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<OneOffEntry>, 1408> ms_aOneOffInstances;

// Linux XP2 RVA 0x273ce20
void Manager::Uninitialize() {
    ms_aClimateEventInstances.destroy();
    ms_aResourceConsumedInstances.destroy();
    ms_aStormInstances.destroy();
    ms_aDroughtInstances.destroy();
    ms_aCarbonSequesteredInstances.destroy();
    ms_aOneOffInstances.destroy();
}

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273d900
void Manager::OnClimateCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273d910
void Manager::OnClimateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(-1129745441), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(0), 0xffffffff, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273d8e0
void Manager::OnResourceConsumedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(30713988), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1), 0xffffffff, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273d830
void Manager::Destroy(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID) {
    if (eType <= static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1158933001)) {
        if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(-1129745441)) {
            if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(30713988)) {
                if (eType == static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(200534196)) {
                    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512> >(ms_aCarbonSequesteredInstances, uiID);
                    return;
                }
                return;
            }
            GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768> >(ms_aResourceConsumedInstances, uiID);
            return;
        }
        GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152> >(ms_aClimateEventInstances, uiID);
        return;
    }
    if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1158933002)) {
        if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1965328811)) {
            if (eType == static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1988864317)) {
                GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176> >(ms_aStormInstances, uiID);
                return;
            }
            return;
        }
        GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664> >(ms_aDroughtInstances, uiID);
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408> >(ms_aOneOffInstances, uiID);
}

// Linux XP2 RVA 0x273ce90
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xbca973df;
    kList.back().m_uiAllocated = ms_aClimateEventInstances.size();
    kList.back().m_uiReserved = ms_aClimateEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aClimateEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aClimateEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x1d4a884;
    kList.back().m_uiAllocated = ms_aResourceConsumedInstances.size();
    kList.back().m_uiReserved = ms_aResourceConsumedInstances.capacity();
    kList.back().m_uiNodeSize = ms_aResourceConsumedInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aResourceConsumedInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x768ba93d;
    kList.back().m_uiAllocated = ms_aStormInstances.size();
    kList.back().m_uiReserved = ms_aStormInstances.capacity();
    kList.back().m_uiNodeSize = ms_aStormInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aStormInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x752489ab;
    kList.back().m_uiAllocated = ms_aDroughtInstances.size();
    kList.back().m_uiReserved = ms_aDroughtInstances.capacity();
    kList.back().m_uiNodeSize = ms_aDroughtInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aDroughtInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xbf3e8b4;
    kList.back().m_uiAllocated = ms_aCarbonSequesteredInstances.size();
    kList.back().m_uiReserved = ms_aCarbonSequesteredInstances.capacity();
    kList.back().m_uiNodeSize = ms_aCarbonSequesteredInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aCarbonSequesteredInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x4513ea0a;
    kList.back().m_uiAllocated = ms_aOneOffInstances.size();
    kList.back().m_uiReserved = ms_aOneOffInstances.capacity();
    kList.back().m_uiNodeSize = ms_aOneOffInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aOneOffInstances.max_allocated();
}

// Linux XP2 RVA 0x273d990
void Manager::OnCarbonSequestered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(200534196), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1), static_cast<unsigned int>(pkEventVariantMap->GetVariant(0x57c6ed)), C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273d9c0
void Manager::OnDroughtAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1965328811), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1), static_cast<unsigned int>(pkEventVariantMap->GetVariant(0x57c6ed)), C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273d9f0
void Manager::OnDroughtRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1965328811), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(2), static_cast<unsigned int>(pkEventVariantMap->GetVariant(0x57c6ed)), C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273da20
void Manager::OnOneOff(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1158933002), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1), static_cast<unsigned int>(pkEventVariantMap->GetVariant(0x57c6ed)), C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273d930
void Manager::OnStormAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1988864317), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1), static_cast<unsigned int>(pkEventVariantMap->GetVariant(0x57c6ed)), C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273d960
void Manager::OnStormChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    Add(hEvent, static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1988864317), static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(0), static_cast<unsigned int>(pkEventVariantMap->GetVariant(0x57c6ed)), C6_CACHE_FULL);
}

// Linux XP2 RVA 0x273d580
void Manager::Process(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID) {
    if (eType <= static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1158933001)) {
        if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(-1129745441)) {
            if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(30713988)) {
                if (eType == static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(200534196) && ms_aCarbonSequesteredInstances.is_element_valid(uiID)) {
                    auto& value = ms_aCarbonSequesteredInstances[uiID];
                    GameCore::Cache::Context::EditMap();
                    if (value.data.m_eCommand <= static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1)) {
                        auto& climateHandler = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
                        climateHandler.Add(value.data.m_kValues);
                    }
                    Destroy(eType, uiID);
                    return;
                }
                return;
            }
            if (ms_aResourceConsumedInstances.is_element_valid(uiID)) {
                auto& value2 = ms_aResourceConsumedInstances[uiID];
                GameCore::Cache::Context::EditMap();
                if (value2.data.m_eCommand == static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1)) {
                    auto& climateHandler2 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
                    climateHandler2.Add(value2.data.m_kValues);
                }
                Destroy(eType, uiID);
                return;
            }
            return;
        }
        if (ms_aClimateEventInstances.is_element_valid(uiID)) {
            auto& value3 = ms_aClimateEventInstances[uiID];
            auto& climateHandler3 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
            climateHandler3.Update(value3.data.m_kValues);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1158933002)) {
        if (eType != static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1965328811)) {
            if (eType == static_cast<GameCore::Cache::Game::Climate::EventStream::Type>(1988864317) && ms_aStormInstances.is_element_valid(uiID)) {
                auto& value4 = ms_aStormInstances[uiID];
                GameCore::Cache::Context::EditMap();
                if (value4.data.m_eCommand != static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(0)) {
                    if (value4.data.m_eCommand == static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1)) {
                        auto& climateHandler4 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
                        climateHandler4.Add(value4.data.m_kValues);
                    }
                } else {
                    auto& climateHandler5 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
                    climateHandler5.Update(value4.data.m_kValues);
                }
                Destroy(eType, uiID);
                return;
            }
            return;
        }
        if (ms_aDroughtInstances.is_element_valid(uiID)) {
            auto& value5 = ms_aDroughtInstances[uiID];
            GameCore::Cache::Context::EditMap();
            if (value5.data.m_eCommand != static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(2)) {
                if (value5.data.m_eCommand == static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1)) {
                    auto& climateHandler6 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
                    climateHandler6.Add(value5.data.m_kValues);
                }
            } else {
                auto& climateHandler7 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
                climateHandler7.Update(value5.data.m_kValues);
            }
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aOneOffInstances.is_element_valid(uiID)) {
        auto& value6 = ms_aOneOffInstances[uiID];
        GameCore::Cache::Context::EditMap();
        if (value6.data.m_eCommand <= static_cast<GameCore::Cache::Game::Climate::EventStream::Command>(1)) {
            auto& climateHandler8 = GameCore::Cache::Game::Climate::Manager::Edit().EditClimateHandler();
            climateHandler8.Add(value6.data.m_kValues);
        }
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x273cc40
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xd7c38a3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnResourceConsumedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2bea7bcb, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x13b135e4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnStormAdded), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x21e62149, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnStormChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xaef5f54f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnCarbonSequestered), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7f2abd3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnDroughtAdded), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa5168c8e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnDroughtRemoved), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd548fc58, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnOneOff), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Climate::EventStream::Manager::OnClimateCacheUpdate));
}

} // namespace GameCore::Cache::Game::Climate::EventStream

#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
namespace GameCore::Cache::Game::Climate::EventStream {

// The Windows event callbacks share a single out-of-line dispatcher.
__declspec(noinline) uint Manager::Add(uint event, Type type, Command command, uint id, bool) {
    uint index = ~0u;
    switch (type) {
    case Type::GAME_CLIMATE_EVENT: {
        ClimateEventEntry entry;
        Climate::Manager::Get().GetClimateHandler().Fill(&entry.m_kValues);
        entry.m_eCommand = command;
        index = ms_aClimateEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<ClimateEventEntry>(entry));
        break;
    }
    case Type::GAME_CLIMATE_RESOURCE_CONSUMED: {
        ResourceConsumedEntry entry;
        Climate::Manager::Get().GetClimateHandler().Fill(&entry.m_kValues);
        entry.m_eCommand = command;
        index = ms_aResourceConsumedInstances.Alloc(BlockAllocatorEventStreamNodePolicy<ResourceConsumedEntry>(entry));
        break;
    }
    case Type::GAME_CLIMATE_CARBON_SEQUESTERED: {
        if (command != Command::ADD && command != Command::UPDATE) break;
        CarbonSequesteredEntry entry;
        Climate::Manager::Get().GetClimateHandler().Fill(&entry.m_kValues);
        entry.m_eCommand = command;
        index = ms_aCarbonSequesteredInstances.Alloc(BlockAllocatorEventStreamNodePolicy<CarbonSequesteredEntry>(entry));
        break;
    }
    case Type::GAME_CLIMATE_STORM: {
        if (command != Command::ADD && command != Command::UPDATE) break;
        StormEntry entry;
        entry.m_kValues.m_uiID = id;
        Climate::Manager::Get().GetClimateHandler().Fill(&entry.m_kValues);
        entry.m_eCommand = command;
        index = ms_aStormInstances.Alloc(BlockAllocatorEventStreamNodePolicy<StormEntry>(entry));
        break;
    }
    case Type::GAME_CLIMATE_DROUGHT: {
        if (command != Command::ADD && command != Command::REMOVE) break;
        DroughtEntry entry;
        entry.m_kValues.m_uiID = id;
        Climate::Manager::Get().GetClimateHandler().Fill(&entry.m_kValues);
        entry.m_eCommand = command;
        index = ms_aDroughtInstances.Alloc(BlockAllocatorEventStreamNodePolicy<DroughtEntry>(entry));
        break;
    }
    case Type::GAME_CLIMATE_ONE_OFF: {
        if (command != Command::ADD && command != Command::UPDATE) break;
        OneOffEntry entry;
        Climate::Manager::Get().GetClimateHandler().Fill(&entry.m_kValues);
        entry.m_eCommand = command;
        index = ms_aOneOffInstances.Alloc(BlockAllocatorEventStreamNodePolicy<OneOffEntry>(entry));
        break;
    }

    }
    if (index != ~0u)
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
            event, GameCore::Events::CacheEventStreamID(static_cast<uint>(type), index));
    return index;
}

} // namespace GameCore::Cache::Game::Climate::EventStream
#endif

#ifdef _MSC_VER

namespace GameCore::Cache::Game::Climate {

StormUpdateData::StormUpdateData() : m_uiID(~0u) {}
DroughtUpdateData::DroughtUpdateData() : m_uiID(~0u) {}

} // namespace GameCore::Cache::Game::Climate
#endif

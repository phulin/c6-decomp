#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream { class CoastalLowLandEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Map::Terrain::EventStream {

using CoastalLowLandEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>;

} // namespace GameCore::Cache::Map::Terrain::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815770
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Map_Terrain_EventStream.cpp"),
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("COASTALLOWLAND");
    RegisterEvents();
}

// Linux XP2 RVA 0x2815860
const char * Manager::GetName() const {
    return "PlayerDiplomacy";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<CoastalLowLandEntry>, 896> ms_aPlotEventInstances;

// Linux XP2 RVA 0x2815840
void Manager::Uninitialize() {
    ms_aPlotEventInstances.destroy();
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815af0
void Manager::OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x2815b00
void Manager::OnPlotTerrainStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishMapPlotCacheUpdate(hEvent, static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(2), pkEventData->kLocation);
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815870
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x8c98e5fd;
    kList.back().m_uiAllocated = ms_aPlotEventInstances.size();
    kList.back().m_uiReserved = ms_aPlotEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlotEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlotEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2815990
void Manager::Process(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID) {
    if (eType == static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(-1936136707) && ms_aPlotEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aPlotEventInstances[uiID];
        if (value.data.m_eCommand != static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(0)) {
            if (value.data.m_eCommand != static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(1)) {
                if (value.data.m_eCommand == static_cast<GameCore::Cache::Map::Terrain::EventStream::Command>(2)) {
                    auto& coastalLowlands = GameCore::Cache::Map::Terrain::Manager::Edit().EditCoastalLowlands();
                    coastalLowlands.Update(value.data.m_kCoastalLowland);
                }
            } else {
                auto& coastalLowlands2 = GameCore::Cache::Map::Terrain::Manager::Edit().EditCoastalLowlands();
                coastalLowlands2.Remove(value.data.m_kCoastalLowland.m_iPlotIndex);
            }
        } else {
            auto& coastalLowlands3 = GameCore::Cache::Map::Terrain::Manager::Edit().EditCoastalLowlands();
            coastalLowlands3.Add(value.data.m_kCoastalLowland);
        }
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x28157c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xb3269430, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainSubTypeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnMapPlotCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfc5eac6e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnPlotTerrainStateChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Map::Terrain::EventStream::Manager::OnMapPlotCacheUpdate));
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815b10
void Manager::PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::Terrain::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation) {
    auto* plot = GameCore::Map::GetInstance().GetPlot(kLocation);
    if (plot) {
        const auto add = Add(static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(-1936136707), eCommand, plot, C6_CACHE_FULL);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x8c98e5fd, add));
        }
    }
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815a40
void Manager::Destroy(GameCore::Cache::Map::Terrain::EventStream::Type eType, uint uiID) {
    if (eType == static_cast<GameCore::Cache::Map::Terrain::EventStream::Type>(-1936136707)) GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896> >(ms_aPlotEventInstances, uiID);
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

#ifdef _MSC_VER
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"

namespace GameCore::Cache::Map::Terrain::EventStream {

uint Manager::Add(Type type, Command command, const GameCore::Map::Plot::Instance* plot, bool) {
    if (type != Type::COASTALLOWLAND) return 0xffffffffu;
    CoastalLowLandEntry entry;
    entry.m_eCommand = command;
    if (command == Command::REMOVE)
        entry.m_kCoastalLowland.m_iPlotIndex = plot->GetIndex();
    else if (!Terrain::Manager::Get().FillCacheFromSource(plot->GetIndex(), &entry.m_kCoastalLowland))
        return 0xffffffffu;
    return ms_aPlotEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<CoastalLowLandEntry>(entry));
}

void Manager::OnPlotTerrainSubTypeChanged(uint event, const Events::EventData1* data,
                                          const ::Data::TypedVariantMap* properties) {
    if (!properties) return;
    const auto* removed = properties->FindVariant(0xbcf3a3cbu);
    Command command = Command::REMOVE;
    if (!removed || !static_cast<bool>(*removed)) {
        const auto* added = properties->FindVariant(0x06e05ff7u);
        command = added && static_cast<bool>(*added) ? Command::ADD : Command::UPDATE;
    }
    PublishMapPlotCacheUpdate(event, command, data->kLocation);
}

} // namespace GameCore::Cache::Map::Terrain::EventStream
#endif

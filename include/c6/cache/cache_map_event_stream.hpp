#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::Manager
namespace GameCore::Cache::Map::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27bd630
    Manager();
    // XP2 declaration 0x27bc6c0
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::Map::Plot::Instance * pkPlot, bool bChildObjects);
    // XP2 declaration 0x27bc800
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, GameCore::PlayerTypes ePlayer, const GameCore::Map::Player::Visibility::Instance * pkVisibility, uint uiPlotIndex, GameCore::VisibilityLayerTypes eLayerType, bool bChildObjects);
    // XP2 declaration 0x27bc750
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::Command eCommand, uint uiPlotIndex, uint hKey, Data::VariantContainer * pkProperties);
    // XP2 declaration 0x27bc890
    static uint Add(GameCore::Cache::Map::EventStream::Type eType, GameCore::Cache::Map::EventStream::PlotAppealEntry && kEntry);
    // XP2 declaration 0x27bc8d0
    static void Process(GameCore::Cache::Map::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27bca90
    static void Destroy(GameCore::Cache::Map::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27bcaf0
    static void Clear();
    // XP2 declaration 0x27bbdd0
    static void Initialize();
    // XP2 declaration 0x27bc440
    static void Uninitialize();
    // XP2 declaration 0x27bcee0
    static void PublishMapPlotCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27bd370
    static void PublishVisibilityCacheUpdate(uint hEvent, GameCore::Cache::Map::EventStream::Command eCommand, const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer, GameCore::VisibilityLayerTypes eLayer);
    // XP2 declaration 0x27bd050
    static void PublishMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, bool bForceRemove);
    // XP2 declaration 0x27bd2c0
    static void PublishAdjacentMapPlotImprovementYieldCacheUpdate(uint hEvent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x27bcf60
    static void PublishMapPlotCacheDynamicPropertyUpdate(uint hEvent, const GameCore::PlotCoord & kLocation, uint uiKey);
    // XP2 declaration 0x27bc490
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27bc4a0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27bbe40
    static void RegisterEvents();
    // XP2 declaration 0x27bc480
    static void UnregisterEvents();
    // XP2 declaration 0x27bcb20
    static void OnResourceAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb40
    static void OnResourceRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb80
    static void OnResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb90
    static void OnResourceVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcbe0
    static void OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcc20
    static void OnImprovementRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcc60
    static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcca0
    static void OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bccf0
    static void OnPlotVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd50
    static void OnPlotTerrainChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd60
    static void OnPlotMarkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd70
    static void OnPlotOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd80
    static void OnPlotWorkersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd40
    static void OnPlotStateChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcd90
    static void OnPlotRiversChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcda0
    static void OnPlotCliffsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcdb0
    static void OnPlotFeatureChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcdc0
    static void OnPlotPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcdd0
    static void OnPlotPassabilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcde0
    static void OnPlotAppealChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcea0
    static void OnRouteAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bceb0
    static void OnRouteRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcec0
    static void OnRouteChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27bcb30
    static void OnMapPlotCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotAppealEntry
namespace GameCore::Cache::Map::EventStream {
class PlotAppealEntry {
public:
    // XP2 declaration 0x27bde60
    PlotAppealEntry();
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // offset 0x0
    uint m_uiPlotIndex;  // offset 0x4
    GameCore::Cache::Map::EventStream::PlotAppealEntryValue m_kAppeal;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotAppealEntryValue
namespace GameCore::Cache::Map::EventStream {
struct PlotAppealEntryValue {
public:
    int m_iAppeal;  // offset 0x0
    // XP2 declaration 0x27be1d0
    PlotAppealEntryValue();
    // XP2 declaration 0x27bde70
    void Set(int iAppeal);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotEntry
namespace GameCore::Cache::Map::EventStream {
class PlotEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Map::Plot::Reflection::Constants1 m_kConstants;  // offset 0x4
    GameCore::Map::Plot::Reflection::Variants1 m_kVariants;  // offset 0x18
    GameCore::Map::Plot::Reflection::CacheVariants1 m_kCacheVariants;  // offset 0x2a
    GameCore::Map::Plot::Reflection::CityAttributes1 m_kCityAttributes;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::PlotPropertiesEntry
namespace GameCore::Cache::Map::EventStream {
class PlotPropertiesEntry {
public:
    // XP2 declaration 0x27bbd40
    PlotPropertiesEntry();
    // XP2 declaration 0x27bbd50
    PlotPropertiesEntry(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & rhs);
    // XP2 declaration 0x27bbd70
    PlotPropertiesEntry(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && rhs);
    // XP2 declaration 0x27bbda0
    ~PlotPropertiesEntry();
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // offset 0x0
    uint m_uiPlotIndex;  // offset 0x4
    uint m_hKey;  // offset 0x8
    Data::VariantContainer * m_pkProperties;  // offset 0x10
    bool m_bSingleVariant;  // offset 0x18
    // XP2 declaration 0x27bbdb0
    void Clear();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Map::EventStream::VisibilityEntry
namespace GameCore::Cache::Map::EventStream {
class VisibilityEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::PlayerTypes m_ePlayer;  // offset 0x4
    uint m_uiPlotIndex;  // offset 0x8
    GameCore::VisibilityLayerTypes m_eLayerType;  // offset 0xc
    int m_iLayerValue;  // offset 0x10
    bool m_bRevealed;  // offset 0x14
};
}
#endif // XP2 scaffold

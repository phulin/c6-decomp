#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Resources
namespace GameCore::Cache::Player {
class Resources {
private:
    using ResourceArray = Types::Vector<int, Types::LinearAlloc::Default<1, 0> >;
    using CityResourceAllocationArray = GameCore::Player::CityResourceAllocationArray;
    struct Values;
public:
    // XP2 declaration 0x27e7be0
    Resources(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27e7bf0
    ~Resources();
    // XP2 declaration 0x27e7c00
    void Initialize(const GameCore::Player::Resources * pkResources, bool bInitailizeChildObjects);
    // XP2 declaration 0x27e7c40
    void Uninitialize();
    // XP2 declaration 0x27e7c10
    void Update(const GameCore::Player::Resources * pkResources, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e7e00
    void Update(const GameCore::Cache::PlayerResources::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e7ec0
    int GetResourceAmount(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7ee0
    bool HasResource(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8020
    int GetExportedResourceAmount(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8040
    bool HasExportedResource(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7ef0
    int GetReservedResourceAmount(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7f10
    int GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7f30
    int GetResourceImportPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7f50
    int GetBonusResourcePerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7f80
    int GetUnitResourceDemandPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7fb0
    int GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7ff0
    int GetResourceStockpileCap(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x27e8050
    void GetResourceAllocationCities(GameCore::ResourceTypes resource, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & cityIDs) const;
    // XP2 declaration 0x27e80c0
    void GetCityResourceAllocations(uint cityID, Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1, 0> > & resources) const;
    // XP2 declaration 0x27e8130
    bool IsResourceVisible(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8160
    bool IsResourceBanned(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8190
    bool IsResourceExtractableAt(const GameCore::Cache::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x27e8200
    void GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceArray & kList);
    // XP2 declaration 0x27e8240
    void GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceSummaryArray & kList);
    // XP2 declaration 0x27e7d20
    static void Fill(const GameCore::Player::Resources * pkResources, GameCore::Cache::Player::Resources::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27e7cc0
    static void Check(const GameCore::Player::Resources * pkResources, const GameCore::Cache::Player::Resources::Values & kValues);
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // offset 0x0
    GameCore::Cache::Player::Resources::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Resources::Values
namespace GameCore::Cache::Player {
struct Resources::Values {
public:
    // XP2 declaration 0x27e8280
    Values();
    // XP2 declaration 0x27e83c0
    ~Values();
    GameCore::Cache::Player::Resources::ResourceArray m_aiResources;  // offset 0x0
    GameCore::Cache::Player::Resources::ResourceArray m_aiExportedResources;  // offset 0x18
    GameCore::Cache::Player::Resources::CityResourceAllocationArray m_aCityResourceAllocation;  // offset 0x30
    GameCore::Cache::Player::Resources::ResourceArray m_aiReservedResources;  // offset 0x48
    GameCore::Cache::Player::Resources::ResourceArray m_aAccumulatedResourcePerTurn;  // offset 0x60
    GameCore::Cache::Player::Resources::ResourceArray m_aImportedResourcePerTurn;  // offset 0x78
    GameCore::Cache::Player::Resources::ResourceArray m_aBonusResourcePerTurn;  // offset 0x90
    GameCore::Cache::Player::Resources::ResourceArray m_aUnitResourceDemandPerTurn;  // offset 0xa8
    GameCore::Cache::Player::Resources::ResourceArray m_aPowerResourceDemandPerTurn;  // offset 0xc0
    GameCore::Cache::Player::Resources::ResourceArray m_aiResourceStockpileCap;  // offset 0xd8
};
}
#endif // XP2 scaffold

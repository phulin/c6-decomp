#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Resources {
public:
    class Values;
    // XP2 declaration 0x27e7be0
    Resources(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27e7bf0
    ~Resources();
    // XP2 declaration 0x27e7c00
    void Initialize(const GameCore::Player::Resources * pkResources, bool bInitailizeChildObjects);
    // XP2 declaration 0x27e7c10
    void Update(const GameCore::Player::Resources * pkResources, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e7c40
    void Uninitialize();
    // XP2 declaration 0x27e7cc0
    // DWARF: static void Check(const GameCore::Player::Resources * pkResources, const GameCore::Cache::Player::Resources::Values & kValues);
    static void Check(const GameCore::Player::Resources * pkResources, const xp2::Type<"GameCore::Cache::Player::Resources::Values"> & kValues);
    // XP2 declaration 0x27e7d20
    // DWARF: static void Fill(const GameCore::Player::Resources * pkResources, GameCore::Cache::Player::Resources::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Player::Resources * pkResources, xp2::Type<"GameCore::Cache::Player::Resources::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27e7e00
    void Update(const GameCore::Cache::PlayerResources::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e7ec0
    int GetResourceAmount(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e7ee0
    bool HasResource(GameCore::ResourceTypes resource) const;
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
    // XP2 declaration 0x27e8020
    int GetExportedResourceAmount(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8040
    bool HasExportedResource(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8050
    // DWARF: void GetResourceAllocationCities(GameCore::ResourceTypes resource, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & cityIDs) const;
    void GetResourceAllocationCities(GameCore::ResourceTypes resource, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & cityIDs) const;
    // XP2 declaration 0x27e80c0
    // DWARF: void GetCityResourceAllocations(uint cityID, Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1, 0> > & resources) const;
    void GetCityResourceAllocations(unsigned int cityID, xp2::Type<"Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1, 0> >"> & resources) const;
    // XP2 declaration 0x27e8130
    bool IsResourceVisible(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8160
    bool IsResourceBanned(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x27e8190
    bool IsResourceExtractableAt(const GameCore::Cache::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x27e8200
    void GetResourcesExtractedByCity(unsigned int cityID, GameCore::Player::ResourceSourceArray & kList);
    // XP2 declaration 0x27e8240
    void GetResourcesExtractedByCity(unsigned int cityID, GameCore::Player::ResourceSourceSummaryArray & kList);
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Resources::Values"> m_kValues;  // 0x8
};

class Resources::Values {
public:
    // XP2 declaration 0x27e8280
    Values();
    // XP2 declaration 0x27e83c0
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aiResources;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aiExportedResources;  // 0x18
    xp2::Type<"GameCore::Cache::Player::Resources::CityResourceAllocationArray"> m_aCityResourceAllocation;  // 0x30
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aiReservedResources;  // 0x48
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aAccumulatedResourcePerTurn;  // 0x60
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aImportedResourcePerTurn;  // 0x78
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aBonusResourcePerTurn;  // 0x90
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aUnitResourceDemandPerTurn;  // 0xa8
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aPowerResourceDemandPerTurn;  // 0xc0
    xp2::Type<"GameCore::Cache::Player::Resources::ResourceArray"> m_aiResourceStockpileCap;  // 0xd8
};

} // namespace xp2::GameCore::Cache::Player

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerResources::EventStream { class Entry; }
namespace GameCore::Player { class Resources; }

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Player {

class Resources {
public:
    struct Values;
private:
    using ResourceArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;
    using CityResourceAllocationArray = GameCore::Player::CityResourceAllocationArray;
public:
    struct Values {
        GameCore::Cache::Player::Resources::ResourceArray m_aiResources;
        GameCore::Cache::Player::Resources::ResourceArray m_aiExportedResources;
        GameCore::Cache::Player::Resources::CityResourceAllocationArray m_aCityResourceAllocation;
        GameCore::Cache::Player::Resources::ResourceArray m_aiReservedResources;
        GameCore::Cache::Player::Resources::ResourceArray m_aAccumulatedResourcePerTurn;
        GameCore::Cache::Player::Resources::ResourceArray m_aImportedResourcePerTurn;
        GameCore::Cache::Player::Resources::ResourceArray m_aBonusResourcePerTurn;
        GameCore::Cache::Player::Resources::ResourceArray m_aUnitResourceDemandPerTurn;
        GameCore::Cache::Player::Resources::ResourceArray m_aPowerResourceDemandPerTurn;
        GameCore::Cache::Player::Resources::ResourceArray m_aiResourceStockpileCap;
    };
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::Resources::Values m_kValues;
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
    void GetResourceAllocationCities(GameCore::ResourceTypes resource, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & cityIDs) const;
    // XP2 declaration 0x27e80c0
    void GetCityResourceAllocations(uint cityID, ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> > & resources) const;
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
};

} // namespace GameCore::Cache::Player

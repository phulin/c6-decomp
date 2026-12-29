#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player {

class CityResource {
public:
    uint m_cityID;
    GameCore::ResourceTypes m_eResource;
    // XP2 declaration 0x2b6bd00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { class CityResource; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player {

using CityResourceAllocationArray = ::Types::Vector<GameCore::Player::CityResource, ::Types::LinearAlloc::Default<1, 0> >;

struct ResourceSource {
    GameCore::ResourceTypes m_eResource;
    int m_iResourceAmount;
    uint m_uiPlotIndex;
    bool m_bPillaged;
    // XP2 declaration 0x2b74a40
    ResourceSource();
};

} // namespace GameCore::Player

namespace GameCore::Player { struct ResourceSource; }

namespace GameCore::Player {

using ResourceSourceArray = ::Types::Vector<GameCore::Player::ResourceSource, ::Types::LinearAlloc::Default<1, 0> >;

struct ResourceSourceSummary {
    GameCore::ResourceTypes m_eResource;
    int m_iResourceAmount;
    bool m_bAnyPillaged;
    // XP2 declaration 0x2b74ac0
    ResourceSourceSummary();
};

} // namespace GameCore::Player

namespace GameCore::Player { struct ResourceSourceSummary; }

namespace GameCore::Player {

using ResourceSourceSummaryArray = ::Types::Vector<GameCore::Player::ResourceSourceSummary, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player

namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::District { class Instance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class CityResource; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Player { class Resources; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Resources &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Resources &);
}

namespace GameCore::Player {

class Resources {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Resources &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Resources &);
    struct ConvertResourceResults;
    using ResourceOwnershipArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;
    struct ConvertResourceResults {
        int iNumResourcesConverted{0};
        GameCore::FixedPoint xTotalPowerGenerated{0};
        GameCore::FixedPoint xPowerRemainder{0};
    };
    FAutoArchiveClassContainer<GameCore::Player::Resources> m_syncArchive;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources> m_aFreeResourceVisibility;
    FAutoVariable<int, GameCore::Player::Resources> m_iExtraAmenitiesPerOwnedLuxuryResource;
    FAutoVariable<int, GameCore::Player::Resources> m_iExtraAmenitiesPerOwnedBonusResource;
    FAutoVariable<bool, GameCore::Player::Resources> m_bFullAccessOneStrategic;
    FAutoVariable<int, GameCore::Player::Resources> m_iPreventHarvestResource;
    FAutoVariable<::Types::Vector<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources> m_aResourceOwnership;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources> m_aAccumulatedResourcePerTurn;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources> m_aUnitResourceDemandPerTurn;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources> m_aPowerResourceDemandPerTurn;
    FAutoVariable<::Types::Vector<GameCore::Player::CityResource, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources> m_aLuxuryAllocations;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources> m_aiReservedResources;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources> m_aiBannedResources;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Resources> m_aiNoCapResources;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources> m_iExportResourceExtracted;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources> m_iImportResourceExtracted;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources> m_iFreeResourcesExtracted;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources> m_aiExtraAccumulationModifier;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources> m_aiResourceStockpileCapModifier;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
public:
    // XP2 declaration 0x2b6bd70
    Resources(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2b6c440
    ~Resources();
    // XP2 declaration 0x2b6c650
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2b6c640
    void Uninitialize();
    // XP2 declaration 0x2b6b890
    void Reset();
    // XP2 declaration 0x2b74740
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2b74b50
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b6c6c0
    bool IsResourceVisible(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6c8b0
    GameCore::ResourceTypes GetVisibleResource(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6c8d0
    void SetFreeResourceVisibility(GameCore::ResourceTypes resource);
    // XP2 declaration 0x2b6cc40
    bool IsResourceExtractableAt(const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x2b6cc50
    GameCore::ResourceTypes GetResourceExtractableAt(const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x2b6ce30
    GameCore::ResourceTypes GetResourceExtractableAt(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes assumedImprovement) const;
    // XP2 declaration 0x2b6cee0
    GameCore::ResourceTypes GetResourceExtractableAt(const GameCore::Map::Plot::Instance * plot, GameCore::DistrictTypes assumedDistrict) const;
    // XP2 declaration 0x2b6cd30
    GameCore::ResourceTypes GetResourceExtractableAt(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes assumedImprovement, GameCore::DistrictTypes assumedDistrict) const;
    // XP2 declaration 0x2b6cf50
    bool HasResource(GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownership) const;
    // XP2 declaration 0x2b6cf70
    int GetResourceAmount(GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownership, bool bSubtractReserved) const;
    // XP2 declaration 0x2b6d820
    void ChangeResourceAmount(GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownership, int amount);
    // XP2 declaration 0x2b6d030
    int GetAvailableResourceAmount(GameCore::ResourceTypes resource, bool bSubtractReserved) const;
    // XP2 declaration 0x20a12c0
    GameCore::FixedPoint GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6d3f0
    void GetAccumulatedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6d4b0
    void GetImportedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6d5a0
    GameCore::FixedPoint GetUnitResourceDemandPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6d600
    void GetUnitResourceDemandsPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x21c1450
    GameCore::FixedPoint GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6d6c0
    void ChangePowerResourceDemandPerTurn(GameCore::ResourceTypes resource, int iDelta);
    // XP2 declaration 0x2b6d720
    void GetPowerResourceDemandsPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6cff0
    int GetReservedResourceAmount(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b710b0
    void ChangeReservedResourceAmount(GameCore::ResourceTypes eResource, int iDelta);
    // XP2 declaration 0x2b6d340
    void GetReservedResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6d0f0
    void GetAvailableResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6d290
    void GetExportedResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6d7f0
    void BeginExportResource(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6d9a0
    void EndExportResource(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6d9d0
    void BeginImportResource(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6da30
    void EndImportResource(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6da40
    void ChangeFreeResources(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6da50
    void ChangeExportResourceExtracted(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6daa0
    int GetResourceExportedExtracted(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6dae0
    void ChangeImportResourceExtracted(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6d560
    int GetResourceImportedExtracted(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6db30
    void ChangeFreeResourcesExtracted(GameCore::ResourceTypes resource, int amount);
    // XP2 declaration 0x2b6db80
    int GetFreeResourcesExtracted(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x2b6dbc0
    void GetCityStateResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x2b6dda0
    void GetBonusResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const;
    // XP2 declaration 0x27e84a0
    const GameCore::Player::CityResourceAllocationArray & GetCityResourceAllocation() const;
    // XP2 declaration 0x2b6de60
    void GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceArray & kList) const;
    // XP2 declaration 0x2b6e020
    void GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceSummaryArray & kList) const;
    // XP2 declaration 0x2b6e2d0
    void DoTurnActivate();
    // XP2 declaration 0x2b6eeb0
    void DoTurnResourceMaintenance();
    // XP2 declaration 0x2b6eee0
    void PayResourceMaintenanceCosts();
    // XP2 declaration 0x2b6f150
    void SupplementCityPowerWithResources();
    // XP2 declaration 0x2b6ea90
    void AllocateLuxuries();
    // XP2 declaration 0x2b70060
    void CheckNotifications();
    // XP2 declaration 0x2b70290
    void DoTurnDeactivate();
    // XP2 declaration 0x2b70350
    int GetLuxuries(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2b703c0
    int GetNumOwnedLuxuries() const;
    // XP2 declaration 0x2b6e310
    void IncrementAccumulatedResources();
    // XP2 declaration 0x2b70200
    bool IsObsolete(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b74cb0
    int GetExtraAmenitiesPerOwnedLuxuryResource() const;
    // XP2 declaration 0x2b70470
    void ChangeExtraAmenitiesPerOwnedLuxuryResource(int iChange);
    // XP2 declaration 0x2b74cc0
    int GetExtraAmenitiesPerOwnedBonusResource() const;
    // XP2 declaration 0x2b704b0
    void ChangeExtraAmenitiesPerOwnedBonusResource(int iChange);
    // XP2 declaration 0x2bcd3c0
    int IsFullAccessOneStrategic() const;
    // XP2 declaration 0x2421670
    void SetFullAccessOneStrategic(bool bNewValue);
    // XP2 declaration 0x2bcd360
    bool IsPreventHarvestResource() const;
    // XP2 declaration 0x242c590
    void ChangePreventHarvestResource(int iChange);
    // XP2 declaration 0x2b71100
    int IsBannedResource(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b71140
    void ChangeBannedResource(GameCore::ResourceTypes eResource, int iDelta);
    // XP2 declaration 0x2b6ffc0
    int IsNoCapResource(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b71190
    void ChangeNoCapResource(GameCore::ResourceTypes eResource, int iDelta);
    // XP2 declaration 0x2b70450
    int GetExtraAccumulationModifier(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b711e0
    void ChangeExtraAccumulationModifier(GameCore::ResourceTypes eResource, int iDelta);
    // XP2 declaration 0x2b6d200
    int GetResourceStockpileCap(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b71210
    void ChangeResourceStockpileCapModifier(GameCore::ResourceTypes eResource, int iDelta);
    // XP2 declaration 0x2b71270
    void GetResourceStockpileCaps(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & caps) const;
    // XP2 declaration 0x2b71320
    int CalculateExcessLuxuries() const;
    // XP2 declaration 0x2b704f0
    void OnPlayerTechResearched(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes tech);
    // XP2 declaration 0x2b70650
    void OnPlayerCivicCulturevated(GameCore::Player::Instance * pkPlayer, GameCore::CivicTypes civic);
    // XP2 declaration 0x2b707b0
    void OnResourceTraded(GameCore::ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity);
    // XP2 declaration 0x2b70840
    void OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params);
    // XP2 declaration 0x2b709c0
    void OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2b70a40
    void OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2b70ac0
    void OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes improvement, bool wasPillaged);
    // XP2 declaration 0x2b70b40
    void OnDistrictConstructed(const GameCore::District::Instance * district);
    // XP2 declaration 0x2b70c70
    void OnDistrictRepaired(const GameCore::District::Instance * district);
    // XP2 declaration 0x2b70d40
    void OnDistrictPillaged(const GameCore::District::Instance * district);
    // XP2 declaration 0x2b70e10
    void OnDistrictDestroyed(const GameCore::District::Instance * district);
    // XP2 declaration 0x2b70f10
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2b70fe0
    void OnBuildingDestroyed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
private:
    // XP2 declaration 0x2b708c0
    void HandleResourceChangeOnTile(const GameCore::Map::Plot::Instance * plot, GameCore::ResourceTypes oldExtractedResource, GameCore::ResourceTypes newExtractedResource);
    // XP2 declaration 0x2b6c980
    void RevealResourceOnVisibleTiles(GameCore::ResourceTypes resource);
    // XP2 declaration 0x2b6d090
    void ChangeAccumulatedResourcesPerTurn(GameCore::ResourceTypes eResource, int iDelta);
    // XP2 declaration 0x2b6fac0
    GameCore::Player::Resources::ConvertResourceResults ConvertAvailableResourceToPowerCity(GameCore::City::Instance & kCityToPower, GameCore::City::Instance & kCityToConvertResource, GameCore::PlotCoord kLocation, GameCore::ResourceTypes eResource, GameCore::FixedPoint xExtraPowerAvailable);
};

// Linux XP2 RVA 0x2b74a40
inline ResourceSource::ResourceSource()
    : m_eResource(ResourceTypes(-1)),
      m_iResourceAmount(0),
      m_uiPlotIndex(0),
      m_bPillaged(false) {}

// Linux XP2 RVA 0x2b74ac0
inline ResourceSourceSummary::ResourceSourceSummary()
    : m_eResource(ResourceTypes(-1)),
      m_iResourceAmount(0),
      m_bAnyPillaged(false) {}

// Linux XP2 RVA 0x2b74740
inline const GameCore::Player::Instance & Resources::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b74b50
inline GameCore::Player::Instance & Resources::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Reconstruction/src/Localization/Functions.hpp"
namespace GameCore::Player {
inline bool Resources::IsPreventHarvestResource() const {
    return m_iPreventHarvestResource.get() > 0;
}
}

namespace GameCore::Player {
inline void Resources::SetFullAccessOneStrategic(bool bNewValue) {
    m_bFullAccessOneStrategic = bNewValue;
}
}
namespace GameCore::Player {
inline void Resources::ChangePreventHarvestResource(int iChange) {
    m_iPreventHarvestResource += iChange;
}
}
namespace GameCore::Player {
inline const GameCore::Player::CityResourceAllocationArray & Resources::GetCityResourceAllocation() const {
    return m_aLuxuryAllocations.get();
}
}
namespace GameCore::Player {
inline int Resources::IsFullAccessOneStrategic() const {
    return m_bFullAccessOneStrategic.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    return m_aAccumulatedResourcePerTurn.get()[static_cast<int>(resource)];
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    return m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)];
}
}

namespace GameCore::Player {
inline int Resources::GetExtraAmenitiesPerOwnedLuxuryResource() const {
    return m_iExtraAmenitiesPerOwnedLuxuryResource.get();
}
}
namespace GameCore::Player {
inline int Resources::GetExtraAmenitiesPerOwnedBonusResource() const {
    return m_iExtraAmenitiesPerOwnedBonusResource.get();
}
}

namespace GameCore::Player {
inline ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, DistrictTypes assumedDistrict) const {
    if (!plot) return ResourceTypes(-1);
    auto assumedImprovement = ImprovementTypes(-1);
    // This overload retains only pillaged improvements in XP2.
    if (plot->GetImprovementType() != ImprovementTypes(-1) && plot->IsImprovementPillaged()) {
        assumedImprovement = plot->GetImprovementType();
    }
    return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
}
}

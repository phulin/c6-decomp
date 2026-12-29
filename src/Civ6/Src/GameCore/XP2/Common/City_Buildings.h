#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

struct BuildingYieldModifier {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::YieldTypes m_eYield;
    int m_iModifier;
    // XP2 declaration 0x2863320
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct BuildingYieldModifier; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City {

using BuildingYieldModifierArray = ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct WonderYieldModifier {
    GameCore::YieldTypes m_eYield;
    int m_iModifier;
    // XP2 declaration 0x2863380
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct WonderYieldModifier; }

namespace GameCore::City {

using WonderYieldModifierArray = ::Types::Vector<GameCore::City::WonderYieldModifier, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

class GreatWorkSlot {
public:
    GameCore::GreatWorkSlotTypes m_eSlotType;
    GameCore::GreatWorkListIndex m_eGreatWorkIndex;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { class GreatWorkSlot; }

namespace GameCore::City {

using GreatWorkSlotArray = ::Types::Vector<GameCore::City::GreatWorkSlot, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

class GreatWorkBuilding {
public:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::City::GreatWorkSlotArray m_kSlots;
    // XP2 declaration 0x28634f0
    GreatWorkBuilding();
    // XP2 declaration 0x2863510
    GreatWorkBuilding(const GameCore::City::GreatWorkBuilding & rhs);
    // XP2 declaration 0x2863560
    GameCore::City::GreatWorkBuilding & operator=(const GameCore::City::GreatWorkBuilding & rhs);
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { class GreatWorkBuilding; }

namespace GameCore::City {

using GreatWorkBuildingArray = ::Types::Vector<GameCore::City::GreatWorkBuilding, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct ExtraGreatWorkSlots {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::GreatWorkSlotTypes m_eSlot;
    int m_iAmount;
    // XP2 declaration 0x28633e0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct ExtraGreatWorkSlots; }

namespace GameCore::City {

using ExtraGreatWorkSlotsArray = ::Types::Vector<GameCore::City::ExtraGreatWorkSlots, ::Types::LinearAlloc::Default<1, 0> >;

using GreatWorkListIndexArray = ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct YieldChangeFromFeatures {
    GameCore::FeatureTypes m_eFeature;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    // XP2 declaration 0x2863440
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct YieldChangeFromFeatures; }

namespace GameCore::City {

using YieldChangeFromFeaturesArray = ::Types::Vector<GameCore::City::YieldChangeFromFeatures, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::City

namespace GameCore::Interfaces { class ICityBuildings1; }

namespace GameCore::City {

using IBuildingsPtr = std::unique_ptr<const GameCore::Interfaces::ICityBuildings1, std::default_delete<const GameCore::Interfaces::ICityBuildings1> >;

} // namespace GameCore::City

class AutoVariableString;

#include "Reconstruction/inc/Localization/String.hpp"

namespace GameCore::City {

struct BuildingName {
    GameCore::BuildingTypes m_eBuilding;
    Localization::String m_sNameLocString;
    // XP2 declaration 0x28634a0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct BuildingName; }

namespace GameCore::City {

using BuildingNameArray = eastl::vector<GameCore::City::BuildingName, eastl::allocator>;

} // namespace GameCore::City

namespace GameCore::Rules::Cities::Shared { class Instance; }

class AutoVariableString;
namespace GameCore::Cache::City { class Buildings; }
namespace GameCore::City { struct BuildingYieldModifier; }
namespace GameCore::City { class Instance; }
namespace GameCore::Exports { class CityBuildings; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City { class Buildings; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Buildings &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Buildings &);
}

namespace GameCore::City {

class Buildings {
    friend class ::GameCore::Rules::Cities::Shared::Instance;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Buildings &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Buildings &);
    friend class GameCore::Cache::City::Buildings;
    friend class GameCore::Exports::CityBuildings;
    using BuildingTypeArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using PlotBuildingTypeFixedArray = ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::DefaultInline<GameCore::BuildingTypes, 3, 1, 0> >;
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> > m_aiBuildingLoc;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_abPillaged;
    ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> > m_aeEraCreated;
    ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> > m_aiNumUnitsSupported;
    GameCore::City::BuildingYieldModifierArray m_aYieldModifiers;
    GameCore::City::BuildingYieldModifierArray m_aYieldChanges;
    GameCore::City::BuildingYieldModifierArray m_aYieldChangesCityStates;
    GameCore::City::WonderYieldModifierArray m_aWonderYieldChanges;
    GameCore::City::GreatWorkBuildingArray m_aGreatWorkBuildings;
    GameCore::City::ExtraGreatWorkSlotsArray m_aExtraGreatWorks;
    GameCore::City::YieldChangeFromFeaturesArray m_aYieldChangeFromFeatures;
    GameCore::City::BuildingNameArray m_aBuildingNameOverrides;
public:
    // XP2 declaration 0x2863580
    Buildings();
    // XP2 declaration 0x2863730
    ~Buildings();
    // XP2 declaration 0x28638e0
    Buildings(const GameCore::City::Buildings & source);
    // XP2 declaration 0x2863c30
    GameCore::City::Buildings & operator=(const GameCore::City::Buildings & source);
    // XP2 declaration 0x2863bf0
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x2863db0
    void InitializePostLoad();
    // XP2 declaration 0x28631a0
    void Reset();
    // XP2 declaration 0x2869290
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28692a0
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x2863e60
    void DoFoundCity();
    // XP2 declaration 0x2863e70
    bool HasBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2863ed0
    bool HasAnyWonders() const;
    // XP2 declaration 0x2863f50
    void SetBuildingLocation(GameCore::BuildingTypes eBuilding, int iPlotIndex);
    // XP2 declaration 0x2864270
    void SetBuildingLocation(GameCore::BuildingTypes eBuilding, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28642c0
    void RemoveBuilding(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2863880
    void RemoveAllBuildings();
    // XP2 declaration 0x2863e90
    int GetBuildingLocation(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2864540
    uint GetBuildingsAtLocation(int iPlotIndex, GameCore::City::Buildings::BuildingTypeArray & kOut) const;
    // XP2 declaration 0x28645d0
    uint GetBuildingsAtLocation(int iPlotIndex, GameCore::City::Buildings::PlotBuildingTypeFixedArray & kOut) const;
    // XP2 declaration 0x2864660
    uint GetNumBuildings() const;
    // XP2 declaration 0x28646f0
    uint GetNumBuildingsAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x2864760
    uint GetNumWonders() const;
    // XP2 declaration 0x28647f0
    GameCore::BuildingTypes GetWonderAtLocation(int iPlotIndex) const;
    // XP2 declaration 0x2864880
    void CopyBuildings(GameCore::City::Buildings && rhs);
    // XP2 declaration 0x2864920
    void ReplaceBuilding(GameCore::BuildingTypes eBuildingToReplace, GameCore::BuildingTypes eNewBuilding);
    // XP2 declaration 0x2864b60
    bool IsPillaged(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2864ba0
    void SetPillaged(GameCore::BuildingTypes eBuilding, bool bNewValue, bool fromCityTransfer, GameCore::PlayerTypes ePillagingPlayerForNotification);
    // XP2 declaration 0x289c360
    GameCore::EraTypes GetEraCreated(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x28bcf50
    void SetEraCreated(GameCore::BuildingTypes eBuilding, GameCore::EraTypes eNewValue);
    // XP2 declaration 0x2864f00
    void SetEraCreatedToGameEra(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2864f30
    void RestoreVisualState();
    // XP2 declaration 0x2865260
    void RestoreVisibility();
    // XP2 declaration 0x2865350
    void ChangeYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange);
    // XP2 declaration 0x28654c0
    int GetYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2865570
    void ChangeWonderYieldChange(GameCore::YieldTypes eYield, int iChange);
    // XP2 declaration 0x28655e0
    void ChangeYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange);
    // XP2 declaration 0x2865780
    int GetYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2865b70
    void ChangeYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange);
    // XP2 declaration 0x2865d10
    int GetYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2865a00
    void ChangeYieldChangeFromFeature(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield, int iChange);
    // XP2 declaration 0x2865b00
    int GetYieldChangeFromFeature(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2866480
    void GetGreatWorks(GameCore::City::GreatWorkListIndexArray & kList, GameCore::GreatWorkObjectTypes eGreatWorkObjectTypeFilter) const;
    // XP2 declaration 0x2865de0
    bool CanAddGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::BuildingTypes * pBuilding) const;
    // XP2 declaration 0x2865ee0
    bool CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const;
    // XP2 declaration 0x2865fe0
    bool CanAddGreatWorkToBuilding(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const;
    // XP2 declaration 0x28660c0
    GameCore::GreatWorkTypes AddGreatWorkToBuilding(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord, GameCore::BuildingTypes & eReturnBuilding);
    // XP2 declaration 0x28661e0
    void AddGreatWorkToSlot(GameCore::GreatWorkListIndex iIndex, GameCore::BuildingTypes eBuilding, int iSlot);
    // XP2 declaration 0x2866360
    int GetNumGreatWorks(GameCore::GreatWorkObjectTypes eGreatWorkObjectTypeFilter) const;
    // XP2 declaration 0x28665c0
    int GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2866620
    GameCore::GreatWorkListIndex GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const;
    // XP2 declaration 0x28666b0
    GameCore::GreatWorkSlotTypes GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const;
    // XP2 declaration 0x2866740
    int GetFreeSlot(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x28667f0
    int GetFreeSlotOfType(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes slotType) const;
    // XP2 declaration 0x28668b0
    int GetNumFreeSlots(GameCore::GreatWorkSlotTypes slotType) const;
    // XP2 declaration 0x2866950
    void AddGreatWork(GameCore::GreatWorkListIndex iIndex);
    // XP2 declaration 0x2866a50
    int RemoveGreatWork(GameCore::GreatWorkListIndex iIndex);
    // XP2 declaration 0x2866b00
    bool IsInCity(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x2002b20
    const GameCore::City::GreatWorkBuildingArray & GetGreatWorkBuildings() const;
    const GameCore::City::ExtraGreatWorkSlotsArray & GetExtraGreatWorkSlots() const;
    // XP2 declaration 0x2866ba0
    int GetExtraGreatWorkSlotsAnyType(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2866bf0
    int GetExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot) const;
    // XP2 declaration 0x2864ab0
    void ChangeExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot, int iAmount);
    // XP2 declaration 0x2866c60
    int GetYieldFromGreatWorks(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28671a0
    int GetTourismFromGreatWorks(bool bReligious) const;
    // XP2 declaration 0x2867ae0
    bool IsBuildingThemedCorrectly(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2866300
    void CheckForThemedBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2866cd0
    int GetBuildingYieldFromGreatWorks(GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2867210
    int GetBuildingTourismFromGreatWorks(bool bReligious, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2868220
    bool HasGovernmentTierBuilding(uint32_t iTier) const;
    // XP2 declaration 0x2867670
    int GetTourismFromWonders() const;
    // XP2 declaration 0x2867710
    int GetTourismFromOneWonder(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2867840
    void RecordTourismFromGreatWorks();
    // XP2 declaration 0x28678f0
    void RecordTourismFromWonders();
    void SetNumUnitsSupported(GameCore::BuildingTypes, short);
    // XP2 declaration 0x1fe2700
    int GetNumUnitsSupported(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x24214e0
    void ChangeNumUnitsSupported(GameCore::BuildingTypes eBuilding, int iDelta);
    // XP2 declaration 0x2868500
    int GetBuildingMaintenance(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x28685f0
    bool GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const;
    // XP2 declaration 0x28686b0
    void SetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String NameLocString);
    // XP2 declaration 0x28682c0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2865510
    ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator FindYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28653f0
    ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator FindUpdateModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2865450
    void RemoveYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2865970
    ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator FindYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2865680
    ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator FindUpdateChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2865710
    void RemoveYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2865d50
    ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator FindYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2865c10
    ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator FindUpdateChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2865ca0
    void RemoveYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield);
    // XP2 declaration 0x28640c0
    void AddGreatWorkSlots(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2864470
    void RemoveGreatWorkSlots(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x28683a0
    bool HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const;
};

inline GreatWorkBuilding::GreatWorkBuilding() {
    m_eBuilding = BuildingTypes::NO_BUILDING;
}
}
namespace GameCore::City {
inline GameCore::City::GreatWorkBuilding& GreatWorkBuilding::operator=(const GameCore::City::GreatWorkBuilding& rhs) {
    m_eBuilding = rhs.m_eBuilding;
    m_kSlots = rhs.m_kSlots;
    return *this;
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x2002b20
inline const GameCore::City::GreatWorkBuildingArray & Buildings::GetGreatWorkBuildings() const { return m_aGreatWorkBuildings; }

// Linux XP2 RVA 0x2869290
inline GameCore::City::Instance & Buildings::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x28692a0
inline const GameCore::City::Instance & Buildings::GetCity() const {
    return *m_pCity;
}

inline GameCore::EraTypes Buildings::GetEraCreated(GameCore::BuildingTypes eBuilding) const {
    return static_cast<EraTypes>(m_aeEraCreated[int(eBuilding)]);
}
}
namespace GameCore::City {
inline void Buildings::SetEraCreated(GameCore::BuildingTypes eBuilding, GameCore::EraTypes eNewValue) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(eNewValue);
}
}
namespace GameCore::City {
inline int Buildings::GetNumUnitsSupported(GameCore::BuildingTypes eBuilding) const {
    return m_aiNumUnitsSupported[int(eBuilding)];
}
}
namespace GameCore::City {
inline void Buildings::ChangeNumUnitsSupported(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiNumUnitsSupported[int(eBuilding)] += iDelta;
}
}

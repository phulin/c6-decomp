#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::District {

class AdjacencyBonusMirror {
public:
    GameCore::YieldTypes m_eYieldToMirror;
    GameCore::YieldTypes m_eYieldToGrant;
    int m_iMirrorCount;
    // XP2 declaration 0x291d3f0
    AutoVariableString toString() const;
};

} // namespace GameCore::District

class AutoVariableString;

namespace GameCore::District {

class AppealYieldChange {
public:
    GameCore::YieldTypes m_eYield;
    int m_iRequiredAppeal;
    int m_iYieldChange;
    // XP2 declaration 0x291d450
    AutoVariableString toString() const;
};

} // namespace GameCore::District

class FAutoArchive;
namespace GameCore::Cache::District { class Instance; }
namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore::Player { class Districts; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"

#include "Civ6/Src/GameCore/XP2/Common/District_Combat.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::District { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::District::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::District::Instance &);
}

namespace GameCore::District {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::District::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::District::Instance &);
    friend class GameCore::Cache::District::Instance;
    friend class Combat;
    friend class GameCore::Player::Districts;
    using ComponentIDArray = ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    FAutoArchiveClassContainer<GameCore::District::Instance> m_syncArchive;
    FAutoVariable<unsigned int, GameCore::District::Instance> m_id;
    bool m_MarkedForDelete;
    FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance> m_kLocation;
    FAutoVariable<unsigned int, GameCore::District::Instance> m_iCityID;
    FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance> m_eDistrictType;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aYieldChanges;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aBaseYieldChanges;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aYieldAdjacencyModifiers;
    FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance> m_aYieldAdjacencyMirrors;
    FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance> m_aAppealYieldChanges;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::District::Instance> m_aGreatPersonPointChanges;
    FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointMultiplier;
    FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointAdder;
    FAutoVariable<int, GameCore::District::Instance> m_iTourismChange;
    FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalRange;
    FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalEntertainment;
    FAutoVariable<int, GameCore::District::Instance> m_iExtraEntertainment;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aExtraRegionalYields;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aTourismAdjacencyYieldModifier;
    FAutoVariable<int, GameCore::District::Instance> m_iGarrisonDamage;
    FAutoVariable<int, GameCore::District::Instance> m_iOuterDefensesDamage;
    FAutoVariable<int, GameCore::District::Instance> m_iLastTurnDamaged;
    FAutoVariable<int, GameCore::District::Instance> m_iRemainingAttacks;
    FAutoVariable<::Data::TypedVariantMap, GameCore::District::Instance> m_kProperties;
    FAutoVariable<int, GameCore::District::Instance> m_iCost;
    FAutoVariable<bool, GameCore::District::Instance> m_bIsComplete;
    FAutoVariable<int, GameCore::District::Instance> m_iAirSlotsModifier;
    FAutoVariable<int, GameCore::District::Instance> m_iWithinOneHexEspionageDefenseBonus;
    FAutoVariable<bool, GameCore::District::Instance> m_bUnderSiege;
    FAutoVariable<bool, GameCore::District::Instance> m_bPillaged;
    GameCore::District::Combat m_kCombat;
public:
    // XP2 declaration 0x291d4b0
    Instance();
    // XP2 declaration 0x291e300
    ~Instance();
    // XP2 declaration 0x21a36c0
    uint GetID() const;
    // XP2 declaration 0x291d3b0
    GameCore::Player::DistrictID GetComponentID() const;
    // XP2 declaration 0x20bcfa0
    bool IsMarkedForDelete() const;
    // XP2 declaration 0x2886df0
    void MarkForDelete();
    // XP2 declaration 0x291e670
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x291e680
    bool IsBarbarian() const;
    // XP2 declaration 0x291e6a0
    bool IsCityCenter() const;
    // XP2 declaration 0x291e020
    void Initialize();
    // XP2 declaration 0x2002c90
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2c9f260
    int GetX() const;
    // XP2 declaration 0x2c9f270
    int GetY() const;
    // XP2 declaration 0x291e6f0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x291e730
    GameCore::IDType GetCityID() const;
    // XP2 declaration 0x291e740
    GameCore::City::Instance * EditCity();
    // XP2 declaration 0x1fe24b0
    bool IsComplete() const;
    // XP2 declaration 0x291e780
    void SetComplete(bool bState, bool bOriginalCompletion);
    // XP2 declaration 0x291eb20
    bool IsPillaged() const;
    // XP2 declaration 0x2886dc0
    void SetPillaged(bool bPillaged);
    // XP2 declaration 0x291e640
    const GameCore::Map::Plot::Instance * GetPlot() const;
    // XP2 declaration 0x1fe57d0
    GameCore::DistrictTypes GetType() const;
    // XP2 declaration 0x2ae3f40
    void SetType(GameCore::DistrictTypes eType);
    // XP2 declaration 0x291eb30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x291eb70
    bool IsSpecialty() const;
    // XP2 declaration 0x291eba0
    int GetYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x291ebd0
    int GetBaseYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x291ed00
    int GetAdjacencyYield(GameCore::YieldTypes eYield, bool bIncludeMultipliers) const;
    // XP2 declaration 0x291ee40
    int GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x291edc0
    int GetAppealYield(GameCore::YieldTypes eYield) const;
    void SetYieldChange(GameCore::YieldTypes, int);
    // XP2 declaration 0x2420ec0
    void ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x21d5870
    int GetYieldChange(GameCore::YieldTypes eYield) const;
    void SetBaseYieldChange(GameCore::YieldTypes, int);
    // XP2 declaration 0x2420d10
    void ChangeBaseYieldChange(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x21d5890
    int GetBaseYieldChange(GameCore::YieldTypes eYield) const;
    void SetAdjacencyYieldModifier(GameCore::YieldTypes, int);
    // XP2 declaration 0x2420f00
    void ChangeAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x29218c0
    int GetAdjacencyYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x291efb0
    void AddYieldAdjacencyBonusMirror(GameCore::YieldTypes eYieldToMirror, GameCore::YieldTypes eYieldToGrant);
    // XP2 declaration 0x291f0b0
    void RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes eYieldToMirror, GameCore::YieldTypes eYieldToGrant);
    // XP2 declaration 0x291f1a0
    void AddAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange);
    // XP2 declaration 0x291f1d0
    void RemoveAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange);
    // XP2 declaration 0x291f2d0
    void SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue);
    // XP2 declaration 0x291f320
    void ChangeGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange);
    // XP2 declaration 0x291f370
    GameCore::FixedPoint GetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2428860
    void ChangeGreatPersonPointMultiplier(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b14620
    int GetGreatPersonPointMultiplier() const;
    // XP2 declaration 0x24288a0
    void ChangeGreatPersonPointAdjuster(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b14610
    int GetGreatPersonPointAdjuster() const;
    void SetTourismChange(int);
    // XP2 declaration 0x2420e50
    void ChangeTourismChange(int iDelta);
    // XP2 declaration 0x2883210
    int GetTourismChange() const;
    void SetExtraRegionalRange(int);
    // XP2 declaration 0x2420db0
    void ChangeExtraRegionalRange(int iDelta);
    // XP2 declaration 0x288c750
    int GetExtraRegionalRange() const;
    void SetExtraRegionalEntertainment(int);
    // XP2 declaration 0x2420d80
    void ChangeExtraRegionalEntertainment(int iDelta);
    // XP2 declaration 0x288c760
    int GetExtraRegionalEntertainment() const;
    void SetExtraEntertainment(int);
    // XP2 declaration 0x2420d50
    void ChangeExtraEntertainment(int iDelta);
    // XP2 declaration 0x288c770
    int GetExtraEntertainment() const;
    // XP2 declaration 0x291f3c0
    void SetExtraRegionalYield(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x291f400
    void ChangeExtraRegionalYield(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x291f440
    int GetExtraRegionalYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x291f470
    void ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x291f4b0
    int GetTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x291f4e0
    int GetAllCalculatedTourismAdjacencyYieldModifier() const;
    // XP2 declaration 0x291f540
    int CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2bea3d0
    int GetWithinOneHexEspionageDefenseBonus() const;
    // XP2 declaration 0x2420e80
    void ChangeWithinOneHexEspionageDefenseBonus(int iDelta);
    void SetAirSlotsModifier(int);
    // XP2 declaration 0x2420cc0
    void ChangeAirSlotsModifier(int iDelta);
    int GetAirSlotsModifier() const;
    // XP2 declaration 0x291f5a0
    int GetAirSlots() const;
    // XP2 declaration 0x291f5e0
    GameCore::DomainTypes GetMilitaryDomain() const;
    // XP2 declaration 0x291f660
    bool IsDefensible() const;
    // XP2 declaration 0x2002ca0
    bool HasWalls() const;
    // XP2 declaration 0x291f760
    int GetDamage(GameCore::DefenseTypes eDefenseType) const;
    // XP2 declaration 0x291f6b0
    int GetMaxDamage(GameCore::DefenseTypes eDefenseType) const;
    // XP2 declaration 0x291f790
    void SetDamage(GameCore::DefenseTypes eDefenseType, int iNewValue);
    // XP2 declaration 0x291f840
    void ChangeDamage(GameCore::DefenseTypes eDefenseType, int iChange, GameCore::PlayerTypes eAttackingPlayer);
    // XP2 declaration 0x291f920
    bool HasMaxDamage() const;
    // XP2 declaration 0x2872110
    int GetLastTurnDamaged() const;
    // XP2 declaration 0x2921a40
    void SetLastTurnDamaged(int iTurn);
    // XP2 declaration 0x291f950
    GameCore::FixedPoint GetBaseDefenseStrength() const;
    // XP2 declaration 0x291fa60
    GameCore::FixedPoint GetBaseDefenseStrengthModifiers(GameCore::Combat::Results * pkResults, bool bIgnoreDefensiveUnit) const;
    // XP2 declaration 0x29200f0
    GameCore::FixedPoint GetDefenseStrength(bool bIgnoreDefensiveUnit) const;
    // XP2 declaration 0x2920150
    GameCore::FixedPoint GetAttackStrength(bool bIgnoreDamage) const;
    // XP2 declaration 0x21433e0
    bool CanAttack() const;
    // XP2 declaration 0x281e5c0
    bool HasRemainingAttacks() const;
    int GetRemainingAttackCount() const;
    // XP2 declaration 0x29201f0
    void ChangeRemainingAttackCount(int iDelta);
    // XP2 declaration 0x2920240
    bool IsBesieged() const;
    // XP2 declaration 0x2920480
    void SetSiegeStatus(bool bIsUnderSiege);
    bool IsUnderSiege();
    // XP2 declaration 0x29204f0
    bool HasGarrisonedUnit() const;
    // XP2 declaration 0x2920550
    const GameCore::Unit::Instance * GetGarrisonedUnit() const;
    // XP2 declaration 0x29205b0
    int GetAttackRange() const;
    // XP2 declaration 0x28602a0
    GameCore::District::Combat & GetCombat();
    // XP2 declaration 0x2920650
    GameCore::BuildingTypes GetFirstPillagableBuilding() const;
    // XP2 declaration 0x29207a0
    int GetAirUnitCount() const;
    // XP2 declaration 0x2920880
    bool GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const;
    // XP2 declaration 0x285f7b0
    int GetCost() const;
    // XP2 declaration 0x28606f0
    void SetCost(int iNewValue);
    // XP2 declaration 0x2920990
    bool RestoreVisualState();
    // XP2 declaration 0x2920a20
    bool RestoreVisibility();
    // XP2 declaration 0x291f5c0
    GameCore::Definition::DistrictReference GetDefinition() const;
    // XP2 declaration 0x2920a90
    const char * GetName() const;
    // XP2 declaration 0x28bcfc0
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2420e20
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x2cac010
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
protected:
    void SetLocation(GameCore::PlotCoord);
    // XP2 declaration 0x2ae3f10
    void SetLocation(int iX, int iY);
    // XP2 declaration 0x2920ab0
    void SetCity(GameCore::City::Instance * pCity);
    // XP2 declaration 0x2920ae0
    void SetCityID(GameCore::IDType idCity);
};

} // namespace GameCore::District

// Linux XP2 RVA 0x2002c90
inline const GameCore::PlotCoord & GameCore::District::Instance::GetLocation() const { return m_kLocation.get(); }

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
namespace GameCore::District {
inline FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}
}
inline void GameCore::District::Instance::MarkForDelete() { m_MarkedForDelete = true; }
inline bool GameCore::District::Instance::IsComplete() const { return m_bIsComplete.get(); }
inline GameCore::DistrictTypes GameCore::District::Instance::GetType() const { return m_eDistrictType.get(); }
inline int GameCore::District::Instance::GetGreatPersonPointMultiplier() const { return m_iGreatPersonPointMultiplier.get(); }
inline int GameCore::District::Instance::GetGreatPersonPointAdjuster() const { return m_iGreatPersonPointAdder.get(); }
inline int GameCore::District::Instance::GetTourismChange() const { return m_iTourismChange.get(); }
inline int GameCore::District::Instance::GetExtraRegionalRange() const { return m_iExtraRegionalRange.get(); }
inline int GameCore::District::Instance::GetExtraRegionalEntertainment() const { return m_iExtraRegionalEntertainment.get(); }
inline int GameCore::District::Instance::GetExtraEntertainment() const { return m_iExtraEntertainment.get(); }
inline int GameCore::District::Instance::GetWithinOneHexEspionageDefenseBonus() const { return m_iWithinOneHexEspionageDefenseBonus.get(); }
inline int GameCore::District::Instance::GetLastTurnDamaged() const { return m_iLastTurnDamaged.get(); }
inline GameCore::District::Combat & GameCore::District::Instance::GetCombat() { return m_kCombat; }
inline int GameCore::District::Instance::GetCost() const { return m_iCost.get(); }
inline const ::Data::TypedVariantMap & GameCore::District::Instance::GetDynamicProperties() const { return m_kProperties.get(); }
namespace GameCore::District {
inline void Instance::ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}
}
namespace GameCore::District {
inline int Instance::GetYieldChange(GameCore::YieldTypes eYield) const {
    return m_aYieldChanges.get()[int(eYield)];
}
}
namespace GameCore::District {
inline void Instance::ChangeBaseYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aBaseYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}
}
namespace GameCore::District {
inline int Instance::GetBaseYieldChange(GameCore::YieldTypes eYield) const {
    return m_aBaseYieldChanges.get()[int(eYield)];
}
}
namespace GameCore::District {
inline void Instance::ChangeAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldAdjacencyModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}
}
namespace GameCore::District {
inline void Instance::ChangeGreatPersonPointMultiplier(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointMultiplier += delta;
}
}
namespace GameCore::District {
inline void Instance::ChangeGreatPersonPointAdjuster(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointAdder += delta;
}
}
namespace GameCore::District {
inline void Instance::ChangeTourismChange(int iDelta) {
    m_iTourismChange += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraRegionalRange(int iDelta) {
    m_iExtraRegionalRange += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraRegionalEntertainment(int iDelta) {
    m_iExtraRegionalEntertainment += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeExtraEntertainment(int iDelta) {
    m_iExtraEntertainment += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeWithinOneHexEspionageDefenseBonus(int iDelta) {
    m_iWithinOneHexEspionageDefenseBonus += iDelta;
}
}
namespace GameCore::District {
inline void Instance::ChangeAirSlotsModifier(int iDelta) {
    m_iAirSlotsModifier += iDelta;
}
}
namespace GameCore::District {
inline uint Instance::GetID() const {
    return m_id.get();
}
}
namespace GameCore::District {
inline bool Instance::CanAttack() const {
    return GetAttackStrength(false) > FixedPoint(0);
}
}
namespace GameCore::District {
inline bool Instance::HasRemainingAttacks() const {
    return m_iRemainingAttacks.get() > 0;
}
}
namespace GameCore::District {
inline void Instance::SetCost(int iNewValue) {
    m_iCost = iNewValue;
}
}
namespace GameCore::District {
inline void Instance::SetPillaged(bool bPillaged) {
    m_bPillaged = bPillaged;
}
}

namespace GameCore::District {
inline void Instance::SetLocation(int iX, int iY) {
    m_kLocation.edit().x = iX;
    m_kLocation.edit().y = iY;
}
}
namespace GameCore::District {
inline void Instance::SetType(GameCore::DistrictTypes eType) {
    m_eDistrictType = eType;
}
}
namespace GameCore::District {
inline int Instance::GetX() const {
    return m_kLocation.get().x;
}
}
namespace GameCore::District {
inline int Instance::GetY() const {
    return m_kLocation.get().y;
}
}
namespace GameCore::District {
inline int Instance::GetAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldAdjacencyModifiers.get()[int(eYield)];
}
}

namespace GameCore::District {
inline bool Instance::HasWalls() const {
    return GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) < GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
}
}

namespace GameCore::District {
inline void Instance::SetLastTurnDamaged(int iTurn) {
    m_iLastTurnDamaged = iTurn;
}
}

namespace GameCore::District {

// Linux XP2 RVA 0x2420e20
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() { return m_kProperties.edit(); }

// Linux XP2 RVA 0x20bcfa0
inline bool Instance::IsMarkedForDelete() const {
    return m_MarkedForDelete;
}

} // namespace GameCore::District

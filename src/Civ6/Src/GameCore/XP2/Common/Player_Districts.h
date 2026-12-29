#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

struct DistrictCreateYield {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    bool m_bYieldBasedOnAppeal;
    bool m_bMustReplaceImprovement;
    GameCore::ImprovementTypes m_eImprovement;
    // XP2 declaration 0x2ae4850
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae4340
    DistrictCreateYield();
};

} // namespace GameCore::Player

class AutoVariableString;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player {

struct DistrictCreateUnit {
    GameCore::DistrictTypes m_eDistrict;
    uint m_eUnitTypeHash;
    // XP2 declaration 0x2ae48b0
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae4410
    DistrictCreateUnit();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DistrictAndBuildingsCreateUnitWithAbilityByClass {
    GameCore::UnitAbilityTypes m_eAbility;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::UnitPromotionClassTypes m_ePromotionClass;
    // XP2 declaration 0x2ae4910
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae44b0
    DistrictAndBuildingsCreateUnitWithAbilityByClass();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DistrictUnlockTech {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::TechTypes m_eTechnology;
    // XP2 declaration 0x2ae4970
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae4630
    DistrictUnlockTech();
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct DistrictUnlockCivic {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::CivicTypes m_eCivic;
    // XP2 declaration 0x2ae49d0
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae45d0
    DistrictUnlockCivic();
};

} // namespace GameCore::Player

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class Districts; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Districts &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Districts &);
}

namespace GameCore::Player {

class Districts {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Districts &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Districts &);
    using DistrictList = RecycledIDContainer<GameCore::District::Instance, 8, 16>;
protected:
    FAutoArchiveClassContainer<GameCore::Player::Districts> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    GameCore::Player::Districts::DistrictList m_kDistricts;
    FAutoVariable<int, GameCore::Player::Districts> m_iFreeBuildingWhenSpecialtyDistrictConstructed;
    FAutoVariable<int, GameCore::Player::Districts> m_iEnvoysNonSpecialty;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts> m_aCurrentDistrictCost;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts> m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts> m_aSpecificDistrictGrantEnvoys;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts> m_aDistrictCannotBeBuiltAdjacentToCity;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts> m_aFeatureRequiredForSpecialtyDistricts;
    FAutoVariable<::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Districts> m_districtBuildMap;
    FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts> m_aCreationYields;
    FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts> m_aCreationUnits;
    FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts> m_aDistrictAndBuildingsCreationUnits;
    FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts> m_aUnlockTechs;
    FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts> m_aUnlockCivics;
public:
    // XP2 declaration 0x2ae03e0
    Districts(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2ae08f0
    ~Districts();
    // XP2 declaration 0x2ae0b30
    void Reset();
    // XP2 declaration 0x2ae1160
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2ae0a90
    void Uninitialize();
    // XP2 declaration 0x2ae4310
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2ae43e0
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2ae1280
    GameCore::District::Instance * Create(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrictType, GameCore::City::Instance * pkOwner);
    // XP2 declaration 0x2ae11c0
    GameCore::District::Instance * Create(int iX, int iY, GameCore::DistrictTypes eDistrictType, GameCore::City::Instance * pkOwner);
    // XP2 declaration 0x2ae12a0
    GameCore::District::Instance * CreateAt(GameCore::IDType listID);
    // XP2 declaration 0x2ae12b0
    void Destroy(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2ae12e0
    GameCore::District::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2ae12f0
    int GetCost(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae1310
    int RecomputeCost(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2ae17a0
    void RecomputeAllCosts();
    // XP2 declaration 0x2ae1800
    void AddDistrictCreateYield(GameCore::YieldTypes eYield, GameCore::DistrictTypes eDistrict, int iAmount, bool bYieldBasedOnAppeal, bool bMustReplaceImprovement, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2ae18a0
    void RemoveDistrictCreateYield(GameCore::YieldTypes eYield, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2ae1960
    int GetDistrictCreationYield(GameCore::YieldTypes & eYield, GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2ae1a10
    void AwardDistrictCreateYield(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eOldImprovement, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2ae1cd0
    void AddDistrictCreateUnit(GameCore::DistrictTypes eDistrict, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ae1d60
    void RemoveDistrictCreateUnit(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2ae1e10
    GameCore::UnitTypes GetDistrictCreationUnit(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae1eb0
    void AddDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::UnitAbilityTypes eAbility, GameCore::DistrictTypes eDistrict, GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2ae1f10
    void RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::UnitAbilityTypes eAbility, GameCore::DistrictTypes eDistrict, GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2ae1f90
    void CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::DistrictTypes eDistrict, GameCore::City::Instance * pCity);
    // XP2 declaration 0x24244b0
    void ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(GameCore::DistrictTypes eDistrict, int iDelta);
    // XP2 declaration 0x2ae20b0
    bool GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2424460
    void AddFreeBuildingWhenSpecialtyDistrictConstructed();
    // XP2 declaration 0x2424480
    void RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    // XP2 declaration 0x2ae4830
    bool GetFreeBuildingWhenSpecialtyDistrictConstructed();
    // XP2 declaration 0x24243e0
    void ChangeEnvoysNonSpecialty(int iDelta);
    // XP2 declaration 0x2ae4840
    int GetEnvoysNonSpecialty();
    // XP2 declaration 0x2424540
    void ChangeSpecificDistrictGrantEnvoys(GameCore::DistrictTypes eDistrict, int iDelta);
    // XP2 declaration 0x2ae20e0
    int GetSpecificDistrictGrantEnvoys(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2ae2240
    bool HasDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae22b0
    GameCore::CivicTypes FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae2300
    void SetDistrictUnlockCivic(GameCore::DistrictTypes eDistrict, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2ae2350
    bool HasDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae23c0
    GameCore::TechTypes FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae2410
    void SetDistrictUnlockTech(GameCore::DistrictTypes eDistrict, GameCore::TechTypes eTech);
    // XP2 declaration 0x2ae2460
    GameCore::IDType FindCityConstructing(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2ae2530
    int GetNumDistrictsOfType(GameCore::DistrictTypes eDistrict, bool includePillaged, bool includeIncomplete) const;
    // XP2 declaration 0x2ae2620
    bool CanEverZone(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae2660
    GameCore::DistrictTypes GetBuildDistrict(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae27b0
    bool HaveTechAndCivicToZone(GameCore::DistrictTypes eDistrict, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2ae2690
    bool HaveTechToZone(GameCore::DistrictTypes eDistrict, GameCore::TechTypes * pMissingTech) const;
    // XP2 declaration 0x2ae2720
    bool HaveCivicToZone(GameCore::DistrictTypes eDistrict, GameCore::CivicTypes * pMissingCivic) const;
    // XP2 declaration 0x2ae2900
    int GetReligionHealRate(const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2ae2a60
    GameCore::DistrictTypes GetMilitaryDomainDistrict(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x24244f0
    void AddDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2424510
    void RemoveDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2ae2100
    bool GetDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2424410
    void AddFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2424430
    void RemoveFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2ae2130
    bool HasAnyRequiredFeatures() const;
    // XP2 declaration 0x2ae21a0
    bool HasThisRequiredFeatureForSpecialtyDistrict(GameCore::FeatureTypes eFeature, GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2ae2b00
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x2ae2b90
    void OnDistrictConstructed(GameCore::District::Instance * district, bool originalConstruction);
    // XP2 declaration 0x21433b0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x21433c0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x2c8f590
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Begin();
    // XP2 declaration 0x2c8f5d0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator End();
    // XP2 declaration 0x20a11b0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x20a11c0
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator end() const;
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator begin();
    RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator end();
    // XP2 declaration 0x20bd0a0
    const GameCore::Player::Districts::DistrictList & GetList() const;
    // XP2 declaration 0x2428160
    uint GetCount() const;
    // XP2 declaration 0x2ae21f0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2ae0da0
    void SetCanEverZone();
};

inline DistrictCreateYield::DistrictCreateYield()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eYield(static_cast<decltype(m_eYield)>(-1)), m_iAmount(0), m_bYieldBasedOnAppeal(false),
      m_bMustReplaceImprovement(false), m_eImprovement(static_cast<decltype(m_eImprovement)>(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DistrictCreateYield::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eYield=%i , m_iAmount=%i, m_eImprovementType=%i",
        m_eDistrict, m_eYield, m_iAmount, m_eImprovement);
    return text;
}
}

#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
namespace GameCore::Player {
inline DistrictCreateUnit::DistrictCreateUnit()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eUnitTypeHash(Utilities::MakeHash("NO_UNIT")) {}
}
namespace GameCore::Player {
inline AutoVariableString DistrictCreateUnit::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eYm_eUnitTypeHashield=%i", m_eDistrict, m_eUnitTypeHash);
    return text;
}
}

namespace GameCore::Player {
inline DistrictAndBuildingsCreateUnitWithAbilityByClass::DistrictAndBuildingsCreateUnitWithAbilityByClass()
    : m_eAbility(static_cast<decltype(m_eAbility)>(-1)), m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_ePromotionClass(UnitPromotionClassTypes::NO_PROMOTION_CLASS) {}
}
namespace GameCore::Player {
inline AutoVariableString DistrictAndBuildingsCreateUnitWithAbilityByClass::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eAbility=%i, m_eDistrict=%i, m_ePromotionClass=%i",
        m_eAbility, m_eDistrict, m_ePromotionClass);
    return text;
}
}

namespace GameCore::Player {
inline DistrictUnlockTech::DistrictUnlockTech()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eTechnology(static_cast<decltype(m_eTechnology)>(-1)) {}
}
namespace GameCore::Player {
inline AutoVariableString DistrictUnlockTech::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eTechnology=%i", m_eDistrict, m_eTechnology);
    return text;
}
}

namespace GameCore::Player {
inline DistrictUnlockCivic::DistrictUnlockCivic()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eCivic(static_cast<decltype(m_eCivic)>(-1)) {}
}
namespace GameCore::Player {
inline AutoVariableString DistrictUnlockCivic::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eCivic=%i", m_eDistrict, m_eCivic);
    return text;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x20bd0a0
inline const Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::Player

namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::begin() const {
    return m_kDistricts.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::end() const {
    return m_kDistricts.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::Begin() const {
    return m_kDistricts.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::End() const {
    return m_kDistricts.End();
}
}
namespace GameCore::Player {
inline void Districts::ChangeEnvoysNonSpecialty(int iDelta) {
    m_iEnvoysNonSpecialty.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Districts::AddFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature) {
    m_aFeatureRequiredForSpecialtyDistricts.edit()[static_cast<size_t>(eFeature)] += 1;
}
}
namespace GameCore::Player {
inline void Districts::RemoveFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature) {
    m_aFeatureRequiredForSpecialtyDistricts.edit()[static_cast<size_t>(eFeature)] += -1;
}
}
namespace GameCore::Player {
inline void Districts::AddFreeBuildingWhenSpecialtyDistrictConstructed() {
    m_iFreeBuildingWhenSpecialtyDistrictConstructed.edit() += 1;
}
}
namespace GameCore::Player {
inline void Districts::RemoveFreeBuildingWhenSpecialtyDistrictConstructed() {
    m_iFreeBuildingWhenSpecialtyDistrictConstructed.edit() += -1;
}
}
namespace GameCore::Player {
inline void Districts::ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.edit()[static_cast<size_t>(eDistrict)] += iDelta;
}
}
namespace GameCore::Player {
inline void Districts::AddDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) {
    m_aDistrictCannotBeBuiltAdjacentToCity.edit()[static_cast<size_t>(eDistrict)] += 1;
}
}
namespace GameCore::Player {
inline void Districts::RemoveDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) {
    m_aDistrictCannotBeBuiltAdjacentToCity.edit()[static_cast<size_t>(eDistrict)] += -1;
}
}
namespace GameCore::Player {
inline void Districts::ChangeSpecificDistrictGrantEnvoys(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aSpecificDistrictGrantEnvoys.edit()[static_cast<size_t>(eDistrict)] += iDelta;
}
}
namespace GameCore::Player {
inline uint Districts::GetCount() const {
    return m_kDistricts.Size();
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4310
inline const GameCore::Player::Instance & Districts::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2ae43e0
inline GameCore::Player::Instance & Districts::EditPlayer() {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2ae4830
inline bool Districts::GetFreeBuildingWhenSpecialtyDistrictConstructed() {
    return m_iFreeBuildingWhenSpecialtyDistrictConstructed.get() > 0;
}

// Linux XP2 RVA 0x2ae4840
inline int Districts::GetEnvoysNonSpecialty() {
    return m_iEnvoysNonSpecialty.get();
}

// Linux XP2 RVA 0x2c8f590
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Districts::Begin() {
    return m_kDistricts.Begin();
}

// Linux XP2 RVA 0x2c8f5d0
inline RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Districts::End() {
    return m_kDistricts.End();
}

} // namespace GameCore::Player

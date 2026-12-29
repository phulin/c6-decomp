#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

struct BeliefYield {
    GameCore::BeliefYieldTypes m_eBeliefYield;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    int m_iPerXItems;
    GameCore::DistrictTypes m_eDistrict;
    // XP2 declaration 0x2b62500
    BeliefYield();
    // XP2 declaration 0x2b627f0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct ReligionBuildingYieldModifier {
    GameCore::YieldTypes m_eYield;
    int m_iMultiplier;
    bool m_bFounderOnly;
    // XP2 declaration 0x2b62570
    ReligionBuildingYieldModifier();
    // XP2 declaration 0x2b62850
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class GameAttribute;
namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Religion; }
namespace GameCore::Game { class ReligionData; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Religion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Religion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Religion &);
}

namespace GameCore::Player {

class Religion {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Religion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Religion &);
    FAutoArchiveClassContainer<GameCore::Player::Religion> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    GameCore::Game::Religion * m_pGameReligion;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Religion> m_xFaithBalance;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Religion> m_xFaithRateChange;
    FAutoVariable<GameCore::BeliefTypes, GameCore::Player::Religion> m_ePantheonType;
    FAutoVariable<int, GameCore::Player::Religion> m_iNumBeliefsEarned;
    FAutoVariable<GameCore::GreatPersonIndividualTypes, GameCore::Player::Religion> m_eGreatPersonFounder;
    FAutoVariable<GameCore::PlotCoord, GameCore::Player::Religion> m_kHolyCityCoord;
    FAutoVariable<eastl::vector<GameCore::Player::BeliefYield, eastl::allocator>, GameCore::Player::Religion> m_BeliefYields;
    FAutoVariable<eastl::vector<GameCore::Player::ReligionBuildingYieldModifier, eastl::allocator>, GameCore::Player::Religion> m_BuildingYieldModifiers;
    FAutoVariable<int, GameCore::Player::Religion> m_iReligionBuildingDiscount;
    FAutoVariable<int, GameCore::Player::Religion> m_iSpreadDistance;
    FAutoVariable<int, GameCore::Player::Religion> m_iCombatLoss;
    FAutoVariable<int, GameCore::Player::Religion> m_bInquisition;
    FAutoVariable<bool, GameCore::Player::Religion> m_bGainsAllFollowerBeliefs;
    FAutoVariable<bool, GameCore::Player::Religion> m_bFounderBeliefOfMajorityReligion;
    FAutoVariable<int, GameCore::Player::Religion> m_iFaithPerPeacefulReligionFounder;
    FAutoVariable<int, GameCore::Player::Religion> m_iSpreadMultiplier;
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Religion> m_eSpreadEnhancingTech;
    FAutoVariable<int, GameCore::Player::Religion> m_iTechEnabledSpreadMultiplier;
    FAutoVariable<int, GameCore::Player::Religion> m_iNaturalWonderRelic;
    FAutoVariable<int, GameCore::Player::Religion> m_iFaithFromDispersal;
    FAutoVariable<int, GameCore::Player::Religion> m_iReligiousPressurePerGreatPersonActivated;
    FAutoVariable<int, GameCore::Player::Religion> m_aiEnableWallAttackWholeGameSameReligion;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Religion> m_aiEnableWallAttackWholeGameSameReligionPromotionClass;
    FAutoVariable<int, GameCore::Player::Religion> m_iStartInquisitionCharges;
    FAutoVariable<int, GameCore::Player::Religion> m_iSpreadTradeRoutePressureDestinationModifier;
    FAutoVariable<int, GameCore::Player::Religion> m_iSpreadTradeRoutePressureOriginModifier;
    FAutoVariable<int, GameCore::Player::Religion> m_iAddFaithHarvestModifier;
    FAutoVariable<int, GameCore::Player::Religion> m_iAddFaithChopModifier;
    FAutoVariable<int, GameCore::Player::Religion> m_iAddFaithBarbarianPlunderModifier;
    FAutoVariable<int, GameCore::Player::Religion> m_bAdoptsAllyFoundedReligions;
    FAutoVariable<int, GameCore::Player::Religion> m_bTreatAllyCapitalAsHolyCity;
    FAutoVariable<int, GameCore::Player::Religion> m_bTreatHolySitesAsHolyCity;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Religion> m_aUnitsReligionStrengthByReligion;
    GameCore::Message::Handle m_kGreatPersonActivatedHandle;
public:
    // XP2 declaration 0x2b5d9b0
    Religion(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b5e670
    ~Religion();
    // XP2 declaration 0x2b5e830
    void Initialize(GameCore::Player::Instance * pPlayer, GameCore::Game::Religion * pGameReligion);
    // XP2 declaration 0x2b5edc0
    void Uninitialize();
    // XP2 declaration 0x2b5eaa0
    void Reset();
    // XP2 declaration 0x2b5e980
    void OnGreatPersonActivated(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes greatPersonType);
    // XP2 declaration 0x2b622f0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2b624b0
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b5f430
    void DoReligion();
    // XP2 declaration 0x2b5fbd0
    void SpreadMyReligion();
    // XP2 declaration 0x2b60740
    void SpreadReligionFromOneCity(GameCore::ReligionTypes eReligion, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b60910
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::City::Instance * pkFromCity, const GameCore::City::Instance * pkToCity) const;
    // XP2 declaration 0x2b625d0
    int GetSpreadDistance() const;
    // XP2 declaration 0x24222a0
    void ChangeSpreadDistance(int iChange);
    // XP2 declaration 0x2b60c00
    void ApplyReligiousCombatImpact(GameCore::ReligionTypes eWinningReligion, GameCore::ReligionTypes eLosingReligion, GameCore::PlotCoord kLocation, GameCore::PlayerTypes eResponsiblePlayer, bool bCapture);
    // XP2 declaration 0x2b5efd0
    void SpreadReligiousPressure(GameCore::ReligionTypes eWinningReligion, GameCore::ReligionTypes eLosingReligion, GameCore::PlotCoord kLocation, GameCore::PlayerTypes eResponsiblePlayer, int iPressure, GameCore::FixedPoint xPressureRemoved, int iRange);
    // XP2 declaration 0x2423f50
    void ChangeReligiousPressurePerGreatPersonActivated(int iDelta);
    // XP2 declaration 0x2b62490
    int GetReligiousPressurePerGreatPersonActivated();
    // XP2 declaration 0x2be2180
    bool GetEnableWallAttackWholeGameSameReligion() const;
    // XP2 declaration 0x2422760
    void ChangeEnableWallAttackWholeGameSameReligion(int iDelta);
    // XP2 declaration 0x2b5fdb0
    bool GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const;
    // XP2 declaration 0x2422790
    void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int iDelta, GameCore::UnitPromotionClassTypes ePromotionClass);
    // XP2 declaration 0x2b62610
    int GetCombatLoss() const;
    // XP2 declaration 0x2422270
    void ChangeCombatLoss(int iChange);
    // XP2 declaration 0x2b5fe00
    GameAttribute CalculateFaithYield(bool bIncludeSteps) const;
    // XP2 declaration 0x2b5f500
    GameCore::FixedPoint GetFaithYield() const;
    // XP2 declaration 0x2b3d450
    GameCore::FixedPoint GetFaithRateChange() const;
    // XP2 declaration 0x2b35630
    void ChangeFaithRateChange(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2b60d20
    void SetFaithRateChange(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x20deaa0
    GameCore::FixedPoint GetFaithBalance() const;
    // XP2 declaration 0x2b5fad0
    void ChangeFaithBalance(GameCore::FixedPoint iDelta);
    // XP2 declaration 0x2b60d80
    void SetFaithBalance(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x2b5f550
    void CheckNewPurchases(GameCore::FixedPoint xFaithIncome);
    // XP2 declaration 0x2b602c0
    GameCore::FixedPoint GetYieldFromBeliefs(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b605b0
    void AddBeliefYield(GameCore::BeliefYieldTypes eBeliefYieldType, GameCore::YieldTypes eYield, int iAmount, int iPerXItems, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2b60620
    int GetReligiousBuildingYieldMultiplier(GameCore::YieldTypes eYield, bool bIsFounder) const;
    // XP2 declaration 0x2b60680
    void AddReligiousBuildingModifier(GameCore::YieldTypes eYield, int iMultiplier, bool bFounderOnly);
    // XP2 declaration 0x2b606e0
    GameCore::BuildingTypes GetWorshipBuilding() const;
    // XP2 declaration 0x2889760
    int GetReligionBuildingDiscount() const;
    // XP2 declaration 0x2422220
    void ChangeReligionBuildingDiscount(int iDelta);
    // XP2 declaration 0x2b60e30
    bool CanAffordUnit(uint uiCityID, GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const;
    // XP2 declaration 0x2b60eb0
    bool CanAffordBuilding(uint uiCityID, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2b60fb0
    bool CanAffordPlot(uint uiCityID, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x2b60f30
    bool CanAffordDistrict(uint uiCityID, GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2421610
    void ChangeFaithFromDispersal(int iChange);
    // XP2 declaration 0x263d2e0
    int GetFaithFromDispersal() const;
    // XP2 declaration 0x24289b0
    void SetStartInquisitionCharges(int iNewValue);
    // XP2 declaration 0x2da03f0
    int GetStartInquisitionCharges() const;
    // XP2 declaration 0x2b5fb20
    bool CanCreatePantheon(bool bCheckFaithTotal) const;
    // XP2 declaration 0x2b60ff0
    GameCore::BeliefTypes GetPantheon() const;
    // XP2 declaration 0x2b61000
    void SetPantheon(GameCore::BeliefTypes ePantheon);
    // XP2 declaration 0x2b5fb10
    bool HasCreatedPantheon() const;
    // XP2 declaration 0x2b60fc0
    bool HasCreatedReligion() const;
    // XP2 declaration 0x2b60be0
    GameCore::Game::ReligionData * GetReligionCreated() const;
    // XP2 declaration 0x2b5ee20
    GameCore::ReligionTypes GetReligionTypeCreated() const;
    // XP2 declaration 0x2b61020
    bool IsReligionCreatedBy(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b61050
    bool HasReligiousFoundingUnit() const;
    // XP2 declaration 0x217a5a0
    int GetNumBeliefsEarned() const;
    // XP2 declaration 0x2b610d0
    void ChangeNumBeliefsEarned(int iNewValue);
    // XP2 declaration 0x29ecc30
    GameCore::GreatPersonIndividualTypes GetGreatPersonFounder() const;
    // XP2 declaration 0x2b61200
    void SetGreatPersonFounder(GameCore::GreatPersonIndividualTypes eGreatPersonIndividual);
    // XP2 declaration 0x2b61220
    GameCore::City::Instance * GetHolyCity() const;
    // XP2 declaration 0x2b61230
    void SetHolyCity(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b61290
    bool HasLaunchedInquisition() const;
    // XP2 declaration 0x2b612a0
    void SetLaunchedInquisition(bool bNewValue);
    // XP2 declaration 0x2b612c0
    void CreateRelic(GameCore::PlotCoord kLocation, GameCore::RelicSource eRelicSource);
    // XP2 declaration 0x2b5ee50
    GameCore::ReligionTypes GetReligionInMajorityOfCities() const;
    // XP2 declaration 0x2bc5850
    int GetNaturalWonderRelic() const;
    // XP2 declaration 0x24243a0
    void SetNaturalWonderRelic(int iChange);
    // XP2 declaration 0x2b61600
    bool GainsAllFollowerBeliefs() const;
    // XP2 declaration 0x2b61610
    void SetGainsAllFollowerBeliefs(bool bNewValue);
    // XP2 declaration 0x217a440
    bool GainsFounderBeliefOfMajorityReligion() const;
    // XP2 declaration 0x2421290
    void SetFounderBeliefOfMajorityReligion(bool bNewValue);
    // XP2 declaration 0x2b604b0
    int GetFaithFromPeacefulReligionFounders() const;
    // XP2 declaration 0x24210c0
    void ChangeFaithPerPeacefulReligionFounder(int iValue);
    // XP2 declaration 0x2b61630
    void SetTreatHolySitesAsHolyCities(bool bValue);
    // XP2 declaration 0x28c5340
    bool TreatHolySitesAsHolyCities() const;
    // XP2 declaration 0x2b61650
    void SetAdoptsAllyFoundedReligions(bool bshouldAdopt);
    // XP2 declaration 0x28c52b0
    bool AdoptsAllyFoundedReligions() const;
    // XP2 declaration 0x2b61670
    void SetTreatAllyCapitalAsHolyCity(bool bValue);
    // XP2 declaration 0x28c5330
    bool TreatAllyCapitalAsHolyCity() const;
    // XP2 declaration 0x2d9fb70
    int GetFaithHarvestModifier() const;
    // XP2 declaration 0x2423ed0
    void ChangeFaithHarvestModifier(int iChange);
    int GetFaithChopModifier() const;
    // XP2 declaration 0x2423f00
    void ChangeFaithChopModifier(int iChange);
    int GetFaithBarbarianPlunderModifier() const;
    void ChangeFaithBarbarianPlunderModifier(int);
    // XP2 declaration 0x2c0d7e0
    int GetSpreadTradeRoutePressureDestinationModifier() const;
    // XP2 declaration 0x242c9f0
    void ChangeSpreadTradeRoutePressureDestinationModifier(int iDelta);
    // XP2 declaration 0x2c0d7c0
    int GetSpreadTradeRoutePressureOriginModifier() const;
    // XP2 declaration 0x242ca10
    void ChangeSpreadTradeRoutePressureOriginModifier(int iDelta);
    // XP2 declaration 0x2b61690
    int GetSpreadModifier() const;
    // XP2 declaration 0x2b616f0
    void SetSpreadModifier(int iSpreadMultiplier, GameCore::TechTypes eSpreadEnhancingTech, int iTechEnabledSpreadMultiplier);
    // XP2 declaration 0x242cfe0
    void ChangeUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion, int iDelta);
    // XP2 declaration 0x2b61740
    int GetUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2b5fcd0
    void CheckNotifications();
    // XP2 declaration 0x2b613c0
    GameCore::City::Instance * GetNearestRelicSlot(GameCore::PlotCoord kInputLocation, GameCore::BuildingTypes & eReturnedBuildingType, int & iReturnedSlot) const;
};

inline BeliefYield::BeliefYield()
    : m_eBeliefYield(BeliefYieldTypes(-1)),
      m_eYield(YieldTypes(-1)),
      m_iAmount(0),
      m_iPerXItems(1),
      m_eDistrict(DistrictTypes(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString BeliefYield::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eBeliefYield=%i, m_eYield=%i , m_iAmount=%i, m_iPerXItems=%i m_eDistrict=%i",
        m_eBeliefYield, m_eYield, m_iAmount, m_iPerXItems, m_eDistrict);
    return text;
}
}

namespace GameCore::Player {
inline ReligionBuildingYieldModifier::ReligionBuildingYieldModifier()
    : m_eYield(YieldTypes(-1)),
      m_iMultiplier(0),
      m_bFounderOnly(true) {}
}
namespace GameCore::Player {
inline AutoVariableString ReligionBuildingYieldModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i , m_iMultiplier=%i, m_bFounderOnly=%i",
        m_eYield, m_iMultiplier, m_bFounderOnly);
    return text;
}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b622f0
inline const GameCore::Player::Instance & Religion::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
namespace GameCore::Player {
inline GameCore::FixedPoint Religion::GetFaithBalance() const {
    return m_xFaithBalance.get();
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithRateChange(GameCore::FixedPoint xDelta) {
    SetFaithRateChange(GetFaithRateChange() + xDelta);
}
}

namespace GameCore::Player {
inline bool Religion::GainsFounderBeliefOfMajorityReligion() const {
    return m_bFounderBeliefOfMajorityReligion.get();
}
}
namespace GameCore::Player {
inline int Religion::GetNumBeliefsEarned() const {
    return m_iNumBeliefsEarned.get();
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithPerPeacefulReligionFounder(int iValue) {
    m_iFaithPerPeacefulReligionFounder += iValue;
}
}
namespace GameCore::Player {
inline void Religion::SetFounderBeliefOfMajorityReligion(bool bNewValue) {
    m_bFounderBeliefOfMajorityReligion = bNewValue;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithFromDispersal(int iChange) {
    m_iFaithFromDispersal += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeReligionBuildingDiscount(int iDelta) {
    m_iReligionBuildingDiscount += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeCombatLoss(int iChange) {
    m_iCombatLoss += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadDistance(int iChange) {
    m_iSpreadDistance += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeEnableWallAttackWholeGameSameReligion(int iDelta) {
    m_aiEnableWallAttackWholeGameSameReligion.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithHarvestModifier(int iChange) {
    m_iAddFaithHarvestModifier += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeFaithChopModifier(int iChange) {
    m_iAddFaithChopModifier += iChange;
}
}
namespace GameCore::Player {
inline void Religion::ChangeReligiousPressurePerGreatPersonActivated(int iDelta) {
    m_iReligiousPressurePerGreatPersonActivated.edit() += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::SetNaturalWonderRelic(int iChange) {
    m_iNaturalWonderRelic += iChange;
}
}
namespace GameCore::Player {
inline void Religion::SetStartInquisitionCharges(int iNewValue) {
    m_iStartInquisitionCharges = iNewValue;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(int iDelta) {
    m_iSpreadTradeRoutePressureDestinationModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeSpreadTradeRoutePressureOriginModifier(int iDelta) {
    m_iSpreadTradeRoutePressureOriginModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Religion::ChangeUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion, int iDelta) {
    m_aUnitsReligionStrengthByReligion.edit()[static_cast<size_t>(eReligion)] += iDelta;
}
}
namespace GameCore::Player {
inline int Religion::GetFaithFromDispersal() const {
    return m_iFaithFromDispersal.get();
}
}
namespace GameCore::Player {
inline int Religion::GetReligionBuildingDiscount() const {
    return m_iReligionBuildingDiscount.get();
}
}
namespace GameCore::Player {
inline bool Religion::AdoptsAllyFoundedReligions() const {
    return m_bAdoptsAllyFoundedReligions.get() != 0;
}
}
namespace GameCore::Player {
inline bool Religion::TreatAllyCapitalAsHolyCity() const {
    return m_bTreatAllyCapitalAsHolyCity.get() != 0;
}
}
namespace GameCore::Player {
inline bool Religion::TreatHolySitesAsHolyCities() const {
    return m_bTreatHolySitesAsHolyCity.get() != 0;
}
}
namespace GameCore::Player {
inline GameCore::GreatPersonIndividualTypes Religion::GetGreatPersonFounder() const {
    return m_eGreatPersonFounder.get();
}
}
namespace GameCore::Player {
inline int Religion::GetNaturalWonderRelic() const {
    return m_iNaturalWonderRelic.get();
}
}
namespace GameCore::Player {
inline bool Religion::GetEnableWallAttackWholeGameSameReligion() const {
    return m_aiEnableWallAttackWholeGameSameReligion.get() > 0;
}
}
namespace GameCore::Player {
inline int Religion::GetSpreadTradeRoutePressureOriginModifier() const {
    return m_iSpreadTradeRoutePressureOriginModifier.get();
}
}
namespace GameCore::Player {
inline int Religion::GetSpreadTradeRoutePressureDestinationModifier() const {
    return m_iSpreadTradeRoutePressureDestinationModifier.get();
}
}
namespace GameCore::Player {
inline int Religion::GetFaithHarvestModifier() const {
    return m_iAddFaithHarvestModifier.get();
}
}
namespace GameCore::Player {
inline int Religion::GetStartInquisitionCharges() const {
    return m_iStartInquisitionCharges.get();
}
}
namespace GameCore::Player {
inline void Religion::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int iDelta, GameCore::UnitPromotionClassTypes ePromotionClass) {
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit()[uint(ePromotionClass)] += iDelta;
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Religion::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Religion::GetFaithRateChange() const {
    return m_xFaithRateChange.get();
}
}

namespace GameCore::Player {
inline int Religion::GetReligiousPressurePerGreatPersonActivated() {
    return m_iReligiousPressurePerGreatPersonActivated.get();
}
}
namespace GameCore::Player {
inline int Religion::GetSpreadDistance() const {
    return m_iSpreadDistance.get();
}
}
namespace GameCore::Player {
inline int Religion::GetCombatLoss() const {
    return m_iCombatLoss.get();
}
}

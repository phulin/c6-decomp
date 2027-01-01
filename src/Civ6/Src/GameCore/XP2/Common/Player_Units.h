#pragma once

#include <string>
#include <EASTL/hash_map.h>
#include <EASTL/vector.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

class RandomPromotionSelection {
public:
    GameCore::UnitPromotionTypes m_ePromotion;
    int m_iTimesSelected;
    // XP2 declaration 0x2ba86d0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Player {

class ProposedPromotion {
public:
    GameCore::UnitPromotionTypes m_ePromotion;
    GameCore::IDType m_iUnitID;
    // XP2 declaration 0x2ba8730
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { class ProposedPromotion; }

namespace GameCore::Player {

using ProposedPromotionList = eastl::vector<GameCore::Player::ProposedPromotion, eastl::allocator>;

using UnitHashCountHashMap = eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class BasePromotion {
public:
    GameCore::UnitTypes m_eUnit;
    GameCore::UnitPromotionTypes m_ePromotion;
    int m_iCount;
    // XP2 declaration 0x2ba8790
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { struct InitializationParameters; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"


namespace GameCore::Player { class Units; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Units &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Units &);
}

namespace GameCore::Player {

class Units {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Units &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Units &);
    using UnitList = RecycledIDContainer<GameCore::Unit::Instance, 8, 16>;
    using UnitIDArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >;

    // The 2024 release ignores modifiers whose definition index is out of range.
#ifdef _WIN32
    static constexpr bool CheckModifierIndices = true;
#else
    static constexpr bool CheckModifierIndices = false;
#endif

protected:
    FAutoArchiveClassContainer<GameCore::Player::Units> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pkParent;
    GameCore::Player::Units::UnitList m_kUnits;
    uint m_uiPeakUnits;
    FAutoVariable<eastl::vector<GameCore::UnitTypes, eastl::allocator>, GameCore::Player::Units> m_kUnlimitedPromotionChoiceUnitTypes;
    FAutoVariable<::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_unitBuildMap;
    FAutoVariable<bool, GameCore::Player::Units> m_bNoSettlingCities;
    FAutoVariable<bool, GameCore::Player::Units> m_bNoForeignHeal;
    FAutoVariable<bool, GameCore::Player::Units> m_bNoNeutralHeal;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_bUnitBuildDisabled;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aCurrentUnitCost;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiCurrentUnitResourceCost;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_axUnitProductionMultiplier;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiExtraUnitCopy;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiEnableWallAttackWholeGamePromotionClass;
    FAutoVariable<::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aUnitFreePass;
    FAutoVariable<::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aUnitEmbarkationPass;
    FAutoVariable<eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units> m_aiAddOnDistrictFounding;
    FAutoVariable<int, GameCore::Player::Units> m_iExtraBuildCharges;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiExtraBuildCharges;
    FAutoVariable<int, GameCore::Player::Units> m_iExtraSpreadCharges;
    FAutoVariable<int, GameCore::Player::Units> m_iEmbarkedMovementModifier;
    FAutoVariable<int, GameCore::Player::Units> m_iUpgradeMilitaryFormationOnCityConquestCount;
    FAutoVariable<eastl::vector<GameCore::Player::RandomPromotionSelection, eastl::allocator>, GameCore::Player::Units> m_PromotionSelections;
    FAutoVariable<eastl::vector<GameCore::Player::ProposedPromotion, eastl::allocator>, GameCore::Player::Units> m_ProposedPromotions;
    FAutoVariable<eastl::vector<GameCore::Player::BasePromotion, eastl::allocator>, GameCore::Player::Units> m_BasePromotions;
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eLandCorpsUnlockCivic;
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eLandArmyUnlockCivic;
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eNavalCorpsUnlockCivic;
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eNavalArmyUnlockCivic;
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eLandCorpsUnlockTech;
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eLandArmyUnlockTech;
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eNavalCorpsUnlockTech;
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eNavalArmyUnlockTech;
    FAutoVariable<int, GameCore::Player::Units> m_iLandCorpsModifiedStrength;
    FAutoVariable<int, GameCore::Player::Units> m_iLandArmyModifiedStrength;
    FAutoVariable<int, GameCore::Player::Units> m_iNavalCorpsModifiedStrength;
    FAutoVariable<int, GameCore::Player::Units> m_iNavalArmyModifiedStrength;
    FAutoVariable<int, GameCore::Player::Units> m_iEnableWallAttackWholeGame;
    FAutoVariable<int, GameCore::Player::Units> m_iRockBandAlbumSalesModifier;
    FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> m_eBannedProductionYield;
    FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> m_eFavoredProductionYield;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Units> m_xFavoredProductionModifier;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Units> m_xUpgradeCostModifier;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiUnitFuelDemands;
public:
    // XP2 declaration 0x2ba2f90
    Units();
    // XP2 declaration 0x2ba40d0
    ~Units();
    // XP2 declaration 0x2ba4620
    void Reset();
    // XP2 declaration 0x2ba4e90
    void Initialize(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x2ba4510
    void Uninitialize();
    // XP2 declaration 0x2ba4f30
    GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters);
    // XP2 declaration 0x2ba52c0
    GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement);
    // XP2 declaration 0x2ba5450
    GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, int iX, int iY, const GameCore::Unit::Placement::Parameters * pkPlacement);
    // XP2 declaration 0x2ba54a0
    GameCore::Unit::Instance * CreateAt(GameCore::IDType listID);
    // XP2 declaration 0x2ba5310
    void Destroy(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2ba54b0
    void DelayedDestroy(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2ba5580
    GameCore::Unit::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2ba5590
    GameCore::Unit::Instance * Find(GameCore::UnitTypes type) const;
    // XP2 declaration 0x2ba5680
    int GetNumUnitsOfType(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2ba5720
    int GetNumUnitsOfPromotionClass(const char * promotionClass) const;
    // XP2 declaration 0x2421ea0
    void ChangeFreePass(GameCore::UnitTypes eBuildUnit);
    // XP2 declaration 0x2ba5830
    bool FindFreePass(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2ba5890
    void RemoveFreePass(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x21c10a0
    bool CanEverTrain(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x1fccc80
    GameCore::UnitTypes GetBuildUnit(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x285fa00
    bool IsBuildDisabled(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2429640
    void SetBuildDisabled(GameCore::UnitTypes eUnit, bool bNewValue);
    // XP2 declaration 0x2d9e7a0
    bool IsSettlingDisabled() const;
    // XP2 declaration 0x2428830
    void SetSettlingDisabled(bool bNewValue);
    // XP2 declaration 0x2bf55a0
    bool IsNoForeignHeal() const;
    // XP2 declaration 0x24287a0
    void SetNoForeignHeal(bool bNewValue);
    // XP2 declaration 0x2bf55b0
    bool IsNoNeutralHeal() const;
    // XP2 declaration 0x24287c0
    void SetNoNeutralHeal(bool bNewValue);
    // XP2 declaration 0x2ba5960
    int GetCost(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2ba5980
    int RecomputeCost(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5b60
    int RecomputeResourceCost(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5c00
    void RecomputeAllCosts();
    // XP2 declaration 0x2ba5b10
    int GetResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2c496a0
    GameCore::FixedPoint GetUpgradeCostModifier() const;
    // XP2 declaration 0x242ca60
    void ChangeUpgradeCostModifier(int iDelta);
    void ChangeResourceDemandPerTurn(GameCore::ResourceTypes, int);
    // XP2 declaration 0x2b74960
    int GetResourceDemandPerTurn(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2ba5c70
    bool CanEmbark(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2ba5e90
    void AddEmbarkUnitPass(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5ec0
    void RemoveEmbarkUnitPass(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5e40
    bool HasEmbarkUnitPass(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2422f70
    void ChangeProductionModifier(GameCore::UnitTypes eUnit, int iDelta);
    // XP2 declaration 0x21c1290
    GameCore::FixedPoint GetUnitProductionMultiplier(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2705c80
    GameCore::YieldTypes GetBannedProductionYield() const;
    // XP2 declaration 0x2ba5fa0
    void SetBannedProductionYield(GameCore::YieldTypes eNewYield);
    // XP2 declaration 0x285f7c0
    GameCore::YieldTypes GetFavoredProductionYield() const;
    // XP2 declaration 0x242c1e0
    void SetFavoredProductionYield(GameCore::YieldTypes eNewYield);
    // XP2 declaration 0x285f7d0
    GameCore::FixedPoint GetFavoredProductionYieldModifier() const;
    // XP2 declaration 0x242c200
    void ChangeFavoredProductionYieldModifier(int iDelta);
    // XP2 declaration 0x2421070
    void ChangeExtraUnitCopy(GameCore::UnitTypes eUnit, int iChange);
    // XP2 declaration 0x2ba60b0
    void ChangeExtraUnitCopyTag(std::string sTag, int iChange);
    // XP2 declaration 0x21c12c0
    int GetExtraUnitCopy(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2422550
    void ChangeExtraBuildCharges(GameCore::UnitTypes eUnit, int iChange);
    // XP2 declaration 0x21d5f00
    int GetExtraBuildCharges(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x24230f0
    void ChangeExtraSpreadCharges(int iChange);
    int GetExtraSpreadCharges() const;
    // XP2 declaration 0x2421000
    void ChangeEmbarkedMovementModifier(int iDelta);
    // XP2 declaration 0x2c2c380
    int GetEmbarkedMovementModifier() const;
    // XP2 declaration 0x24282c0
    void ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange);
    // XP2 declaration 0x28e1160
    bool IsUpgradeMilitaryFormationOnCityConquest() const;
    // XP2 declaration 0x2ba6160
    int GetNumUnitsFromCity(GameCore::UnitTypes eUnitType, GameCore::IDType cityID) const;
    int GetEnableWallAttackWholeGame() const;
    // XP2 declaration 0x242ce60
    void ChangeEnableWallAttackWholeGame(int iNewValue);
    // XP2 declaration 0x2be2160
    bool GetEnableWallAttackWholeGamePromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const;
    // XP2 declaration 0x242ce90
    void ChangeEnableWallAttackWholeGamePromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass, int iNewValue);
    // XP2 declaration 0x2ba6230
    void AddUnlimitedPromotionChoiceUnitType(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba62e0
    void RemoveUnlimitedPromotionChoiceUnitType(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba6270
    bool UnitTypeReceievesUnlimitedPromotionChoices(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba6370
    void GenerateRandomPromotions(GameCore::UnitTypes eUnit, GameCore::IDType iUnitID);
    // XP2 declaration 0x2ba6680
    bool IsProposedPromotion(GameCore::IDType iUnitID, GameCore::UnitPromotionTypes ePromotion) const;
    // XP2 declaration 0x2ba6730
    void SetPromotionSelected(GameCore::IDType iUnitID, GameCore::UnitPromotionTypes ePromotion, bool bClearProposals);
    // XP2 declaration 0x2ba68a0
    void SwapProposedPromotionUnitID(GameCore::IDType iOldID, GameCore::IDType iNewID);
    // XP2 declaration 0x2ba6900
    bool HasProposedPromotions(GameCore::IDType iID) const;
    // XP2 declaration 0x2ba6950
    GameCore::CivicTypes GetCorpsArmyUnlockCivic(bool bLand, bool bCorps) const;
    // XP2 declaration 0x2ba6990
    void SetCorpsArmyUnlockCivic(bool bLand, bool bCorps, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2ba69d0
    GameCore::TechTypes GetCorpsArmyUnlockTech(bool bLand, bool bCorps) const;
    // XP2 declaration 0x2ba6a10
    void SetCorpsArmyUnlockTech(bool bLand, bool bCorps, GameCore::TechTypes eTech);
    // XP2 declaration 0x2ba6a50
    void SetModifiedArmyCorpsStrength(bool bLand, bool bCorps, int iAmount);
    // XP2 declaration 0x2ba6ab0
    int GetModifiedArmyCorpsStrength(bool bLand, bool bCorps) const;
    // XP2 declaration 0x242c6f0
    void ChangeRockBandAlbumSalesModifier(int iDelta);
    // XP2 declaration 0x2c45830
    int GetRockBandAlbumSalesModifier() const;
    // XP2 declaration 0x2ba6af0
    const GameCore::Player::UnitHashCountHashMap * GetAddOnDistrictFounding(uint32 districtHash, uint32 * foundDistrictHash) const;
    // XP2 declaration 0x2ba6bf0
    void ChangeAddOnDistrictFounding(uint32 districtHash, uint32 unitHash, int iDelta);
    // XP2 declaration 0x2ba6c30
    uint GetNextExtractingArchaeologistID() const;
    bool IsLevied(GameCore::UnitTypes);
    // XP2 declaration 0x2ba6d00
    bool ChangeBasePromotionCount(GameCore::UnitTypes eUnit, GameCore::UnitPromotionTypes ePromotion, int iDelta);
    // XP2 declaration 0x2ba6e10
    bool AddRandomBasePromotion(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba6f70
    bool HasBasePromotion(GameCore::UnitTypes eUnit, GameCore::UnitPromotionTypes ePromotion);
    // XP2 declaration 0x2ba7120
    eastl::vector<GameCore::UnitPromotionTypes, eastl::allocator> GetUnitBasePromotions(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba6fd0
    void AssignBasePromotionsToUnits();
    // XP2 declaration 0x2ba71d0
    void AssignBasePromotions(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2021450
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x2021470
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x2020c20
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Begin();
    // XP2 declaration 0x2020c30
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator End();
    // XP2 declaration 0x2036bb0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x2036bc0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator end() const;
    // XP2 declaration 0x1fe4da0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator begin();
    // XP2 declaration 0x1fe4db0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator end();
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator cbegin() const;
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator cend() const;
    // XP2 declaration 0x20bd020
    const GameCore::Player::Units::UnitList & GetList() const;
    // XP2 declaration 0x2ba7290
    uint GetUnitIDs(GameCore::Player::Units::UnitIDArray & kIDs) const;
    // XP2 declaration 0x1fe4ee0
    uint GetCount() const;
    // XP2 declaration 0x24254a0
    uint GetPeakUnits() const;
    // XP2 declaration 0x2ba7360
    void DoTurnActivate();
    // XP2 declaration 0x2ba79e0
    void DoEndTurn();
    // XP2 declaration 0x2ba8410
    void DoTechUpdates();
    // XP2 declaration 0x2ba84f0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2ba2a30
    void SetCanEverTrain();
    // XP2 declaration 0x2ba4dd0
    void InitializeResourceCosts();
};

// Linux XP2 RVA 0x24254a0
inline uint Units::GetPeakUnits() const { return m_uiPeakUnits; }

// Linux XP2 RVA 0x20bd020
inline const GameCore::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::end() {
    return m_kUnits.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return m_kUnits.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return m_kUnits.end();
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges += iChange;
}
}
inline bool GameCore::Player::Units::IsSettlingDisabled() const { return m_bNoSettlingCities.get(); }
inline bool GameCore::Player::Units::IsNoForeignHeal() const { return m_bNoForeignHeal.get(); }
inline bool GameCore::Player::Units::IsNoNeutralHeal() const { return m_bNoNeutralHeal.get(); }
inline GameCore::YieldTypes GameCore::Player::Units::GetBannedProductionYield() const { return m_eBannedProductionYield.get(); }
inline GameCore::YieldTypes GameCore::Player::Units::GetFavoredProductionYield() const { return m_eFavoredProductionYield.get(); }
inline int GameCore::Player::Units::GetEmbarkedMovementModifier() const { return m_iEmbarkedMovementModifier.get(); }
inline int GameCore::Player::Units::GetRockBandAlbumSalesModifier() const { return m_iRockBandAlbumSalesModifier.get(); }
namespace GameCore::Player {
inline uint Units::GetCount() const {
    return m_kUnits.Size();
}
}
namespace GameCore::Player {
inline void Units::SetNoForeignHeal(bool bNewValue) {
    m_bNoForeignHeal = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetNoNeutralHeal(bool bNewValue) {
    m_bNoNeutralHeal = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetSettlingDisabled(bool bNewValue) {
    m_bNoSettlingCities = bNewValue;
}
}
namespace GameCore::Player {
inline void Units::SetFavoredProductionYield(YieldTypes eNewYield) {
    m_eFavoredProductionYield = eNewYield;
}
}
namespace GameCore::Player {
inline void Units::SetBuildDisabled(UnitTypes eUnit, bool bNewValue) {
    if (CheckModifierIndices && static_cast<uint>(eUnit) >= m_bUnitBuildDisabled.get().size()) return;
    m_bUnitBuildDisabled.edit()[static_cast<int>(eUnit)] = bNewValue;
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetFavoredProductionYieldModifier() const {
    return m_xFavoredProductionModifier.get();
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetUpgradeCostModifier() const {
    return m_xUpgradeCostModifier.get();
}
}
namespace GameCore::Player {
inline bool Units::IsUpgradeMilitaryFormationOnCityConquest() const {
    return m_iUpgradeMilitaryFormationOnCityConquestCount.get() > 0;
}
}
namespace GameCore::Player {
inline FixedPoint Units::GetUnitProductionMultiplier(UnitTypes eUnit) const {
    return m_axUnitProductionMultiplier.get()[static_cast<int>(eUnit)];
}
}
namespace GameCore::Player {
inline int Units::GetExtraUnitCopy(UnitTypes eUnit) const {
    if (!CheckModifierIndices || static_cast<uint>(eUnit) < m_aiExtraUnitCopy.get().size())
        if (!CheckModifierIndices || static_cast<uint>(eUnit) < m_aiExtraUnitCopy.get().size())
        if (!CheckModifierIndices || static_cast<uint>(eUnit) < m_aiExtraUnitCopy.get().size())
        return m_aiExtraUnitCopy.get()[static_cast<int>(eUnit)];
    return 0;
    return 0;
    return 0;
}
}
namespace GameCore::Player {
inline bool Units::GetEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass) const {
    return m_aiEnableWallAttackWholeGamePromotionClass.get()[static_cast<int>(ePromotionClass)] > 0;
}
}
namespace GameCore::Player {
inline int Units::GetResourceDemandPerTurn(ResourceTypes eResource) const {
    if (!CheckModifierIndices || static_cast<uint>(eResource) < m_aiUnitFuelDemands.get().size())
        return m_aiUnitFuelDemands.get()[static_cast<int>(eResource)];
    return 0;
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraUnitCopy(UnitTypes eUnit, int iChange) {
    if (CheckModifierIndices && static_cast<uint>(eUnit) >= m_aiExtraUnitCopy.get().size()) return;
    auto& copies = m_aiExtraUnitCopy.edit()[static_cast<int>(eUnit)];
    copies += iChange;
}
}
namespace GameCore::Player {
inline void Units::ChangeEnableWallAttackWholeGamePromotionClass(UnitPromotionClassTypes ePromotionClass, int iNewValue) {
    if (CheckModifierIndices &&
        static_cast<uint>(ePromotionClass) >= m_aiEnableWallAttackWholeGamePromotionClass.get().size()) return;
    auto& count = m_aiEnableWallAttackWholeGamePromotionClass.edit()[static_cast<int>(ePromotionClass)];
    count += iNewValue;
}
}
namespace GameCore::Player {
inline void Units::ChangeExtraBuildCharges(UnitTypes eUnit, int iChange) {
    if (static_cast<int>(eUnit) < static_cast<int>(m_aiExtraBuildCharges.get().size()) && static_cast<int>(eUnit) >= 0) {
        const int iNewValue = m_aiExtraBuildCharges.get()[static_cast<int>(eUnit)] + iChange;
        m_aiExtraBuildCharges.edit()[static_cast<int>(eUnit)] = iNewValue >= 0 ? iNewValue : 0;
    }
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::Begin() {
    return m_kUnits.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::iterator Units::End() {
    return m_kUnits.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}
}
namespace GameCore::Player {
inline void Units::ChangeEmbarkedMovementModifier(int iDelta) {
    m_iEmbarkedMovementModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange) {
    m_iUpgradeMilitaryFormationOnCityConquestCount += iChange;
}
}
namespace GameCore::Player {
inline void Units::ChangeRockBandAlbumSalesModifier(int iDelta) {
    m_iRockBandAlbumSalesModifier += iDelta;
}
}
namespace GameCore::Player {
inline void Units::ChangeEnableWallAttackWholeGame(int iNewValue) {
    m_iEnableWallAttackWholeGame += iNewValue;
}
}
namespace GameCore::Player {
inline UnitTypes Units::GetBuildUnit(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    if (index >= 0) return m_unitBuildMap.get()[index];
    return UnitTypes(-1);
}
}
namespace GameCore::Player {
inline bool Units::CanEverTrain(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 && m_unitBuildMap.get()[index] == eUnit;
}
}
namespace GameCore::Player {
inline int Units::GetExtraBuildCharges(UnitTypes eUnit) const {
    const auto& charges = m_aiExtraBuildCharges.get();
    const int size = static_cast<int>(charges.size());
    const int index = static_cast<int>(eUnit);
    return index >= 0 && index < size ? charges[index] : 0;
}
}
namespace GameCore::Player {
inline bool Units::IsBuildDisabled(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    return index >= 0 ? m_bUnitBuildDisabled.get()[index] : false;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
namespace GameCore::Player {
inline void Units::ChangeFavoredProductionYieldModifier(int iDelta) {
    m_xFavoredProductionModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::Player {
inline void Units::ChangeUpgradeCostModifier(int iDelta) {
    m_xUpgradeCostModifier += FixedPoint(iDelta * 0.01f);
}
}
namespace GameCore::Player {
inline void Units::ChangeProductionModifier(UnitTypes eUnit, int iDelta) {
    if (CheckModifierIndices && static_cast<uint>(eUnit) >= m_axUnitProductionMultiplier.get().size()) return;
    m_axUnitProductionMultiplier.edit()[static_cast<int>(eUnit)] += FixedPoint(iDelta * 0.01f);
}
}

namespace GameCore::Player {
inline void Units::ChangeFreePass(UnitTypes eBuildUnit) {
    m_aUnitFreePass.edit().push_back(eBuildUnit);
    SetCanEverTrain();
}
}

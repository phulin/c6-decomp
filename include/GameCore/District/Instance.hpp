#pragma once

#include <EASTL/vector.h>
#include "c6/fixed_point.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"
#include "Data/typed_variant.hpp"

namespace GameCore::District {

class Instance {
public:
    // XP2 declaration 0x2420e20
    // DWARF: Data::TypedVariantMap & EditDynamicProperties();
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x28bcfc0
    // DWARF: FAutoArchive & GetAutoArchive();
    ::c6::FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x291e300
    ~Instance();
    // XP2 declaration 0x291e680
    bool IsBarbarian() const;
    // XP2 declaration 0x291f2d0
    void SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue);
    // XP2 declaration 0x291f4e0
    int GetAllCalculatedTourismAdjacencyYieldModifier() const;
    // XP2 declaration 0x29207a0
    int GetAirUnitCount() const;
    // XP2 declaration 0x2920880
    // DWARF: bool GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const;
    bool GetAirUnits(xp2::Type<"GameCore::District::Instance::ComponentIDArray"> & kUnitList) const;
    // XP2 declaration 0x2920990
    bool RestoreVisualState();
    // XP2 declaration 0x2920a20
    bool RestoreVisibility();
    // XP2 declaration 0x2920a90
    const char * GetName() const;
    // XP2 declaration 0x2cac010
    // DWARF: const Data::TypedVariantMap & GetDynamicProperties() const;
    const ::Data::TypedVariantMap & GetDynamicProperties() const;
private:
    ::c6::FAutoArchiveClassContainer<GameCore::District::Instance> m_syncArchive{*this, "District::Instance"};  // 0x0
    ::c6::FAutoVariable<unsigned int, GameCore::District::Instance> m_id;  // 0x98
    bool m_MarkedForDelete;  // 0xb0
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>"> m_kLocation;  // 0xb8
    ::c6::FAutoVariable<unsigned int, GameCore::District::Instance> m_iCityID;  // 0xd0
    ::c6::FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance> m_eDistrictType;  // 0xe8
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>"> m_aYieldChanges;  // 0x100
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>"> m_aBaseYieldChanges;  // 0x130
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>"> m_aYieldAdjacencyModifiers;  // 0x160
    ::c6::FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror>, GameCore::District::Instance> m_aYieldAdjacencyMirrors;  // 0x190
    ::c6::FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange>, GameCore::District::Instance> m_aAppealYieldChanges;  // 0x1c0
    ::c6::FAutoVariable<eastl::vector<::c6::FixedPointT<8>>, GameCore::District::Instance> m_aGreatPersonPointChanges;  // 0x1f0
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointMultiplier;  // 0x220
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointAdder;  // 0x238
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iTourismChange;  // 0x250
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalRange;  // 0x268
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalEntertainment;  // 0x280
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iExtraEntertainment;  // 0x298
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>"> m_aExtraRegionalYields;  // 0x2b0
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>"> m_aTourismAdjacencyYieldModifier;  // 0x2e0
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iGarrisonDamage;  // 0x310
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iOuterDefensesDamage;  // 0x328
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iLastTurnDamaged;  // 0x340
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iRemainingAttacks;  // 0x358
    ::c6::FAutoVariable<::Data::TypedVariantMap, GameCore::District::Instance> m_kProperties;  // 0x370
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iCost;  // 0x3d8
    ::c6::FAutoVariable<bool, GameCore::District::Instance> m_bIsComplete;  // 0x3f0
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iAirSlotsModifier;  // 0x408
    ::c6::FAutoVariable<int, GameCore::District::Instance> m_iWithinOneHexEspionageDefenseBonus;  // 0x420
    ::c6::FAutoVariable<bool, GameCore::District::Instance> m_bUnderSiege;  // 0x438
    ::c6::FAutoVariable<bool, GameCore::District::Instance> m_bPillaged;  // 0x450
    xp2::Type<"GameCore::District::Combat"> m_kCombat;  // 0x468
};

} // namespace GameCore::District

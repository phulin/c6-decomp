#pragma once

#if 0 // XP2 scaffold
// GameCore::District::AdjacencyBonusMirror
namespace GameCore::District {
class AdjacencyBonusMirror {
public:
    GameCore::YieldTypes m_eYieldToMirror;  // offset 0x0
    GameCore::YieldTypes m_eYieldToGrant;  // offset 0x4
    int m_iMirrorCount;  // offset 0x8
    // XP2 declaration 0x291d3f0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::AppealYieldChange
namespace GameCore::District {
class AppealYieldChange {
public:
    GameCore::YieldTypes m_eYield;  // offset 0x0
    int m_iRequiredAppeal;  // offset 0x4
    int m_iYieldChange;  // offset 0x8
    // XP2 declaration 0x291d450
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::District::Instance
namespace GameCore::District {
class Instance {
private:
    using ComponentIDArray = Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x291d4b0  stock constructor
    Instance();
    // XP2 declaration 0x291e300
    ~Instance();
    // XP2 declaration 0x291e680
    bool IsBarbarian() const;
    // No separate body
    void SetYieldChange(GameCore::YieldTypes, int);
    // No separate body
    void SetBaseYieldChange(GameCore::YieldTypes, int);
    // No separate body
    void SetAdjacencyYieldModifier(GameCore::YieldTypes, int);
    // XP2 declaration 0x291f2d0
    void SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue);
    // No separate body
    void SetTourismChange(int);
    // No separate body
    void SetExtraRegionalRange(int);
    // No separate body
    void SetExtraRegionalEntertainment(int);
    // No separate body
    void SetExtraEntertainment(int);
    // XP2 declaration 0x291f470
    void ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x291f4e0
    int GetAllCalculatedTourismAdjacencyYieldModifier() const;
    // No separate body
    void SetAirSlotsModifier(int);
    // No separate body
    int GetAirSlotsModifier() const;
    // No separate body
    int GetRemainingAttackCount() const;
    // No separate body
    bool IsUnderSiege();
    // XP2 declaration 0x29207a0
    int GetAirUnitCount() const;
    // XP2 declaration 0x2920880
    bool GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const;
    // XP2 declaration 0x2920990
    bool RestoreVisualState();
    // XP2 declaration 0x2920a20
    bool RestoreVisibility();
    // XP2 declaration 0x2920a90
    const char * GetName() const;
    // XP2 declaration 0x28bcfc0
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2420e20
    Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x2cac010
    const Data::TypedVariantMap & GetDynamicProperties() const;
protected:
    // No separate body
    void SetLocation(GameCore::PlotCoord);
    FAutoArchiveClassContainer<GameCore::District::Instance> m_syncArchive;  // offset 0x0
    FAutoVariable<unsigned int, GameCore::District::Instance> m_id;  // offset 0x98
    bool m_MarkedForDelete;  // offset 0xb0
    FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance> m_kLocation;  // offset 0xb8
    FAutoVariable<unsigned int, GameCore::District::Instance> m_iCityID;  // offset 0xd0
    FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance> m_eDistrictType;  // offset 0xe8
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aYieldChanges;  // offset 0x100
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aBaseYieldChanges;  // offset 0x130
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aYieldAdjacencyModifiers;  // offset 0x160
    FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance> m_aYieldAdjacencyMirrors;  // offset 0x190
    FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance> m_aAppealYieldChanges;  // offset 0x1c0
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::District::Instance> m_aGreatPersonPointChanges;  // offset 0x1f0
    FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointMultiplier;  // offset 0x220
    FAutoVariable<int, GameCore::District::Instance> m_iGreatPersonPointAdder;  // offset 0x238
    FAutoVariable<int, GameCore::District::Instance> m_iTourismChange;  // offset 0x250
    FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalRange;  // offset 0x268
    FAutoVariable<int, GameCore::District::Instance> m_iExtraRegionalEntertainment;  // offset 0x280
    FAutoVariable<int, GameCore::District::Instance> m_iExtraEntertainment;  // offset 0x298
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aExtraRegionalYields;  // offset 0x2b0
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance> m_aTourismAdjacencyYieldModifier;  // offset 0x2e0
    FAutoVariable<int, GameCore::District::Instance> m_iGarrisonDamage;  // offset 0x310
    FAutoVariable<int, GameCore::District::Instance> m_iOuterDefensesDamage;  // offset 0x328
    FAutoVariable<int, GameCore::District::Instance> m_iLastTurnDamaged;  // offset 0x340
    FAutoVariable<int, GameCore::District::Instance> m_iRemainingAttacks;  // offset 0x358
    FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance> m_kProperties;  // offset 0x370
    FAutoVariable<int, GameCore::District::Instance> m_iCost;  // offset 0x3d8
    FAutoVariable<bool, GameCore::District::Instance> m_bIsComplete;  // offset 0x3f0
    FAutoVariable<int, GameCore::District::Instance> m_iAirSlotsModifier;  // offset 0x408
    FAutoVariable<int, GameCore::District::Instance> m_iWithinOneHexEspionageDefenseBonus;  // offset 0x420
    FAutoVariable<bool, GameCore::District::Instance> m_bUnderSiege;  // offset 0x438
    FAutoVariable<bool, GameCore::District::Instance> m_bPillaged;  // offset 0x450
    GameCore::District::Combat m_kCombat;  // offset 0x468
};
}
#endif // XP2 scaffold

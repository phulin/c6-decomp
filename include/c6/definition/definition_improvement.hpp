#pragma once

#include "c6/definition/definition_i_properties.hpp"

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder
namespace GameCore::Definition {
class ImprovementAdjacencyYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> > {
public:
    // XP2 declaration 0x2296c70
    static const char * GetPropertySql();
    // XP2 declaration 0x2296d20
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder
namespace GameCore::Definition {
class ImprovementBonusYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
public:
    // XP2 declaration 0x2297010
    static const char * GetPropertySql();
    // XP2 declaration 0x22970a0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementCollectionBuilder
namespace GameCore::Definition {
class ImprovementCollectionBuilder {
public:
    // XP2 declaration 0x21ff420
    static GameCore::Definition::Improvement * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ffb50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ffb60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder
namespace GameCore::Definition {
class ImprovementInvalidAdjacentFeaturePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> > {
public:
    // XP2 declaration 0x2297390
    static const char * GetPropertySql();
    // XP2 declaration 0x2297420
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297710
    static const char * GetPropertySql();
    // XP2 declaration 0x2297720
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297740
    static const char * GetPropertySql();
    // XP2 declaration 0x2297750
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementTourismCollectionPropertyBuilder
namespace GameCore::Definition {
class ImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x2297770
    static const char * GetPropertySql();
    // XP2 declaration 0x2297780
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementTraitReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22977a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22977b0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidAdjacentResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
public:
    // XP2 declaration 0x22977d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297860
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidAdjacentTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
public:
    // XP2 declaration 0x2297b50
    static const char * GetPropertySql();
    // XP2 declaration 0x2297be0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2297ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297f60
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidFeaturesPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidFeaturesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidFeaturesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature> > {
public:
    // XP2 declaration 0x2298250
    static const char * GetPropertySql();
    // XP2 declaration 0x2298260
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidResourcesPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> > {
public:
    // XP2 declaration 0x2298280
    static const char * GetPropertySql();
    // XP2 declaration 0x2298310
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementValidTerrainsPropertyBuilder
namespace GameCore::Definition {
class ImprovementValidTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2298600
    static const char * GetPropertySql();
    // XP2 declaration 0x2298610
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::TerrainReferenceCollection && validTerrains);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementYieldChangesPropertyBuilder
namespace GameCore::Definition {
class ImprovementYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> > {
public:
    // XP2 declaration 0x2298630
    static const char * GetPropertySql();
    // XP2 declaration 0x22986c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder
namespace GameCore::Definition {
class ImprovementYieldFromAppealReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22989c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference);
};
}
#endif // XP2 scaffold

namespace GameCore::Definition {
class Improvement : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DomainHash{};
    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_PlunderTypeHash{};
    std::uint32_t m_YieldFromAppealHash{};
    std::int32_t m_DefenseModifier{};
    std::int32_t m_GrantFortification{};
    std::int32_t m_MovementChange{};
    std::int32_t m_PlunderAmount{};
    std::int32_t m_ReligiousUnitHealRate{};
    std::int32_t m_RequiresRiver{};
    std::int32_t m_ValidAdjacentTerrainAmount{};
    std::int32_t m_YieldFromAppealPercent{};

    // Linux XP2 RVA 0x1fccd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21d5e80
    [[nodiscard]] std::int32_t GetDefenseModifier() const { return m_DefenseModifier; }
    // Linux XP2 RVA 0x2a3e060
    [[nodiscard]] std::uint32_t GetDomainHash() const { return m_DomainHash; }
    // Linux XP2 RVA 0x21d5e90
    [[nodiscard]] std::int32_t GetGrantFortification() const { return m_GrantFortification; }
    // Linux XP2 RVA 0x1fe5b50
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x2bcad80
    [[nodiscard]] std::int32_t GetMovementChange() const { return m_MovementChange; }
    // Linux XP2 RVA 0x20e09a0
    [[nodiscard]] std::int32_t GetPlunderAmount() const { return m_PlunderAmount; }
    // Linux XP2 RVA 0x28e0b50
    [[nodiscard]] std::uint32_t GetPlunderTypeHash() const { return m_PlunderTypeHash; }
    // Linux XP2 RVA 0x2bf5620
    [[nodiscard]] std::int32_t GetReligiousUnitHealRate() const { return m_ReligiousUnitHealRate; }
    // Linux XP2 RVA 0x2a3e010
    [[nodiscard]] std::int32_t GetRequiresRiver() const { return m_RequiresRiver; }
    // Linux XP2 RVA 0x1ffbfc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x2a3e470
    [[nodiscard]] std::int32_t GetValidAdjacentTerrainAmount() const { return m_ValidAdjacentTerrainAmount; }
    // Linux XP2 RVA 0x2bf6a60
    [[nodiscard]] std::uint32_t GetYieldFromAppealHash() const { return m_YieldFromAppealHash; }
    // Linux XP2 RVA 0x21d5e20
    [[nodiscard]] std::int32_t GetYieldFromAppealPercent() const { return m_YieldFromAppealPercent; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement
    // XP2 declaration 0x223a0a0
    Improvement();
    // XP2 declaration 0x227d350
    // XP2 declaration 0x227d480
    virtual ~Improvement();  // virtual slot 0
    // No separate body
    Improvement(const GameCore::Definition::Improvement &);
    // No separate body
    Improvement(GameCore::Definition::Improvement &&);
    // No separate body
    GameCore::Definition::Improvement & operator=(const GameCore::Definition::Improvement &);
    // No separate body
    GameCore::Definition::Improvement & operator=(GameCore::Definition::Improvement &&);
    // XP2 declaration 0x2282070
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223a2e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22dd8a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e2c30  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2a3e1e0  stock definition
    bool IsAdjacentSeaResource() const;
    // XP2 declaration 0x223a2f0
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    // XP2 declaration 0x2a3e070  stock definition
    bool IsAdjacentToLand() const;
    // XP2 declaration 0x223a310
    void SetIsAdjacentToLand(bool adjacentToLand);
    // XP2 declaration 0x223a330
    void SetAirSlots(int32 airSlots);
    // XP2 declaration 0x223a340
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x223a350
    void SetIsBarbarianCamp(bool barbarianCamp);
    // XP2 declaration 0x2a3e110  stock definition
    bool IsBuildable() const;
    // XP2 declaration 0x223a370
    void SetIsBuildable(bool buildable);
    // XP2 declaration 0x2a3dff0  stock definition
    bool IsBuildInLine() const;
    // XP2 declaration 0x223a390
    void SetIsBuildInLine(bool buildInLine);
    // XP2 declaration 0x2a3dfe0  stock definition
    bool IsBuildOnFrontier() const;
    // XP2 declaration 0x223a3b0
    void SetIsBuildOnFrontier(bool buildOnFrontier);
    // XP2 declaration 0x26d4490  stock definition
    bool IsCanBuildOutsideTerritory() const;
    // XP2 declaration 0x223a3d0
    void SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory);
    // XP2 declaration 0x2882f10  stock definition
    bool IsCapturable() const;
    // XP2 declaration 0x223a3f0
    void SetIsCapturable(bool capturable);
    // XP2 declaration 0x2a3e040  stock definition
    bool IsCoast() const;
    // XP2 declaration 0x223a410
    void SetIsCoast(bool coast);
    // XP2 declaration 0x223a430
    void SetDefenseModifier(int32 defenseModifier);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21ff060
    void SetDescription(const char * description);
    // XP2 declaration 0x223a440
    void SetDispersalGold(int32 dispersalGold);
    // No separate body
    const char * GetDomain() const;
    // XP2 declaration 0x21ff0d0
    void SetDomain(const char * domain);
    // XP2 declaration 0x2a3e0c0  stock definition
    bool IsEnforceTerrain() const;
    // XP2 declaration 0x223a450
    void SetIsEnforceTerrain(bool enforceTerrain);
    // XP2 declaration 0x223a470
    void SetIsGoody(bool goody);
    // XP2 declaration 0x2bcae50  stock definition
    bool IsGoodyNotify() const;
    // XP2 declaration 0x223a490
    void SetIsGoodyNotify(bool goodyNotify);
    // No separate body
    GameCore::Optional<int> GetGoodyRange() const;
    // XP2 declaration 0x223a4b0
    void SetGoodyRange(const GameCore::Optional<int> & goodyRange);
    // XP2 declaration 0x223a4c0
    void SetGrantFortification(int32 grantFortification);
    // XP2 declaration 0x223a4d0
    void SetHousing(int32 housing);
    // No separate body
    const char * GetIcon() const;
    // XP2 declaration 0x21ff110
    void SetIcon(const char * icon);
    // No separate body
    const char * GetImprovementOnRemove() const;
    // XP2 declaration 0x21ff130
    void SetImprovementOnRemove(const char * improvementOnRemove);
    // XP2 declaration 0x20f3fc0  stock definition
    const char * GetImprovementType() const;
    // XP2 declaration 0x21ff1b0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e020  stock definition
    GameCore::Optional<int> GetMinimumAppeal() const;
    // XP2 declaration 0x223a4e0
    void SetMinimumAppeal(const GameCore::Optional<int> & minimumAppeal);
    // XP2 declaration 0x223a4f0
    void SetMovementChange(int32 movementChange);
    // XP2 declaration 0x242fe60
    const char * GetName() const;
    // XP2 declaration 0x21ff1f0
    void SetName(const char * name);
    // XP2 declaration 0x2a3e050  stock definition
    bool IsNoAdjacentSpecialtyDistrict() const;
    // XP2 declaration 0x223a500
    void SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict);
    // XP2 declaration 0x2882f00  stock definition
    bool IsOnePerCity() const;
    // XP2 declaration 0x223a520
    void SetIsOnePerCity(bool onePerCity);
    // XP2 declaration 0x2a3dfd0  stock definition
    bool IsOnlyOpenBorders() const;
    // XP2 declaration 0x223a540
    void SetIsOnlyOpenBorders(bool onlyOpenBorders);
    // XP2 declaration 0x223a560
    void SetPlunderAmount(int32 plunderAmount);
    // No separate body
    const char * GetPlunderType() const;
    // XP2 declaration 0x21ff210
    void SetPlunderType(const char * plunderType);
    // XP2 declaration 0x2a81220
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21ff250
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x26d1580
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21ff2c0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x223a570
    void SetReligiousUnitHealRate(int32 religiousUnitHealRate);
    // XP2 declaration 0x223a580
    void SetIsRemovable(bool removable);
    // XP2 declaration 0x223a5a0
    void SetIsRemoveOnEntry(bool removeOnEntry);
    // XP2 declaration 0x2a3e1f0  stock definition
    bool IsRequiresAdjacentBonusOrLuxury() const;
    // XP2 declaration 0x223a5c0
    void SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury);
    // XP2 declaration 0x2a3e200  stock definition
    bool IsRequiresAdjacentLuxury() const;
    // XP2 declaration 0x223a5e0
    void SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury);
    // XP2 declaration 0x223a600
    void SetRequiresRiver(int32 requiresRiver);
    // XP2 declaration 0x2a3dfc0  stock definition
    bool IsSameAdjacentValid() const;
    // XP2 declaration 0x223a610
    void SetIsSameAdjacentValid(bool sameAdjacentValid);
    // No separate body
    GameCore::Optional<int> GetTilesPerGoody() const;
    // XP2 declaration 0x223a630
    void SetTilesPerGoody(const GameCore::Optional<int> & tilesPerGoody);
    // XP2 declaration 0x223a640
    void SetTilesRequired(int32 tilesRequired);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21ff330
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x223a650
    void SetValidAdjacentTerrainAmount(int32 validAdjacentTerrainAmount);
    // XP2 declaration 0x281fc20
    int32 GetWeaponSlots() const;
    // XP2 declaration 0x223a660
    void SetWeaponSlots(int32 weaponSlots);
    // XP2 declaration 0x2870f90  stock definition
    bool IsWorkable() const;
    // XP2 declaration 0x223a670
    void SetIsWorkable(bool workable);
    // No separate body
    const char * GetYieldFromAppeal() const;
    // XP2 declaration 0x21ff3a0
    void SetYieldFromAppeal(const char * yieldFromAppeal);
    // XP2 declaration 0x223a690
    void SetYieldFromAppealPercent(int32 yieldFromAppealPercent);
    // XP2 declaration 0x21d5dc0  stock definition
    const GameCore::Definition::Improvement_AdjacencyReferenceCollection & GetAdjacencyYieldChanges() const;
    // XP2 declaration 0x2296f70
    void SetAdjacencyYieldChanges(GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges);
    // XP2 declaration 0x2a414c0  stock definition
    const GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection & GetBonusYieldChanges() const;
    // XP2 declaration 0x22972f0
    void SetBonusYieldChanges(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges);
    // XP2 declaration 0x2a3e0a0  stock definition
    const GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection & GetInvalidAdjacentFeature() const;
    // XP2 declaration 0x2297670
    void SetInvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature);
    // XP2 declaration 0x1fe2630  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2297730
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x1fe2620  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2297760
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d5e30
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetTourismCollection() const;
    // XP2 declaration 0x2297790
    void SetTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
    // XP2 declaration 0x29f24d0  stock definition
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x22977c0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x2a3e1c0  stock definition
    const GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection & GetValidAdjacentResources() const;
    // XP2 declaration 0x2297ab0
    void SetValidAdjacentResources(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
    // XP2 declaration 0x2a3e080  stock definition
    const GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection & GetValidAdjacentTerrains() const;
    // XP2 declaration 0x2297e30
    void SetValidAdjacentTerrains(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
    // XP2 declaration 0x21d5ea0  stock definition
    const GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection & GetValidBuildUnits() const;
    // XP2 declaration 0x22981b0
    void SetValidBuildUnits(GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
    // XP2 declaration 0x21d5fa0  stock definition
    const GameCore::Definition::FeatureReferenceCollection & GetValidFeatures() const;
    // XP2 declaration 0x2298270
    void SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures);
    // XP2 declaration 0x21d5f40  stock definition
    const GameCore::Definition::Improvement_ValidResourceReferenceCollection & GetValidResources() const;
    // XP2 declaration 0x2298560
    void SetValidResources(GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources);
    // XP2 declaration 0x2a3e0d0  stock definition
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x2298620
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x21d5d70  stock definition
    const GameCore::Definition::Improvement_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x2298910
    void SetYieldChanges(GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x21d5e10  stock definition
    const GameCore::Definition::Yield * GetYieldFromAppealReference() const;
    // XP2 declaration 0x22989d0
    void SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference);
    // XP2 declaration 0x231ca30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_ImprovementOnRemoveHash;  // offset 0x24
    int32 m_AirSlots;  // offset 0x2c
    int32 m_Appeal;  // offset 0x30
    int32 m_DispersalGold;  // offset 0x38
    int32 m_Housing;  // offset 0x40
    int32 m_TilesRequired;  // offset 0x54
    int32 m_WeaponSlots;  // offset 0x5c
    GameCore::Optional<int> m_GoodyRange;  // offset 0x64
    GameCore::Optional<int> m_MinimumAppeal;  // offset 0x6c
    GameCore::Optional<int> m_TilesPerGoody;  // offset 0x74
    String::Basic m_Domain;  // offset 0x80
    String::Basic m_Icon;  // offset 0x88
    String::Basic m_ImprovementType;  // offset 0x90
    String::Basic m_Name;  // offset 0x98
    String::Basic m_PlunderType;  // offset 0xa0
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0xa8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ImprovementOnRemove;  // offset 0xb8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0xc8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0xd8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TraitType;  // offset 0xe8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_YieldFromAppeal;  // offset 0xf8
    bool m_AdjacentSeaResource : 1;  // offset 0x108
    bool m_AdjacentToLand : 1;  // offset 0x108
    bool m_BarbarianCamp : 1;  // offset 0x108
    bool m_Buildable : 1;  // offset 0x108
    bool m_BuildInLine : 1;  // offset 0x108
    bool m_BuildOnFrontier : 1;  // offset 0x108
    bool m_CanBuildOutsideTerritory : 1;  // offset 0x108
    bool m_Capturable : 1;  // offset 0x108
    bool m_Coast : 1;  // offset 0x109
    bool m_EnforceTerrain : 1;  // offset 0x109
    bool m_Goody : 1;  // offset 0x109
    bool m_GoodyNotify : 1;  // offset 0x109
    bool m_NoAdjacentSpecialtyDistrict : 1;  // offset 0x109
    bool m_OnePerCity : 1;  // offset 0x109
    bool m_OnlyOpenBorders : 1;  // offset 0x109
    bool m_Removable : 1;  // offset 0x109
    bool m_RemoveOnEntry : 1;  // offset 0x10a
    bool m_RequiresAdjacentBonusOrLuxury : 1;  // offset 0x10a
    bool m_RequiresAdjacentLuxury : 1;  // offset 0x10a
    bool m_SameAdjacentValid : 1;  // offset 0x10a
    bool m_Workable : 1;  // offset 0x10a
    GameCore::Definition::Improvement_AdjacencyReferenceCollection m_AdjacencyYieldChanges;  // offset 0x110
    GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection m_BonusYieldChanges;  // offset 0x128
    GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection m_InvalidAdjacentFeature;  // offset 0x140
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x158
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x160
    GameCore::Definition::Improvement_TourismReferenceCollection m_TourismCollection;  // offset 0x168
    const GameCore::Definition::Trait * m_TraitReference;  // offset 0x180
    GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection m_ValidAdjacentResources;  // offset 0x188
    GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection m_ValidAdjacentTerrains;  // offset 0x1a0
    GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection m_ValidBuildUnits;  // offset 0x1b8
    GameCore::Definition::FeatureReferenceCollection m_ValidFeatures;  // offset 0x1d0
    GameCore::Definition::Improvement_ValidResourceReferenceCollection m_ValidResources;  // offset 0x1e8
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;  // offset 0x200
    GameCore::Definition::Improvement_YieldChangeReferenceCollection m_YieldChanges;  // offset 0x218
    const GameCore::Definition::Yield * m_YieldFromAppealReference;  // offset 0x230
#endif // XP2 scaffold
};
}

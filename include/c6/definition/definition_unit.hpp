#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitAiInfoCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> > {
public:
    // XP2 declaration 0x2323860
    static const char * GetPropertySql();
    // XP2 declaration 0x23238f0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitBaseUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2323be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2323c70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2323f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2323f70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitCaptureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> > {
public:
    // XP2 declaration 0x2323f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2324020
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCollectionBuilder
namespace GameCore::Definition {
class UnitCollectionBuilder {
public:
    // XP2 declaration 0x221b780
    static GameCore::Definition::Unit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c190
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x2324310
    static const char * GetPropertySql();
    // XP2 declaration 0x2324320
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitMandatoryObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324340
    static const char * GetPropertySql();
    // XP2 declaration 0x2324350
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243b0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2324400
    static const char * GetPropertySql();
    // XP2 declaration 0x2324410
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324430
    static const char * GetPropertySql();
    // XP2 declaration 0x2324440
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324460
    static const char * GetPropertySql();
    // XP2 declaration 0x2324470
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324490
    static const char * GetPropertySql();
    // XP2 declaration 0x23244a0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23244d0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324500
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplacedByCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x2324520
    static const char * GetPropertySql();
    // XP2 declaration 0x23245b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplacesCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder
namespace GameCore::Definition {
class UnitStrategicResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23248d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitTraitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324900
    static const char * GetPropertySql();
    // XP2 declaration 0x2324910
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitUpgradeUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2324930
    static const char * GetPropertySql();
    // XP2 declaration 0x2324940
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitYieldReferencePropertyBuilder
namespace GameCore::Definition {
class UnitYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324960
    static const char * GetPropertySql();
    // XP2 declaration 0x2324970
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

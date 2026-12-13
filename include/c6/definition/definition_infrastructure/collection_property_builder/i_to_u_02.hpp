#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
private:
    /* template argument Derived = GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> */
public:
    // XP2 declaration 0x2220990
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
private:
    /* template argument Derived = GameCore::Definition::AgendaTraitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> */
public:
    // XP2 declaration 0x2220bf0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> > {
private:
    /* template argument Derived = GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> */
public:
    // XP2 declaration 0x2222df0
    static void ResolveReferences<GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> > {
private:
    /* template argument Derived = GameCore::Definition::BuildingMutuallyExclusiveBuildingReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding> */
public:
    // XP2 declaration 0x2225530
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
private:
    /* template argument Derived = GameCore::Definition::BuildingStartingBuildingCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> */
public:
    // XP2 declaration 0x2225f20
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::BuildingValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::BuildingValidTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x22263b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
private:
    /* template argument Derived = GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> */
public:
    // XP2 declaration 0x2228cc0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
private:
    /* template argument Derived = GameCore::Definition::CivicPolicyCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> */
public:
    // XP2 declaration 0x2229050
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
private:
    /* template argument Derived = GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> */
public:
    // XP2 declaration 0x22292b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
private:
    /* template argument Derived = GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> */
public:
    // XP2 declaration 0x2229e30
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
private:
    /* template argument Derived = GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> */
public:
    // XP2 declaration 0x2229f60
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> > {
private:
    /* template argument Derived = GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> */
public:
    // XP2 declaration 0x222a090
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> > {
private:
    /* template argument Derived = GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> */
public:
    // XP2 declaration 0x222a1c0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
private:
    /* template argument Derived = GameCore::Definition::CivilizationTraitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> */
public:
    // XP2 declaration 0x222a2f0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> > {
private:
    /* template argument Derived = GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict> */
public:
    // XP2 declaration 0x222f330
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
private:
    /* template argument Derived = GameCore::Definition::DistrictProjectCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> */
public:
    // XP2 declaration 0x222f660
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
private:
    /* template argument Derived = GameCore::Definition::DistrictStartingBuildingCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> */
public:
    // XP2 declaration 0x222fb20
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::DistrictValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::DistrictValidTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x222fe80
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
private:
    /* template argument Derived = GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> */
public:
    // XP2 declaration 0x2232500
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> > {
private:
    /* template argument Derived = GameCore::Definition::EraStartingBuildingCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding> */
public:
    // XP2 declaration 0x2232630
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> > {
private:
    /* template argument Derived = GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> */
public:
    // XP2 declaration 0x2232760
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
private:
    /* template argument Derived = GameCore::Definition::EraStartingCivicCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> */
public:
    // XP2 declaration 0x2232890
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> > {
private:
    /* template argument Derived = GameCore::Definition::EraStartingEraCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> */
public:
    // XP2 declaration 0x22329c0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
private:
    /* template argument Derived = GameCore::Definition::EraStartingGovernmentCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> */
public:
    // XP2 declaration 0x2232af0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> > {
private:
    /* template argument Derived = GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> */
public:
    // XP2 declaration 0x2232c20
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::EraTechCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> > {
private:
    /* template argument Derived = GameCore::Definition::EraTechCollectionReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology> */
public:
    // XP2 declaration 0x2232d50
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::FeatureAdjacentTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x2233dc0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::FeatureNotAdjacentTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x2234150
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> > {
private:
    /* template argument Derived = GameCore::Definition::FeatureStartBiasFeatureCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature> */
public:
    // XP2 declaration 0x22344b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::FeatureValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::FeatureValidTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x2234710
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> > {
private:
    /* template argument Derived = GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment> */
public:
    // XP2 declaration 0x22361d0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> > {
private:
    /* template argument Derived = GameCore::Definition::GovernorSecretSocietyCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety> */
public:
    // XP2 declaration 0x2236ad0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementAdjacencyYieldChangesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency> */
public:
    // XP2 declaration 0x223a6a0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_Adjacency> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementBonusYieldChangesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> */
public:
    // XP2 declaration 0x223a7d0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementInvalidAdjacentFeaturePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> */
public:
    // XP2 declaration 0x223a900
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementTourismCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> */
public:
    // XP2 declaration 0x223ac30
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> */
public:
    // XP2 declaration 0x223ae60
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementValidAdjacentTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> */
public:
    // XP2 declaration 0x223af90
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> */
public:
    // XP2 declaration 0x223b0c0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidBuildUnit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementValidResourcesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> */
public:
    // XP2 declaration 0x223b320
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementValidTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x223b450
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ImprovementYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> > {
private:
    /* template argument Derived = GameCore::Definition::ImprovementYieldChangesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange> */
public:
    // XP2 declaration 0x223b580
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_YieldChange> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
private:
    /* template argument Derived = GameCore::Definition::LeaderReligionCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> */
public:
    // XP2 declaration 0x223dde0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::LeaderTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
private:
    /* template argument Derived = GameCore::Definition::LeaderTraitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> */
public:
    // XP2 declaration 0x223df10
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> > {
private:
    /* template argument Derived = GameCore::Definition::MapGreatPersonClassesReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass> */
public:
    // XP2 declaration 0x223e7a0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Map_GreatPersonClass> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> > {
private:
    /* template argument Derived = GameCore::Definition::PolicyPolicyModifiersPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> */
public:
    // XP2 declaration 0x2241780
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::PolicyModifier> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
private:
    /* template argument Derived = GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> */
public:
    // XP2 declaration 0x22422a0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> > {
private:
    /* template argument Derived = GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> */
public:
    // XP2 declaration 0x22423d0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
private:
    /* template argument Derived = GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> */
public:
    // XP2 declaration 0x2242700
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> > {
private:
    /* template argument Derived = GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> */
public:
    // XP2 declaration 0x2242c30
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> > {
private:
    /* template argument Derived = GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> */
public:
    // XP2 declaration 0x2243990
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_BuildingCost> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> > {
private:
    /* template argument Derived = GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> */
public:
    // XP2 declaration 0x22444b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
private:
    /* template argument Derived = GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> */
public:
    // XP2 declaration 0x2244fd0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> > {
private:
    /* template argument Derived = GameCore::Definition::RandomEventDamageCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> */
public:
    // XP2 declaration 0x2245410
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> > {
private:
    /* template argument Derived = GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> */
public:
    // XP2 declaration 0x2245540
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> > {
private:
    /* template argument Derived = GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> */
public:
    // XP2 declaration 0x2245770
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> */
public:
    // XP2 declaration 0x22458a0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> > {
private:
    /* template argument Derived = GameCore::Definition::RandomEventYieldCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> */
public:
    // XP2 declaration 0x22459d0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>, GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> > {
private:
    /* template argument Derived = GameCore::Definition::ResolutionEffectsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> */
public:
    // XP2 declaration 0x226b340
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceHarvestsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceHarvestsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceHarvestsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest> */
public:
    // XP2 declaration 0x226b6e0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceImprovementAdjacentResourceCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> */
public:
    // XP2 declaration 0x226b810
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentResource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceImprovementCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource> */
public:
    // XP2 declaration 0x226b940
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidResource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceResourceProjectCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> */
public:
    // XP2 declaration 0x226bc70
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> */
public:
    // XP2 declaration 0x226bda0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceStrategicUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> */
public:
    // XP2 declaration 0x226bed0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceTradeRouteYieldChangesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield> */
public:
    // XP2 declaration 0x226c000
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceValidTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceValidTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x226c130
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
private:
    /* template argument Derived = GameCore::Definition::ResourceYieldChangeCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> */
public:
    // XP2 declaration 0x226c260
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::RouteValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> > {
private:
    /* template argument Derived = GameCore::Definition::RouteValidBuildUnitsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit> */
public:
    // XP2 declaration 0x226d310
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> > {
private:
    /* template argument Derived = GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> */
public:
    // XP2 declaration 0x226dd30
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> > {
private:
    /* template argument Derived = GameCore::Definition::StrategyConditionCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> */
public:
    // XP2 declaration 0x2270000
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> > {
private:
    /* template argument Derived = GameCore::Definition::StrategyPriorityCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> */
public:
    // XP2 declaration 0x2270130
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> > {
private:
    /* template argument Derived = GameCore::Definition::StrategyYieldCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> */
public:
    // XP2 declaration 0x2270360
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> */
public:
    // XP2 declaration 0x2271250
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement_Tourism> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyMandatoryObsoleteTechCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> */
public:
    // XP2 declaration 0x2271380
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> */
public:
    // XP2 declaration 0x22714b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> */
public:
    // XP2 declaration 0x22715e0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyPrereqTechCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq> */
public:
    // XP2 declaration 0x2271710
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyProjectCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> */
public:
    // XP2 declaration 0x2271840
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TechnologyUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
private:
    /* template argument Derived = GameCore::Definition::TechnologyUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> */
public:
    // XP2 declaration 0x2271970
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
private:
    /* template argument Derived = GameCore::Definition::TerrainClassTerrainsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> */
public:
    // XP2 declaration 0x22726b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> > {
private:
    /* template argument Derived = GameCore::Definition::TerrainImprovementAdjacentTerrainCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> */
public:
    // XP2 declaration 0x2272040
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TerrainImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> > {
private:
    /* template argument Derived = GameCore::Definition::TerrainImprovementCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain> */
public:
    // XP2 declaration 0x2272170
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_ValidTerrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> > {
private:
    /* template argument Derived = GameCore::Definition::TerrainStartBiasTerrainCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain> */
public:
    // XP2 declaration 0x22722a0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TerrainTerrainClassesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> > {
private:
    /* template argument Derived = GameCore::Definition::TerrainTerrainClassesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass> */
public:
    // XP2 declaration 0x22723d0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TerrainValidResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> > {
private:
    /* template argument Derived = GameCore::Definition::TerrainValidResourcesPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource> */
public:
    // XP2 declaration 0x2272500
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> > {
private:
    /* template argument Derived = GameCore::Definition::TraitModifierCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> */
public:
    // XP2 declaration 0x2272a10
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>, GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> > {
private:
    /* template argument Derived = GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> */
public:
    // XP2 declaration 0x22752e0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> > {
private:
    /* template argument Derived = GameCore::Definition::UnitAiInfoCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> */
public:
    // XP2 declaration 0x2273b60
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
private:
    /* template argument Derived = GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> */
public:
    // XP2 declaration 0x2273c90
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> > {
private:
    /* template argument Derived = GameCore::Definition::UnitCaptureCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> */
public:
    // XP2 declaration 0x2273ef0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
private:
    /* template argument Derived = GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> */
public:
    // XP2 declaration 0x2274020
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::MajorStartingUnit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> > {
private:
    /* template argument Derived = GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> */
public:
    // XP2 declaration 0x2276560
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
private:
    /* template argument Derived = GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> */
public:
    // XP2 declaration 0x2276690
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> > {
private:
    /* template argument Derived = GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> */
public:
    // XP2 declaration 0x22762b0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
private:
    /* template argument Derived = GameCore::Definition::UnitReplacedByCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> */
public:
    // XP2 declaration 0x2274b80
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
private:
    /* template argument Derived = GameCore::Definition::UnitReplacesCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> */
public:
    // XP2 declaration 0x2274cb0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> > {
private:
    /* template argument Derived = GameCore::Definition::YieldImprovementChange_RefsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange> */
public:
    // XP2 declaration 0x2277c80
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Improvement_BonusYieldChange> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::YieldResourceChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> > {
private:
    /* template argument Derived = GameCore::Definition::YieldResourceChange_RefsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange> */
public:
    // XP2 declaration 0x2277db0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange> & referencedDefinitions);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> > {
private:
    /* template argument Derived = GameCore::Definition::YieldTerrainChange_RefsPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain_YieldChange> */
public:
    // XP2 declaration 0x2277ee0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & referencedDefinitions);
};
}
#endif // XP2 scaffold

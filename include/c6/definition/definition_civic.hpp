#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CivicBoostCollectionRefPropertyBuilder
namespace GameCore::Definition {
class CivicBoostCollectionRefPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBoostCollectionRefPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> > {
public:
    // XP2 declaration 0x2287d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2287de0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BoostReferenceCollection && boostCollectionRef);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class CivicBuildingCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBuildingCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x22880c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22880d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder
namespace GameCore::Definition {
class CivicDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> > {
public:
    // XP2 declaration 0x22880f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288130
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicEraReferencePropertyBuilder
namespace GameCore::Definition {
class CivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2288410
    static const char * GetPropertySql();
    // XP2 declaration 0x2288420
    static void AssignProperty(GameCore::Definition::Civic * civic, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicGovernmentCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicGovernmentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicGovernmentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> > {
public:
    // XP2 declaration 0x2288440
    static const char * GetPropertySql();
    // XP2 declaration 0x22884d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x22887c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288850
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicMandatoryObsoleteCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicMandatoryObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2288b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2288b50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicObsoleteCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicObsoleteCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2288b70
    static const char * GetPropertySql();
    // XP2 declaration 0x2288b80
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPolicyCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
public:
    // XP2 declaration 0x2288ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288be0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicPrereqCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq> > {
public:
    // XP2 declaration 0x2288ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288f50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicStartingCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic> > {
public:
    // XP2 declaration 0x2289240
    static const char * GetPropertySql();
    // XP2 declaration 0x22892d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class CivicUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x22895c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22895d0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && unitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicCollectionBuilder
namespace GameCore::Definition {
class CivicCollectionBuilder {
public:
    // XP2 declaration 0x21ef520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef530
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

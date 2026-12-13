#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBoostReferencePropertyBuilder
namespace GameCore::Definition {
class BoostBoostReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22842c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284320
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::BoostName * boostReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder
namespace GameCore::Definition {
class BoostBoostingCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284230
    static const char * GetPropertySql();
    // XP2 declaration 0x2284270
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBoostingTechReferencePropertyBuilder
namespace GameCore::Definition {
class BoostBoostingTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284290
    static const char * GetPropertySql();
    // XP2 declaration 0x22842a0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * boostingTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostBuildingReferencePropertyBuilder
namespace GameCore::Definition {
class BoostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284350
    static const char * GetPropertySql();
    // XP2 declaration 0x2284360
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostCivicReferencePropertyBuilder
namespace GameCore::Definition {
class BoostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284380
    static const char * GetPropertySql();
    // XP2 declaration 0x2284390
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * civicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostCollectionBuilder
namespace GameCore::Definition {
class BoostCollectionBuilder {
public:
    // XP2 declaration 0x21ebb60
    static GameCore::Definition::Boost * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ebf90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ebfa0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class BoostDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22843c0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder
namespace GameCore::Definition {
class BoostGovernmentTierReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284440
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class BoostImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284470
    static const char * GetPropertySql();
    // XP2 declaration 0x2284480
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostResourceReferencePropertyBuilder
namespace GameCore::Definition {
class BoostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22844a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844b0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostTechnologyReferencePropertyBuilder
namespace GameCore::Definition {
class BoostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22844d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844e0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostUnit1ReferencePropertyBuilder
namespace GameCore::Definition {
class BoostUnit1ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit1ReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284500
    static const char * GetPropertySql();
    // XP2 declaration 0x2284510
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit1Reference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostUnit2ReferencePropertyBuilder
namespace GameCore::Definition {
class BoostUnit2ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostUnit2ReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284530
    static const char * GetPropertySql();
    // XP2 declaration 0x2284540
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference);
};
}
#endif // XP2 scaffold

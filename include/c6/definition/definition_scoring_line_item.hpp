#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder
namespace GameCore::Definition {
class ScoringLineItemCategoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f20
    static void AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItemCollectionBuilder
namespace GameCore::Definition {
class ScoringLineItemCollectionBuilder {
public:
    // XP2 declaration 0x2217320
    static GameCore::Definition::ScoringLineItem * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217610
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217620
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

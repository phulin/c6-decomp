#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> >
namespace GameCore::Definition {
class CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
private:
    /* template argument Derived = GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder */
    /* template argument CollectionType = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> */
public:
    // XP2 declaration 0x2274fe0
    static void ResolveReferences<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> >(Database::IDatabaseConnection1 * pConnection, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & baseDefinitions, const GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade> & referencedDefinitions);
};
}
#endif // XP2 scaffold

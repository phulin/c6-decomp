#include "GameEffects/ArgumentNumeric.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/TraitCollection.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.inl"
#include "String/BasicT.inl"

#include <cassert>
#include <utility>

// Exercise the native inputs independently while requirement initialization is unavailable.
int main() {
    using namespace GameCore::Definition;
    using GameCore::Utilities::MakeHash;

    TraitCollection traits;
    auto* trait = new Trait;
    trait->SetTraitType("TRAIT_A");
    traits.push_back(trait);
    const auto* found = traits.Find(MakeHash("TRAIT_A"));
    assert(found == trait);
    assert(!traits.Find(MakeHash("TRAIT_B")));

    Civilization civilization;
    Leader leader;
    TraitReferenceCollection references;
    references.push_back(found);
    leader.SetTraitCollection(std::move(references));
    assert(!civilization.GetTraitCollection().Contains(found));
    assert(leader.GetTraitCollection().Contains(found));

    Resource resource;
    resource.SetCollectionIndex(9);
    resource.SetResourceClassType("RESOURCECLASS_BONUS");
    assert(resource.GetResourceClassTypeHash() != MakeHash("RESOURCECLASS_LUXURY"));
    resource.SetResourceClassType("RESOURCECLASS_LUXURY");
    assert(resource.GetResourceClassTypeHash() == MakeHash("RESOURCECLASS_LUXURY"));
    assert(resource.GetCollectionIndex() == 9);

    assert(GameEffects::ArgumentNumeric(2.99609375f).AsInt() == 2);
    assert(GameEffects::ArgumentNumeric(-0.00390625f).AsInt() == -1);
}

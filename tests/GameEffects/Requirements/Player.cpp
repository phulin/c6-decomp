#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCivic.parts/CivicTypesSet.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasTechnology.parts/TechTypesSet.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCivic.parts/CivicTypesHash.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasTechnology.parts/TechTypesHash.hpp"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include <cassert>
#include <utility>

// Multiple prerequisite paths may lead to the same civic or technology.
// Keep an iterator into the first bucket across collisions and table growth.
template<class Set, class Key>
static void CheckPrerequisites() {
    Set seen;
    const Key first = static_cast<Key>(0);
    assert(seen.find(first) == seen.end());
    auto initial = seen.insert(first);
    assert(initial.second);
    for (int i = 1; i <= 600; ++i) {
        auto added = seen.insert(static_cast<Key>(8 * i));
        assert(added.second && *added.first == static_cast<Key>(8 * i));
    }
    assert(seen.find(first) == initial.first);
    for (int i = 0; i <= 600; ++i) {
        const auto key = static_cast<Key>(8 * i);
        auto duplicate = seen.insert(key);
        assert(!duplicate.second && *duplicate.first == key);
        assert(seen.find(key) == duplicate.first);
    }
    assert(seen.find(static_cast<Key>(8192)) == seen.end());
}

int main() {
    CheckPrerequisites<CivicTypesSet, GameCore::CivicTypes>();
    CheckPrerequisites<TechTypesSet, GameCore::TechTypes>();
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

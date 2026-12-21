#include "GameCore/Player/AdditionalPillaging.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"

#include <cassert>

namespace GameCore::Player::Detail {
bool RemoveChopEntry(const ChopFeatureBehavior&, FeatureTypes, bool, YieldTypes);
bool RemovePillageEntry(const AdditionalPillaging&, PlunderTypes, ImprovementTypes, DistrictTypes, int);
}

int main() {
    using namespace GameCore;
    using namespace GameCore::Player::Detail;

    const Player::ChopFeatureBehavior chop{FeatureTypes{2}, true, YieldTypes{3}, 12};
    assert(RemoveChopEntry(chop, FeatureTypes{2}, true, YieldTypes{3}));
    assert(RemoveChopEntry(chop, FeatureTypes{2}, true, YieldTypes{4}));
    assert(RemoveChopEntry(chop, FeatureTypes{2}, false, YieldTypes{3}));
    assert(!RemoveChopEntry(chop, FeatureTypes{2}, false, YieldTypes{4}));
    assert(!RemoveChopEntry(chop, FeatureTypes{1}, true, YieldTypes{3}));

    const Player::AdditionalPillaging pillage{PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{3}, -5};
    assert(RemovePillageEntry(pillage, PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{3}, -5));
    assert(!RemovePillageEntry(pillage, PlunderTypes{0}, ImprovementTypes{2}, DistrictTypes{3}, -5));
    assert(!RemovePillageEntry(pillage, PlunderTypes{1}, ImprovementTypes{0}, DistrictTypes{3}, -5));
    assert(!RemovePillageEntry(pillage, PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{0}, -5));
    assert(!RemovePillageEntry(pillage, PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{3}, 5));
}

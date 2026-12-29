#include "Reconstruction/src/GameCore/Player/GrantRemoval.inl"

#include <cassert>
#include <vector>

namespace {
// Exercise the same removal loops without constructing a host-backed player.
template<class T>
struct Grants {
    std::vector<T> values;
    const std::vector<T>& get() const { return values; }
    std::vector<T>& edit() { return values; }
};
}

int main() {
    using namespace GameCore;
    using namespace GameCore::Player::Detail;

    Grants<Player::ChopFeatureBehavior> chops{{
        {FeatureTypes{2}, true, YieldTypes{3}, 1},
        {FeatureTypes{2}, true, YieldTypes{4}, 2},
        {FeatureTypes{2}, false, YieldTypes{3}, 3},
        {FeatureTypes{2}, false, YieldTypes{4}, 4},
        {FeatureTypes{1}, true, YieldTypes{3}, 5},
    }};
    RemoveChopFeatureBehavior(chops, FeatureTypes{2}, true, YieldTypes{3});
    assert(chops.get().size() == 2);
    assert(chops.get()[0].m_iAmount == 4);
    assert(chops.get()[1].m_iAmount == 5);

    const Player::AdditionalPillaging pillage{PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{3}, -5};
    Grants<Player::AdditionalPillaging> pillages{{
        pillage,
        {PlunderTypes{0}, ImprovementTypes{2}, DistrictTypes{3}, -5},
        {PlunderTypes{1}, ImprovementTypes{0}, DistrictTypes{3}, -5},
        {PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{0}, -5},
        {PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{3}, 5},
        pillage,
    }};
    const auto remove = [&] {
        RemoveAdditionalPillaging(pillages, PlunderTypes{1}, ImprovementTypes{2}, DistrictTypes{3}, -5);
    };
    remove();
    assert(pillages.get().size() == 5);
    assert(pillages.get().front().m_ePlunderType == PlunderTypes{0});
    assert(pillages.get().back().m_iAmount == -5);
    remove();
    assert(pillages.get().size() == 4);
    assert(pillages.get()[0].m_ePlunderType == PlunderTypes{0});
    assert(pillages.get()[1].m_eImprovementType == ImprovementTypes{0});
    assert(pillages.get()[2].m_eDistrictType == DistrictTypes{0});
    assert(pillages.get()[3].m_iAmount == 5);
}

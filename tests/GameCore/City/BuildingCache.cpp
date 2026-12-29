#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include <cassert>
#include <cstring>
#include <new>

namespace {
struct BuildingCache : GameCore::Cache::City::Buildings {
    BuildingCache() : Buildings(nullptr) {}
    using Buildings::m_kValues;
};

struct Selection {
    int draws = 0;
    unsigned short Choose(unsigned short bound, const char* reason) {
        assert(bound == 2);
        assert(std::strcmp(reason, "Choosing random tech type for Trigger Tech Boost quest") == 0);
        ++draws;
        return 1;
    }
};
}

int main() {
    using namespace GameCore;

    // The source owns no allocations until initialized. Its destructor requires a live game.
    alignas(City::Buildings) unsigned char storage[sizeof(City::Buildings)];
    auto* city = new (storage) City::Buildings;
    BuildingCache cache;
    cache.m_kValues.m_aiBuildingLoc.push_back(9);
    cache.m_kValues.m_abPillaged.push_back(true);
    assert(cache.GetNumBuildingsAtLocation(9) == 1);
    cache.Update(city, false, true);
    assert(cache.GetNumBuildingsAtLocation(9) == 0);
    assert(cache.m_kValues.m_aiBuildingLoc.size() == 0);
    assert(cache.m_kValues.m_abPillaged.size() == 0);

    auto& usage = cache.m_kValues.m_aiBuildingLoc;
    usage.push_back_copy(7, 1);
    usage.push_back_copy(0, 32);
    const auto& view = usage;
    assert(view.size() == 33 && view.data() == usage.data());
    assert(view.data()[0] == 7 && view.data()[1] == 0 && view.data()[32] == 0);
    usage.push_back_copy(4, 0);
    assert(usage.size() == 33);

    Utilities::WeightedVector<TechTypes, 1> candidates;
    candidates.push_back(TechTypes(4), 1);
    candidates.push_back(TechTypes(11), 1);
    Selection selection;
    Random::RandomNumberDelegate roll(&selection, &Selection::Choose);
    const auto tech = candidates.RemoveAtRandom(&roll, "Choosing random tech type for Trigger Tech Boost quest");
    assert(tech == TechTypes(11) && selection.draws == 1);
    assert(candidates.size() == 1 && candidates.GetElement(0) == TechTypes(4));
}

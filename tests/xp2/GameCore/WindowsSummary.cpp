#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include <cassert>
#include <cstring>

using Repository = GameCore::Shared::GameSummaryRepository;

// Infer the private collection enum from the public overload.
template<class Collection>
static uint AddSeries(Repository& repo, uint (Repository::*add)(
        std::string, std::string, std::string, bool, Collection), bool delta) {
    return (repo.*add)(delta ? "delta" : "total", "label", "description", delta,
                       static_cast<Collection>(delta ? 2 : 1));
}

int main() {
    Repository repo;
    assert(repo.GetDataSetCount() == 0);
    assert(!repo.GetDataSetDisplayName(0));
    assert(!repo.GetDataSetDisplayDescription(0));
    assert(!repo.GetDataSetVisible(0));
    assert(repo.CoalesceDataSet(0, 0, 5).empty());
    for (int delta = 0; delta <= 1; ++delta) {
        const auto id = AddSeries(repo, &Repository::AddDataSet, delta != 0);
        assert(id == static_cast<uint>(delta));
        assert(!std::strcmp(repo.GetDataSetDisplayName(id), "label"));
        assert(!std::strcmp(repo.GetDataSetDisplayDescription(id), "description"));
        assert(repo.GetDataSetVisible(id) == (delta != 0));
        assert(repo.SetDataSetValue(id, 1, 2, GameCore::FixedPoint(5)));
        assert(repo.SetDataSetValue(id, 2, 3, GameCore::FixedPoint(8)));
        assert(repo.SetDataSetValue(id, 1, 4, GameCore::FixedPoint(-2)));
        const auto values = repo.CoalesceDataSet(id, 1, 6);
        // Each update emits its own sample and starts the next interval.
        assert(values.size() == 13);
        int turns[3][6] = {};
        for (const auto& row : values) {
            auto player = std::get<0>(row);
            auto turn = std::get<1>(row);
            assert(player > 0 && player <= 2 && turn >= 1 && turn < 6);
            const int expected = player == 2 ? (turn < 3 ? 0 : 8)
                : (turn < 2 ? 0 : turn < 4 ? 5 : delta ? 3 : -2);
            assert(std::get<2>(row).AsFloat() == expected);
            ++turns[player][turn];
        }
        assert(turns[1][2] == 2 && turns[1][4] == 2 && turns[2][3] == 2);
        assert(repo.GetDataSetValues(id).size() == 3);
    }
}

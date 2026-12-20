#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

// Linux XP2 RVA 0x2d48310
GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector generalized_assignment(uint N, uint M, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::SetupFunction setup, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::ProfitFunction profit, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::LookupFunction weight, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::CapacityFunction capacity, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::AssignFunction assign, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::KnapsackFunction singleKnapsack, uint maxPasses) {
    IntVector result(N, -1), profits(N, 0), weights(N, 0), capacities(M, 0);
    setup(result);
    for (unsigned j = 0; j < M; ++j) capacities[j] = int(capacity(j));
    bool changed = true;
    for (unsigned pass = 0; pass < maxPasses && changed; ++pass) {
        changed = false;
        for (unsigned j = 0; j < M; ++j) {
            for (unsigned i = 0; i < N; ++i) {
                const auto old = result[i];
                if (old == -1 || old == int(j)) {
                    profits[i] = int(profit(i, j, -1));
                } else {
                    const auto proposed = profit(i, j, old);
                    profits[i] = int(proposed - profit(i, old, -1));
                }
                weights[i] = int(weight(i, j));
            }
            const auto selected = singleKnapsack(weights, profits, capacities[j]);
            if (selected.size() != result.size()) return result;
            for (unsigned i = 0; i < selected.size(); ++i) {
                if (!selected[i] || result[i] == int(j)) continue;
                const int displaced = assign(i, int(j), result[i], selected[i]);
                result[i] = int(j);
                changed = true;
                if (displaced >= 0) result[displaced] = -1;
            }
        }
    }
    return result;
}

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

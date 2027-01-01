#include "Civ6/Src/GameCore/Shared/MathAlgorithm_GeneralizedAssignmentProblem.h"

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

// Linux XP2 RVA 0x2d48310
GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector generalized_assignment(uint N, uint M, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::SetupFunction setup, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::ProfitFunction profit, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::LookupFunction weight, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::CapacityFunction capacity, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::AssignFunction assign, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::KnapsackFunction singleKnapsack, uint maxPasses) {
    IntVector result;
    result.assign(N, -1);
    IntVector profits;
    profits.assign(N, 0);
    IntVector weights;
    weights.assign(N, 0);
    IntVector capacities;
    capacities.assign(M, 0);
    setup(result);
    for (unsigned j = 0; j < M; ++j) capacities[j] = int(capacity(j));
    bool hasMadeAssignment = true;
    for (unsigned pass = 0; pass < maxPasses; ++pass) {
        if (hasMadeAssignment) {
            hasMadeAssignment = false;
            for (unsigned j = 0; j < M; ++j) {
                for (unsigned i0 = 0; i0 < N; ++i0) {
                    if (result[i0] == -1 || result[i0] == int(j)) {
                        profits[i0] = int(profit(i0, j, -1));
                    } else {
                        profits[i0] = int(profit(i0, j, result[i0]) - profit(i0, result[i0], -1));
                    }
                    weights[i0] = int(weight(i0, j));
                }
                IntVector S = singleKnapsack(weights, profits, capacities[j]);
                if (S.size() != result.size()) return result;
                for (unsigned i1 = 0; i1 < S.size(); ++i1) {
                    if (S[i1] && result[i1] != int(j)) {
                        const int displaced = assign(i1, int(j), result[i1], S[i1]);
                        result[i1] = int(j);
                        hasMadeAssignment = true;
                        if (displaced >= 0) result[displaced] = -1;
                    }
                }
            }
        }
    }
    return result;
}

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

#pragma once

#include <algorithm>
#include <EASTL/iterator.h>
#include <EASTL/vector.h>

namespace GameCore::BOUNDEDKNAPSACK_ALGORITHM {

// Linux XP2 RVA 0x2057990
// Linux XP2 RVA 0x20677f0
// Linux XP2 RVA 0x2067b30
// Linux XP2 RVA 0x2176dd0
// Linux XP2 RVA 0x286ff40
template<class ForwardIterator, class Compare, class Weight>
ForwardIterator bounded_knapsack(ForwardIterator first, ForwardIterator last, unsigned int allowedWeight,
                                  Compare compare, Weight weight) {
    if (!allowedWeight) return first;
    const auto numSetElements = eastl::distance(first, last);
    ForwardIterator firstCopy = first;

    using Value = typename eastl::iterator_traits<ForwardIterator>::value_type;
    struct KnapsackTracker {
        Value Score;
        ForwardIterator Object;
        KnapsackTracker* LastScore;
    };
    using ScoreTracker = eastl::vector<eastl::vector<KnapsackTracker>>;
    ScoreTracker runningScores(numSetElements + 1);
    for (auto& curScore : runningScores) curScore.resize(allowedWeight + 1);

    auto previousRowRunningScores = runningScores.begin();
    auto currentRowRunningScores = previousRowRunningScores + 1;
    auto invalidTracking = runningScores.back().end();
    for (auto& curScore : *previousRowRunningScores) {
        curScore.Object = last;
        curScore.LastScore = invalidTracking;
    }

    for (; first != last; ++first, ++currentRowRunningScores, ++previousRowRunningScores) {
        auto& previous = *previousRowRunningScores;
        auto& current = *currentRowRunningScores;
        for (unsigned int j = 0; j <= allowedWeight; ++j) {
            if (j >= weight(*first)) {
                Value newScore = previous[j - weight(*first)].Score + *first;
                if (compare(newScore, previous[j].Score)) {
                    current[j].Score = newScore;
                    current[j].Object = first;
                    current[j].LastScore = previous.begin() + (j - weight(*first));
                } else {
                    current[j].Score = previous[j].Score;
                    current[j].Object = last;
                    current[j].LastScore = previous.begin() + j;
                }
            } else {
                current[j].Score = previous[j].Score;
                current[j].Object = last;
                current[j].LastScore = previous.begin() + j;
            }
        }
    }

    using SimpleScoreRow = eastl::vector<Value>;
    SimpleScoreRow finalScores;
    finalScores.reserve(numSetElements);
    // Walk the selected path backwards before overwriting the input.
    for (auto bestSet = invalidTracking - 1; bestSet != invalidTracking; bestSet = bestSet->LastScore) {
        if (bestSet->Object != last) finalScores.push_back(*bestSet->Object);
    }
    return std::copy(finalScores.begin(), finalScores.end(), firstCopy);
}

// Linux XP2 RVA 0x286fd10
template<class ForwardIterator, class Compare>
ForwardIterator bounded_knapsack(ForwardIterator first, ForwardIterator last, unsigned int allowedWeight,
                                  Compare compare) {
    using Value = typename eastl::iterator_traits<ForwardIterator>::value_type;
    return bounded_knapsack(first, last, allowedWeight, compare, [](const Value&) { return 1u; });
}

} // namespace GameCore::BOUNDEDKNAPSACK_ALGORITHM

#include <algorithm>
#include "GameCore/GameSummary/DataSet.hpp"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a266a0
DataSet::~DataSet() = default;

// Linux XP2 RVA 0x2a2ad80
DataSet::DataSet(const GameCore::GameSummary::DataSet &) = default;

// Linux XP2 RVA 0x2d354d0
void DataSet::SetValue(int x, int y) {
    auto it = std::ranges::lower_bound(Values, x, {}, &std::pair<int, int>::first);
    if (it != Values.end() && it->first == x) it->second = y;
    else Values.emplace(it, x, y);
}

// Linux XP2 RVA 0x2d35650
bool DataSet::GetValue(int x, int & y) const {
    auto it = std::ranges::lower_bound(Values, x, {}, &std::pair<int, int>::first);
    if (it == Values.end() || it->first != x) return false;
    y = it->second;
    return true;
}

// Linux XP2 RVA 0x2d356f0
int DataSet::AdjustValue(int x, int y_delta) {
    auto it = std::ranges::lower_bound(Values, x, {}, &std::pair<int, int>::first);
    if (it != Values.end() && it->first == x)
        return it->second = int(unsigned(it->second) + unsigned(y_delta));
    Values.emplace(it, x, y_delta);
    return y_delta;
}

// Linux XP2 RVA 0x2d373d0
DataSet::DataSet() = default;

// Linux XP2 RVA 0x2d38c40
GameCore::GameSummary::DataSet & DataSet::operator=(GameCore::GameSummary::DataSet &&) = default;

} // namespace GameCore::GameSummary

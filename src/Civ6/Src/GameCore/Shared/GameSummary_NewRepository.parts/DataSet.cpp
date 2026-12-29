#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "au/GameCore/GameSummary/DataSet.cpp.h"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d354d0
void DataSet::SetValue(int x, int y) {
    auto it = ASL::StdLib::Lower_bound::lower_bound(Values.begin(), Values.end(), x,
        [](const std::pair<int, int>& value, int key) { return value.first < key; });
    if (it != Values.end() && it->first == x) it->second = y;
    else Values.emplace(it, x, y);
}

// Linux XP2 RVA 0x2d35650
bool DataSet::GetValue(int x, int& y) const {
    auto it = ASL::StdLib::Lower_bound::lower_bound(Values.begin(), Values.end(), x,
        [](const std::pair<int, int>& value, int key) { return value.first < key; });
    if (it == Values.end() || it->first != x) return false;
    y = it->second;
    return true;
}

// Linux XP2 RVA 0x2d356f0
int DataSet::AdjustValue(int x, int y_delta) {
    auto it = ASL::StdLib::Lower_bound::lower_bound(Values.begin(), Values.end(), x,
        [](const std::pair<int, int>& value, int key) { return value.first < key; });
    if (it != Values.end() && it->first == x) {
        it->second = int(unsigned(y_delta) + unsigned(it->second));
        return it->second;
    }
    Values.emplace(it, x, y_delta);
    return y_delta;
}

} // namespace GameCore::GameSummary

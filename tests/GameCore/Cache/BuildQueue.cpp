#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include <cassert>

namespace {
struct Queue : GameCore::Cache::City::BuildQueue {
    Queue() : BuildQueue(nullptr) {}
    using BuildQueue::m_kValues;
};

template<class Values, class Copy>
void check(Queue& queue, Values& values, Copy copy) {
    int out[] = {-1, -1, -1};
    (queue.*copy)(out, 3);
    assert(out[0] == -1);

    values.push_back(23);
    values.push_back(42);
    (queue.*copy)(nullptr, 2);
    (queue.*copy)(out, 0);
    assert(out[0] == -1);
    (queue.*copy)(out, 1);
    assert(out[0] == 23 && out[1] == -1);
    (queue.*copy)(out, 3);
    assert(out[0] == 23 && out[1] == 42 && out[2] == -1);
    values.clear();
}
}

int main() {
    Queue queue;
    auto& data = queue.m_kValues;
    check(queue, data.m_aiUnitProgress, &Queue::GetUnitsProgress);
    check(queue, data.m_aiBuildingProgress, &Queue::GetBuildingsProgress);
    check(queue, data.m_aiDistrictProgress, &Queue::GetDistrictsProgress);
    check(queue, data.m_aiProjectProgress, &Queue::GetProjectsProgress);
    check(queue, data.m_aiUnitCost, &Queue::GetUnitsCost);
    check(queue, data.m_aiBuildingCost, &Queue::GetBuildingsCost);
    check(queue, data.m_aiDistrictCost, &Queue::GetDistrictsCost);
    check(queue, data.m_aiProjectCost, &Queue::GetProjectsCost);
}

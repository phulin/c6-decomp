#pragma once
#include "GameCore/GameSummary/Repository.hpp"
#include "GameCore/GameSummary/Repository.inl"
namespace GameCore::GameSummary {
inline GameCore::GameSummary::Object * Repository::FindObject(int objectId) {
    const auto object = std::find_if(m_Objects.begin(), m_Objects.end(),
        [&objectId](const Object & value) { return value.Id == objectId; });
    return object == m_Objects.end() ? nullptr : &*object;
}
}
namespace GameCore::GameSummary {
inline bool Repository::GetDataSetValue(int lookupId, int x, int & y) {
    auto* set = GetDataSet(lookupId);
    return set && set->GetValue(x, y);
}
}
namespace GameCore::GameSummary {
inline bool Repository::SetDataSetValue(int lookupId, int x, int y) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    set->SetValue(x, y);
    return true;
}
}
namespace GameCore::GameSummary {
inline bool Repository::AdjustDataSetValue(int lookupId, int x, int y_delta) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    set->AdjustValue(x, y_delta);
    return true;
}
}
namespace GameCore::GameSummary {
inline bool Repository::AdjustDataSetValue(int lookupId, int x, int y_delta, int & y) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    y = set->AdjustValue(x, y_delta);
    return true;
}
}

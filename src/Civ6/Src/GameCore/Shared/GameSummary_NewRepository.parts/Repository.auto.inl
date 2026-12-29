#pragma once
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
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
namespace GameCore::GameSummary {
inline bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}
}
namespace GameCore::GameSummary {
inline bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}
}
namespace GameCore::GameSummary {
inline bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}
}
namespace GameCore::GameSummary {
inline bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}
}
namespace GameCore::GameSummary {
inline void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}
}
namespace GameCore::GameSummary {
inline void Repository::SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}
}
namespace GameCore::GameSummary {
inline void Repository::SetDataPoint(const char * szDataPoint, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}
}
namespace GameCore::GameSummary {
inline void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}
}
namespace GameCore::GameSummary {
inline void Repository::SetDataPoint(const char * szDataPoint, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueNumeric = value;
}
}
namespace GameCore::GameSummary {
inline void Repository::SetDataPoint(const char * szDataPoint, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}
}
namespace GameCore::GameSummary {
inline bool Repository::SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}
}
namespace GameCore::GameSummary {
inline bool Repository::SetDataSetValue(const char * szDataSet, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}
}

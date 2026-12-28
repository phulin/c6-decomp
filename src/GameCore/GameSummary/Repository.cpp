#include "GameCore/GameSummary/Repository.inl"
#include "GameCore/GameSummary/InternedString.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "au/GameCore/GameSummary/Repository.cpp.h"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d357a0
Repository::Repository()
    : m_LastObjectId(0) {}

// Linux XP2 RVA 0x2d35970
GameCore::GameSummary::InternedString Repository::PoolString(const char * szString) {
    const char * pooledString = nullptr;
    if (szString && *szString)
        pooledString = m_InternalStrings.emplace(szString).first->c_str();
    return InternedString(pooledString);
}

// Linux XP2 RVA 0x2d359e0
int Repository::CreateObject(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData, const char * szIcon) {
    ++m_LastObjectId;
    Object object;
    object.Id = int(m_LastObjectId);
    object.OwnerPlayer = eOwnerPlayer;
    object.Type = PoolString(szType);
    object.Name = PoolString(szName);
    object.ComponentId = componentId;
    object.PlotIndex = plotIndex;
    object.ExtraData = PoolString(szExtraData);
    object.Icon = PoolString(szIcon);
    m_Objects.push_back(std::move(object));
    return int(m_LastObjectId);
}



// Linux XP2 RVA 0x2d35da0
GameCore::GameSummary::DataPoint * Repository::GetDataPoint(int lookupId) {
    if (lookupId < 0) return nullptr;
    const auto index = static_cast<std::size_t>(lookupId);
    if (index < m_DataPoints.size()) {
        auto& slot = m_DataPoints[index];
        if (slot.IsValid()) return &slot.Get();
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d36440
GameCore::GameSummary::DataSet * Repository::GetDataSet(int lookupId) {
    if (lookupId < 0) return nullptr;
    const auto index = static_cast<std::size_t>(lookupId);
    if (index < m_DataSets.size()) {
        auto& slot = m_DataSets[index];
        if (slot.IsValid()) return &slot.Get();
        return nullptr;
    }
    return nullptr;
}









} // namespace GameCore::GameSummary

// Linux XP2 RVA 0x2d35810
const std::deque<GameCore::GameSummary::RulesetType, std::allocator<GameCore::GameSummary::RulesetType> > & GameCore::GameSummary::Repository::GetRulesetTypes() const { return m_RulesetTypes; }

// Linux XP2 RVA 0x2d359d0
const std::deque<GameCore::GameSummary::Object, std::allocator<GameCore::GameSummary::Object> > & GameCore::GameSummary::Repository::GetObjects() const { return m_Objects; }

// Linux XP2 RVA 0x2d35d90
const std::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > & GameCore::GameSummary::Repository::GetDataPoints() const { return m_DataPoints; }

// Linux XP2 RVA 0x2d36430
const std::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > & GameCore::GameSummary::Repository::GetDataSets() const { return m_DataSets; }

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d36860
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d368c0
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36950
bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36830
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36980
bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36370
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d36300
void Repository::SetDataPoint(const char * szDataPoint, int objectId, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, nullptr);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d363d0
void Repository::SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d36320
void Repository::SetDataPoint(const char * szDataPoint, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d363a0
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d36350
void Repository::SetDataPoint(const char * szDataPoint, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36400
void Repository::SetDataPoint(const char * szDataPoint, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d362e0
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36890
bool Repository::SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

// Linux XP2 RVA 0x2d36800
bool Repository::SetDataSetValue(const char * szDataSet, int objectId, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

// Linux XP2 RVA 0x2d36920
bool Repository::SetDataSetValue(const char * szDataSet, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

} // namespace GameCore::GameSummary

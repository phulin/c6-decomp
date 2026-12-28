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

// Linux XP2 RVA 0x2d35cf0
GameCore::GameSummary::Object * Repository::FindObject(int objectId) {
    const auto object = std::find_if(m_Objects.begin(), m_Objects.end(),
        [&objectId](const Object & value) { return value.Id == objectId; });
    return object == m_Objects.end() ? nullptr : &*object;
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

// Linux XP2 RVA 0x2d36740
bool Repository::GetDataSetValue(int lookupId, int x, int & y) {
    auto* set = GetDataSet(lookupId);
    return set && set->GetValue(x, y);
}

// Linux XP2 RVA 0x2d36770
bool Repository::SetDataSetValue(int lookupId, int x, int y) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    set->SetValue(x, y);
    return true;
}

// Linux XP2 RVA 0x2d367a0
bool Repository::AdjustDataSetValue(int lookupId, int x, int y_delta) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    set->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d367d0
bool Repository::AdjustDataSetValue(int lookupId, int x, int y_delta, int & y) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    y = set->AdjustValue(x, y_delta);
    return true;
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

#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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

// Linux XP2 RVA 0x2d36830
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36300
void Repository::SetDataPoint(const char * szDataPoint, int objectId, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, nullptr);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d362e0
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36800
bool Repository::SetDataSetValue(const char * szDataSet, int objectId, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

} // namespace GameCore::GameSummary

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"

namespace GameCore::GameSummary {

void Repository::AddRulesetType(const char* type, const char* kind, const char* name, const char* icon) {
    if (!type || !kind || !name) return;
    for (auto& item : m_RulesetTypes) {
        if (item.Type.matches(type)) {
            item.Kind = PoolString(kind);
            item.Name = PoolString(name);
            item.Icon = PoolString(icon);
            return;
        }
    }
    RulesetType item;
    item.Type = PoolString(type);
    item.Kind = PoolString(kind);
    item.Name = PoolString(name);
    item.Icon = PoolString(icon);
    m_RulesetTypes.push_back(item);
}

int Repository::FindObjectId(const char* type, PlayerTypes owner, const char*,
                             Player::ComponentID component, int plot, const char* extra) {
    for (const auto& object : m_Objects) {
        if (object.OwnerPlayer == owner && object.ComponentId == component && object.PlotIndex == plot &&
            object.Type.matches(type) && object.ExtraData.matches(extra))
            return object.Id;
    }
    return Object::InvalidId;
}

int Repository::FindFirstObjectId(const char* type, PlayerTypes owner,
                                  Player::ComponentID component, const char* extra) {
    for (const auto& object : m_Objects) {
        if (object.OwnerPlayer == owner && object.ComponentId == component &&
            object.Type.matches(type) && object.ExtraData.matches(extra))
            return object.Id;
    }
    return Object::InvalidId;
}

Optional<std::pair<int, DataPoint*>> Repository::FindDataPoint(const char* name, int objectId) {
    for (int i = 0; i < static_cast<int>(m_DataPoints.size()); ++i) {
        auto* point = GetDataPoint(i);
        if (point && point->ObjectId == objectId && point->Id.matches(name))
            return std::make_pair(i, point);
    }
    return nullptr;
}

Optional<std::pair<int, DataPoint*>> Repository::FindDataPoint(const char* name, int objectId, const char* type) {
    for (int i = 0; i < static_cast<int>(m_DataPoints.size()); ++i) {
        auto* point = GetDataPoint(i);
        if (point && point->ObjectId == objectId && point->Id.matches(name) && point->ValueType.matches(type))
            return std::make_pair(i, point);
    }
    return nullptr;
}

Optional<std::pair<int, DataSet*>> Repository::FindDataSet(const char* name, int objectId, const char* type) {
    for (int i = 0; i < static_cast<int>(m_DataSets.size()); ++i) {
        auto* data = GetDataSet(i);
        if (data && data->ObjectId == objectId && data->Id.matches(name) && data->Type.matches(type))
            return std::make_pair(i, data);
    }
    return nullptr;
}

std::pair<int, DataPoint*> Repository::GetOrCreateDataPoint(const char* name, int objectId) {
    auto match = FindDataPoint(name, objectId);
    if (match.IsValid()) return match.Get();
    DataPoint point;
    point.Id = PoolString(name);
    point.ObjectId = objectId;
    point.ValueObjectId = 0;
    const auto index = static_cast<int>(m_DataPoints.size());
    m_DataPoints.emplace_back(point);
    return std::make_pair(index, &m_DataPoints.back().Get());
}

std::pair<int, DataPoint*> Repository::GetOrCreateDataPoint(const char* name, int objectId, const char* type) {
    auto match = FindDataPoint(name, objectId, type);
    if (match.IsValid()) return match.Get();
    DataPoint point;
    point.Id = PoolString(name);
    point.ObjectId = objectId;
    point.ValueObjectId = 0;
    point.ValueType = PoolString(type);
    const auto index = static_cast<int>(m_DataPoints.size());
    m_DataPoints.emplace_back(point);
    return std::make_pair(index, &m_DataPoints.back().Get());
}

std::pair<int, DataSet*> Repository::GetOrCreateDataSet(const char* name, int objectId, const char* type) {
    auto match = FindDataSet(name, objectId, type);
    if (match.IsValid()) return match.Get();
    DataSet data;
    data.Id = PoolString(name);
    data.ObjectId = objectId;
    data.Type = PoolString(type);
    const auto index = static_cast<int>(m_DataSets.size());
    m_DataSets.emplace_back(data);
    return std::make_pair(index, &m_DataSets.back().Get());
}

} // namespace GameCore::GameSummary
#endif

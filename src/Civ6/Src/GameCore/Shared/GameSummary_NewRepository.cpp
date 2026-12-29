#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include <string>
#include <utility>
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

static const uint32_t GameSummaryNewRepository_CurrentVersion = 0;

static const char* const Repository_Guard = "GAME_SUMMARY";

namespace Serialization {

// Linux XP2 RVA 0x2d34940
OStream & operator<<(OStream & saveTo, const GameCore::GameSummary::Repository & readFrom) {
    std::string scratch_value;
    // Linux XP2 RVA 0x2d34e60
    auto WritePooledString = [&](const GameCore::GameSummary::InternedString & value) {
        scratch_value.clear();
        if (!value.empty()) {
            const char * pooledString = value.c_str();
            scratch_value.assign(pooledString);
        }
        saveTo << scratch_value;
    };
    std::string guard(Repository_Guard);
    saveTo << guard;
    saveTo << GameSummaryNewRepository_CurrentVersion;
    saveTo << readFrom.m_LastObjectId;
    saveTo << static_cast<uint32_t>(readFrom.m_RulesetTypes.size());
    for (const auto & rs : readFrom.m_RulesetTypes) {
        WritePooledString(rs.Type);
        WritePooledString(rs.Kind);
        WritePooledString(rs.Name);
        WritePooledString(rs.Icon);
    }
    saveTo << static_cast<uint32_t>(readFrom.m_Objects.size());
    for (const auto & o : readFrom.m_Objects) {
        saveTo << o.Id;
        saveTo << o.OwnerPlayer;
        WritePooledString(o.Type);
        WritePooledString(o.Name);
        saveTo << o.ComponentId;
        saveTo << o.PlotIndex;
        WritePooledString(o.ExtraData);
        WritePooledString(o.Icon);
    }
    uint32_t dataPointCount = 0;
    for (const auto & o : readFrom.m_DataPoints) {
        if (o.IsValid()) ++dataPointCount;
    }
    saveTo << dataPointCount;
    for (const auto & o : readFrom.m_DataPoints) {
        if (o.IsValid()) {
            const auto & dp = o.Get();
            WritePooledString(dp.Id);
            saveTo << dp.ObjectId;
            saveTo << dp.ValueObjectId;
            saveTo << dp.ValueNumeric.IsValid();
            saveTo << (dp.ValueNumeric.IsValid() ? dp.ValueNumeric.Get() : 0);
            WritePooledString(dp.ValueString);
            WritePooledString(dp.ValueType);
        }
    }
    uint32_t dataSetCount = 0;
    for (const auto & o : readFrom.m_DataSets) {
        if (o.IsValid()) ++dataSetCount;
    }
    saveTo << dataSetCount;
    for (const auto & o : readFrom.m_DataSets) {
        if (o.IsValid()) {
            const auto & ds = o.Get();
            WritePooledString(ds.Id);
            saveTo << ds.ObjectId;
            WritePooledString(ds.Type);
            saveTo << static_cast<uint32_t>(ds.Values.size());
            for (const auto & v : ds.Values) {
                saveTo << v.first;
                saveTo << v.second;
            }
        }
    }
    saveTo << guard;
    return saveTo;
}

// Linux XP2 RVA 0x2d34ee0
IStream & operator>>(IStream & loadFrom, GameCore::GameSummary::Repository & writeTo) {
    const std::string guard(Repository_Guard);
    std::string startGuardValue;
    loadFrom >> startGuardValue;
    std::string scratch_value;
    // Linux XP2 RVA 0x2d35450
    auto ReadPooledString = [&scratch_value, &loadFrom, &writeTo](GameCore::GameSummary::InternedString & value) {
        scratch_value.clear();
        loadFrom >> scratch_value;
        value = writeTo.PoolString(scratch_value.c_str());
    };
    uint iVersion;
    loadFrom >> iVersion;
    loadFrom >> writeTo.m_LastObjectId;
    uint32_t rulesetTypeCount = 0;
    loadFrom >> rulesetTypeCount;
    for (uint32_t i = 0; i < rulesetTypeCount; ++i) {
        std::string type;
        GameCore::GameSummary::RulesetType r;
        ReadPooledString(r.Type);
        ReadPooledString(r.Kind);
        ReadPooledString(r.Name);
        ReadPooledString(r.Icon);
        writeTo.m_RulesetTypes.push_back(std::move(r));
    }
    uint32_t objectCount = 0;
    loadFrom >> objectCount;
    for (uint32_t i = 0; i < objectCount; ++i) {
        GameCore::GameSummary::Object o;
        loadFrom >> o.Id;
        loadFrom >> o.OwnerPlayer;
        ReadPooledString(o.Type);
        ReadPooledString(o.Name);
        loadFrom >> o.ComponentId;
        loadFrom >> o.PlotIndex;
        ReadPooledString(o.ExtraData);
        ReadPooledString(o.Icon);
        writeTo.m_Objects.push_back(std::move(o));
    }
    uint32_t dataPointCount = 0;
    loadFrom >> dataPointCount;
    for (uint32_t i = 0; i < dataPointCount; ++i) {
        bool numericValid = false;
        int numericValue = 0;
        GameCore::GameSummary::DataPoint dp;
        ReadPooledString(dp.Id);
        loadFrom >> dp.ObjectId;
        loadFrom >> dp.ValueObjectId;
        loadFrom >> numericValid;
        loadFrom >> numericValue;
        ReadPooledString(dp.ValueString);
        ReadPooledString(dp.ValueType);
        if (numericValid) dp.ValueNumeric.Assign(numericValue);
        writeTo.m_DataPoints.push_back(dp);
    }
    uint32_t dataSetCount = 0;
    loadFrom >> dataSetCount;
    for (uint32_t i = 0; i < dataSetCount; ++i) {
        GameCore::GameSummary::DataSet ds;
        ReadPooledString(ds.Id);
        loadFrom >> ds.ObjectId;
        ReadPooledString(ds.Type);
        uint32_t valueCount = 0;
        loadFrom >> valueCount;
        for (uint32_t j = 0; j < valueCount; ++j) {
            int x = 0;
            int y = 0;
            loadFrom >> x;
            loadFrom >> y;
            ds.SetValue(x, y);
        }
        writeTo.m_DataSets.push_back(ds);
    }
    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization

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

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d355f0
int DataPoint::AdjustValue(int v) {
    if (ValueNumeric) {
        const int &numericValue = ValueNumeric.Get();
        const int adjustedValue = int(unsigned(numericValue) + unsigned(v));
        ValueNumeric.Assign(adjustedValue);
    } else {
        ValueNumeric.Assign(v);
    }
    return ValueNumeric.Get();
}

} // namespace GameCore::GameSummary

namespace Platform {
int strcmp(const char * szLeft, const char * szRight);
}

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d35590
const char * InternedString::c_str() const { return m_szString; }

// Linux XP2 RVA 0x2d355a0
bool InternedString::empty() const { return !m_szString; }

// Linux XP2 RVA 0x2d355b0
bool InternedString::matches(const char * szOther) const {
    if (szOther) {
        const bool otherIsEmpty = *szOther == '\0';
        const bool thisIsEmpty = !m_szString;
        if (otherIsEmpty) return thisIsEmpty;
        if (thisIsEmpty) return false;
        return Platform::strcmp(m_szString, szOther) == 0;
    }
    return !m_szString;
}

// Linux XP2 RVA 0x2d35cf0
GameCore::GameSummary::Object * Repository::FindObject(int objectId) {
    const auto object = std::find_if(m_Objects.begin(), m_Objects.end(),
        [&objectId](const Object & value) { return value.Id == objectId; });
    return object == m_Objects.end() ? nullptr : &*object;
}

// Linux XP2 RVA 0x2d36740
bool Repository::GetDataSetValue(int lookupId, int x, int & y) {
    auto* set = GetDataSet(lookupId);
    return set && set->GetValue(x, y);
}

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary {

InternedString::InternedString()
    : m_szString(nullptr) {}

InternedString::InternedString(const char * szString)
    : m_szString(nullptr) {
    if (szString && *szString) m_szString = szString;
}

bool Repository::SetDataSetValue(int lookupId, int x, int y) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    set->SetValue(x, y);
    return true;
}

bool Repository::AdjustDataSetValue(int lookupId, int x, int y_delta) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    set->AdjustValue(x, y_delta);
    return true;
}

bool Repository::AdjustDataSetValue(int lookupId, int x, int y_delta, int & y) {
    auto* set = GetDataSet(lookupId);
    if (!set) return false;
    y = set->AdjustValue(x, y_delta);
    return true;
}

bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

void Repository::SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

void Repository::SetDataPoint(const char * szDataPoint, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}

void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

void Repository::SetDataPoint(const char * szDataPoint, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueNumeric = value;
}

void Repository::SetDataPoint(const char * szDataPoint, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

bool Repository::SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

bool Repository::SetDataSetValue(const char * szDataSet, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

} // namespace GameCore::GameSummary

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
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include <cstring>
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

// Linux XP2 RVA 0x2d35560
InternedString::InternedString()
    : m_szString(nullptr) {}

// Linux XP2 RVA 0x2d35570
InternedString::InternedString(const char * szString)
    : m_szString(nullptr) {
    if (szString && std::strlen(szString) != 0) m_szString = szString;
}

// Linux XP2 RVA 0x2d35590
const char * InternedString::c_str() const { return m_szString; }

// Linux XP2 RVA 0x2d355a0
bool InternedString::empty() const { return !m_szString; }

// Linux XP2 RVA 0x2d355b0
bool InternedString::matches(const char * szOther) const {
    const char* other = szOther && std::strlen(szOther) ? szOther : nullptr;
    if (!m_szString) return !other;
    // Keeping the empty-string case in a local preserves Clang 6's branch order.
    bool emptyMatch = false;
    return other ? Platform::strcmp(m_szString, other) == 0 : emptyMatch;
}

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

// Linux XP2 RVA 0x2d35650
bool DataSet::GetValue(int x, int& y) const {
    auto it = ASL::StdLib::Lower_bound::lower_bound(Values.begin(), Values.end(), x,
        [](const std::pair<int, int>& value, int key) { return value.first < key; });
    if (it == Values.end() || it->first != x) return false;
    y = it->second;
    return true;
}

// Linux XP2 RVA 0x2d354d0
void DataSet::SetValue(int x, int y) {
    auto it = ASL::StdLib::Lower_bound::lower_bound(Values.begin(), Values.end(), x,
        [](const std::pair<int, int>& value, int key) { return value.first < key; });
    if (it != Values.end() && it->first == x) it->second = y;
    else Values.emplace(it, x, y);
}

// Linux XP2 RVA 0x2d356f0
int DataSet::AdjustValue(int x, int y_delta) {
    auto it = ASL::StdLib::Lower_bound::lower_bound(Values.begin(), Values.end(), x,
        [](const std::pair<int, int>& value, int key) { return value.first < key; });
    if (it != Values.end() && it->first == x) {
        it->second += static_cast<unsigned>(y_delta);
        return it->second;
    }
    Values.emplace(it, x, y_delta);
    return y_delta;
}

// Linux XP2 RVA 0x2d357a0
Repository::Repository()
    : m_LastObjectId(0) {}

// Linux XP2 RVA 0x2d35810
const std::deque<RulesetType>& Repository::GetRulesetTypes() const { return m_RulesetTypes; }

// Linux XP2 RVA 0x2d35820
void Repository::AddRulesetType(const char* type, const char* kind, const char* name, const char* icon) {
    if (!type || !kind || !name) return;
    auto it = ASL::StdLib::Lower_bound::lower_bound(m_RulesetTypes.begin(), m_RulesetTypes.end(), type,
        [](const RulesetType& item, const char* key) {
            return Platform::strcmp(item.Type.c_str(), key) < 0;
        });
    if (it != m_RulesetTypes.end() && it->Type.matches(type)) {
        it->Kind = PoolString(kind);
        it->Name = PoolString(name);
        it->Icon = PoolString(icon);
        return;
    }
    RulesetType item;
    item.Type = PoolString(type);
    item.Kind = PoolString(kind);
    item.Name = PoolString(name);
    item.Icon = PoolString(icon);
    m_RulesetTypes.emplace(it, std::move(item));
}

// Linux XP2 RVA 0x2d359d0
const std::deque<Object>& Repository::GetObjects() const { return m_Objects; }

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

// Linux XP2 RVA 0x2d35a90
int Repository::FindObjectId(const char* type, PlayerTypes owner, const char*,
                             Player::ComponentID component, int plot, const char* extra) {
    auto it = std::find_if(m_Objects.begin(), m_Objects.end(), [&](const Object& object) {
        return object.OwnerPlayer == owner && object.ComponentId == component &&
               object.PlotIndex == plot && object.Type.matches(type) && object.ExtraData.matches(extra);
    });
    if (it != m_Objects.end()) return it->Id;
    return Object::InvalidId;
}

// Linux XP2 RVA 0x2d35b60
int Repository::FindFirstObjectId(const char* type, PlayerTypes owner,
                                  Player::ComponentID component, int plot, const char* extra) {
    auto it = std::find_if(m_Objects.begin(), m_Objects.end(), [&](const Object& object) {
        return object.OwnerPlayer == owner && object.ComponentId == component &&
               object.PlotIndex == plot && object.Type.matches(type) && object.ExtraData.matches(extra);
    });
    if (it != m_Objects.end()) return it->Id;
    return Object::InvalidId;
}

// Linux XP2 RVA 0x2d35c30
int Repository::FindFirstObjectId(const char* type, PlayerTypes owner,
                                  Player::ComponentID component, const char* extra) {
    auto it = std::find_if(m_Objects.begin(), m_Objects.end(), [&](const Object& object) {
        return object.OwnerPlayer == owner && object.ComponentId == component &&
               object.Type.matches(type) && object.ExtraData.matches(extra);
    });
    if (it != m_Objects.end()) return it->Id;
    return Object::InvalidId;
}

// Linux XP2 RVA 0x2d35cf0
Object * Repository::FindObject(int objectId) {
    const auto object = std::find_if(m_Objects.begin(), m_Objects.end(),
        [&objectId](const Object & value) { return value.Id == objectId; });
    return object == m_Objects.end() ? nullptr : &*object;
}

// Linux XP2 RVA 0x2d35d90
const std::deque<Optional<DataPoint>>& Repository::GetDataPoints() const { return m_DataPoints; }

// Linux XP2 RVA 0x2d35da0
DataPoint * Repository::GetDataPoint(int lookupId) {
    if (lookupId < 0) return nullptr;
    if (static_cast<std::size_t>(lookupId) < m_DataPoints.size()) {
        auto& slot = m_DataPoints[lookupId];
        if (slot.IsValid()) return &slot.Get();
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d35e10
Optional<std::pair<int, DataPoint*>> Repository::FindDataPoint(const char* name, int objectId) {
    auto it = std::find_if(m_DataPoints.begin(), m_DataPoints.end(), [&](const Optional<DataPoint>& slot) {
        if (!slot.IsValid()) return false;
        const auto& value = slot.Get();
        return value.ObjectId == objectId && value.Id.matches(name);
    });
    if (it != m_DataPoints.end()) {
        return std::make_pair(static_cast<int>(std::distance(m_DataPoints.begin(), it)), &it->Get());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d35f50
Optional<std::pair<int, DataPoint*>> Repository::FindDataPoint(const char* name, int objectId, const char* type) {
    // The game copies the type here but still compares against the original pointer.
    std::string valueType;
    if (type) valueType.assign(type);
    auto it = std::find_if(m_DataPoints.begin(), m_DataPoints.end(), [&](const Optional<DataPoint>& slot) {
        if (!slot.IsValid()) return false;
        const auto& value = slot.Get();
        return value.ObjectId == objectId && value.Id.matches(name) && value.ValueType.matches(type);
    });
    if (it != m_DataPoints.end()) {
        return std::make_pair(static_cast<int>(std::distance(m_DataPoints.begin(), it)), &it->Get());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d360e0
std::pair<int, DataPoint*> Repository::GetOrCreateDataPoint(const char* name, int objectId) {
    auto match = FindDataPoint(name, objectId);
    if (match.IsValid()) return match.Get();
    DataPoint point;
    point.Id = PoolString(name);
    point.ObjectId = objectId;
    point.ValueObjectId = 0;
    m_DataPoints.push_back(point);
    return std::make_pair(static_cast<int>(m_DataPoints.size() - 1), &m_DataPoints.back().Get());
}

// Linux XP2 RVA 0x2d361d0
std::pair<int, DataPoint*> Repository::GetOrCreateDataPoint(const char* name, int objectId, const char* type) {
    auto match = FindDataPoint(name, objectId, type);
    if (match.IsValid()) return match.Get();
    DataPoint point;
    point.Id = PoolString(name);
    point.ObjectId = objectId;
    point.ValueObjectId = 0;
    point.ValueType = PoolString(type);
    m_DataPoints.push_back(point);
    return std::make_pair(static_cast<int>(m_DataPoints.size() - 1), &m_DataPoints.back().Get());
}

// Linux XP2 RVA 0x2d362e0
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36300
void Repository::SetDataPoint(const char * szDataPoint, int objectId, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, nullptr);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36320
void Repository::SetDataPoint(const char * szDataPoint, const char * szType, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36350
void Repository::SetDataPoint(const char * szDataPoint, int value) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueNumeric = value;
}

// Linux XP2 RVA 0x2d36370
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d363a0
void Repository::SetDataPoint(const char * szDataPoint, int objectId, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, objectId);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d363d0
void Repository::SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0, szType);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d36400
void Repository::SetDataPoint(const char * szDataPoint, const char * szValue) {
    auto orCreateDataPoint = GetOrCreateDataPoint(szDataPoint, 0);
    orCreateDataPoint.second->ValueString = PoolString(szValue);
}

// Linux XP2 RVA 0x2d36430
const std::deque<Optional<DataSet>>& Repository::GetDataSets() const { return m_DataSets; }

// Linux XP2 RVA 0x2d36440
DataSet * Repository::GetDataSet(int lookupId) {
    if (lookupId < 0) return nullptr;
    if (static_cast<std::size_t>(lookupId) < m_DataSets.size()) {
        auto& slot = m_DataSets[lookupId];
        if (slot.IsValid()) return &slot.Get();
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d364b0
Optional<std::pair<int, DataSet*>> Repository::FindDataSet(const char* name, int objectId, const char* type) {
    auto it = std::find_if(m_DataSets.begin(), m_DataSets.end(), [&](const Optional<DataSet>& slot) {
        if (!slot.IsValid()) return false;
        const auto& value = slot.Get();
        return value.ObjectId == objectId && value.Id.matches(name) && value.Type.matches(type);
    });
    if (it != m_DataSets.end()) {
        return std::make_pair(static_cast<int>(std::distance(m_DataSets.begin(), it)), &it->Get());
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d36600
std::pair<int, DataSet*> Repository::GetOrCreateDataSet(const char* name, int objectId, const char* type) {
    auto match = FindDataSet(name, objectId, type);
    if (match.IsValid()) return match.Get();
    DataSet data;
    data.Id = PoolString(name);
    data.ObjectId = objectId;
    data.Type = PoolString(type);
    m_DataSets.push_back(data);
    return std::make_pair(static_cast<int>(m_DataSets.size() - 1), &m_DataSets.back().Get());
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

// Linux XP2 RVA 0x2d36800
bool Repository::SetDataSetValue(const char * szDataSet, int objectId, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

// Linux XP2 RVA 0x2d36830
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36860
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, nullptr);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36890
bool Repository::SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

// Linux XP2 RVA 0x2d368c0
bool Repository::AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d368f0
bool Repository::AdjustDataSetValue(const char* szDataSet, int objectId, const char* szType, int x, int y_delta, int& y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, objectId, szType);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36920
bool Repository::SetDataSetValue(const char * szDataSet, const char * szType, int x, int y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->SetValue(x, y);
    return true;
}

// Linux XP2 RVA 0x2d36950
bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d36980
bool Repository::AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y) {
    auto orCreateDataSet = GetOrCreateDataSet(szDataSet, 0, szType);
    y = orCreateDataSet.second->AdjustValue(x, y_delta);
    return true;
}

// Linux XP2 RVA 0x2d35970
InternedString Repository::PoolString(const char * szString) {
    const char* pooledString = szString && std::strlen(szString)
        ? m_InternalStrings.emplace(szString).first->c_str() : nullptr;
    return InternedString(pooledString);
}

} // namespace GameCore::GameSummary

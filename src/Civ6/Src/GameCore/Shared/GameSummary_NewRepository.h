#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameSummary {

class InternedString {
    const char * m_szString;
public:
    // XP2 declaration 0x2d35560
    InternedString();
    // XP2 declaration 0x2d35570
    InternedString(const char * szString);
    // XP2 declaration 0x2d35590
    const char * c_str() const;
    // XP2 declaration 0x2d355a0
    bool empty() const;
    // XP2 declaration 0x2d355b0
    bool matches(const char * szOther) const;
};

} // namespace GameCore::GameSummary

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::GameSummary {

class Object {
public:
    static const int InvalidId = 0;
    int Id;
    GameCore::PlayerTypes OwnerPlayer;
    GameCore::GameSummary::InternedString Type;
    GameCore::GameSummary::InternedString Name;
    int PlotIndex;
    GameCore::GameSummary::InternedString ExtraData;
    GameCore::GameSummary::InternedString Icon;
    GameCore::Player::ComponentID ComponentId;
};

class RulesetType {
public:
    GameCore::GameSummary::InternedString Type;
    GameCore::GameSummary::InternedString Kind;
    GameCore::GameSummary::InternedString Name;
    GameCore::GameSummary::InternedString Icon;
};

} // namespace GameCore::GameSummary

#include "Civ6/Src/GameCore/Shared/Optional.h"

namespace GameCore::GameSummary {

class DataPoint {
public:
    GameCore::GameSummary::InternedString Id;
    int ObjectId;
    int ValueObjectId;
    GameCore::Optional<int> ValueNumeric;
    GameCore::GameSummary::InternedString ValueString;
    GameCore::GameSummary::InternedString ValueType;
    // XP2 declaration 0x2d355f0
    int AdjustValue(int v);
};

struct DataSet {
    GameCore::GameSummary::InternedString Id;
    int ObjectId;
    GameCore::GameSummary::InternedString Type;
    std::deque<std::pair<int, int>, std::allocator<std::pair<int, int> > > Values;
    // XP2 declaration 0x2d35650
    bool GetValue(int x, int & y) const;
    // XP2 declaration 0x2d354d0
    void SetValue(int x, int y);
    // XP2 declaration 0x2d356f0
    int AdjustValue(int x, int y_delta);
};

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary { class InternedString; }
namespace GameCore::Player { class ComponentID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::GameSummary { class Repository; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::GameSummary::Repository &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::GameSummary::Repository &);
}

namespace GameCore::GameSummary {

class Repository {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::GameSummary::Repository &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::GameSummary::Repository &);
    uint32_t m_LastObjectId;
    std::deque<GameCore::GameSummary::RulesetType, std::allocator<GameCore::GameSummary::RulesetType> > m_RulesetTypes;
    std::deque<GameCore::GameSummary::Object, std::allocator<GameCore::GameSummary::Object> > m_Objects;
    std::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > m_DataPoints;
    std::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > m_DataSets;
    std::set<std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::basic_string<char> > > m_InternalStrings;
public:
    // XP2 declaration 0x2d357a0
    Repository();
    // XP2 declaration 0x2a2bfe0
    // XP2 declaration 0x2a2c040
    virtual ~Repository() = default;
    // XP2 declaration 0x2d35810
    const std::deque<GameCore::GameSummary::RulesetType, std::allocator<GameCore::GameSummary::RulesetType> > & GetRulesetTypes() const;
    // XP2 declaration 0x2d35820
    void AddRulesetType(const char * szType, const char * szKind, const char * szName, const char * szIcon);
    // XP2 declaration 0x2d359d0
    const std::deque<GameCore::GameSummary::Object, std::allocator<GameCore::GameSummary::Object> > & GetObjects() const;
    // XP2 declaration 0x2d359e0
    int CreateObject(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData, const char * szIcon);
    // XP2 declaration 0x2d35a90
    int FindObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, const char * szName, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData);
    // XP2 declaration 0x2d35b60
    int FindFirstObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, GameCore::Player::ComponentID componentId, int plotIndex, const char * szExtraData);
    // XP2 declaration 0x2d35c30
    int FindFirstObjectId(const char * szType, GameCore::PlayerTypes eOwnerPlayer, GameCore::Player::ComponentID componentId, const char * szExtraData);
    // XP2 declaration 0x2d35cf0
    GameCore::GameSummary::Object * FindObject(int objectId);
    // XP2 declaration 0x2d35d90
    const std::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > & GetDataPoints() const;
    // XP2 declaration 0x2d35da0
    GameCore::GameSummary::DataPoint * GetDataPoint(int lookupId);
    // XP2 declaration 0x2d35e10
    GameCore::Optional<std::pair<int, GameCore::GameSummary::DataPoint *> > FindDataPoint(const char * szDataPoint, int objectId);
    // XP2 declaration 0x2d35f50
    GameCore::Optional<std::pair<int, GameCore::GameSummary::DataPoint *> > FindDataPoint(const char * szDataPoint, int objectId, const char * szType);
    // XP2 declaration 0x2d360e0
    std::pair<int, GameCore::GameSummary::DataPoint *> GetOrCreateDataPoint(const char * szDataPoint, int objectId);
    // XP2 declaration 0x2d361d0
    std::pair<int, GameCore::GameSummary::DataPoint *> GetOrCreateDataPoint(const char * szDataPoint, int objectId, const char * szType);
    // XP2 declaration 0x2d362e0
    void SetDataPoint(const char * szDataPoint, int objectId, const char * szType, int value);
    // XP2 declaration 0x2d36300
    void SetDataPoint(const char * szDataPoint, int objectId, int value);
    // XP2 declaration 0x2d36320
    void SetDataPoint(const char * szDataPoint, const char * szType, int value);
    // XP2 declaration 0x2d36350
    void SetDataPoint(const char * szDataPoint, int value);
    // XP2 declaration 0x2d36370
    void SetDataPoint(const char * szDataPoint, int objectId, const char * szType, const char * szValue);
    // XP2 declaration 0x2d363a0
    void SetDataPoint(const char * szDataPoint, int objectId, const char * szValue);
    // XP2 declaration 0x2d363d0
    void SetDataPoint(const char * szDataPoint, const char * szType, const char * szValue);
    // XP2 declaration 0x2d36400
    void SetDataPoint(const char * szDataPoint, const char * szValue);
    // XP2 declaration 0x2d36430
    const std::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > & GetDataSets() const;
    // XP2 declaration 0x2d36440
    GameCore::GameSummary::DataSet * GetDataSet(int lookupId);
    // XP2 declaration 0x2d364b0
    GameCore::Optional<std::pair<int, GameCore::GameSummary::DataSet *> > FindDataSet(const char * szDataSet, int objectId, const char * szType);
    // XP2 declaration 0x2d36600
    std::pair<int, GameCore::GameSummary::DataSet *> GetOrCreateDataSet(const char * szDataSet, int objectId, const char * szType);
    // XP2 declaration 0x2d36740
    bool GetDataSetValue(int lookupId, int x, int & y);
    // XP2 declaration 0x2d36770
    bool SetDataSetValue(int lookupId, int x, int y);
    // XP2 declaration 0x2d367a0
    bool AdjustDataSetValue(int lookupId, int x, int y_delta);
    // XP2 declaration 0x2d367d0
    bool AdjustDataSetValue(int lookupId, int x, int y_delta, int & y);
    // XP2 declaration 0x2d36800
    bool SetDataSetValue(const char * szDataSet, int objectId, int x, int y);
    // XP2 declaration 0x2d36830
    bool AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta);
    // XP2 declaration 0x2d36860
    bool AdjustDataSetValue(const char * szDataSet, int objectId, int x, int y_delta, int & y);
    // XP2 declaration 0x2d36890
    bool SetDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y);
    // XP2 declaration 0x2d368c0
    bool AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta);
    // XP2 declaration 0x2d368f0
    bool AdjustDataSetValue(const char * szDataSet, int objectId, const char * szType, int x, int y_delta, int & y);
    // XP2 declaration 0x2d36920
    bool SetDataSetValue(const char * szDataSet, const char * szType, int x, int y);
    // XP2 declaration 0x2d36950
    bool AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta);
    // XP2 declaration 0x2d36980
    bool AdjustDataSetValue(const char * szDataSet, const char * szType, int x, int y_delta, int & y);
    // XP2 declaration 0x2d35970
    GameCore::GameSummary::InternedString PoolString(const char * szString);
};

inline InternedString::InternedString()
    : m_szString(nullptr) {}
}
namespace GameCore::GameSummary {
inline InternedString::InternedString(const char * szString)
    : m_szString(nullptr) {
    if (szString && *szString) m_szString = szString;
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

#pragma once

#if 0 // XP2 scaffold
// GameCore::GameSummary::DataPoint
namespace GameCore::GameSummary {
class DataPoint {
public:
    // XP2 declaration 0x2a29eb0
    DataPoint(const GameCore::GameSummary::DataPoint &);
    // XP2 declaration 0x2d37320
    DataPoint();
    // XP2 declaration 0x2d38830
    GameCore::GameSummary::DataPoint & operator=(GameCore::GameSummary::DataPoint &&);
    GameCore::GameSummary::InternedString Id;  // offset 0x0
    int ObjectId;  // offset 0x8
    int ValueObjectId;  // offset 0xc
    GameCore::Optional<int> ValueNumeric;  // offset 0x10
    GameCore::GameSummary::InternedString ValueString;  // offset 0x18
    GameCore::GameSummary::InternedString ValueType;  // offset 0x20
    // XP2 declaration 0x2d355f0
    int AdjustValue(int v);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::DataSet
namespace GameCore::GameSummary {
struct DataSet {
public:
    // XP2 declaration 0x2a266a0
    ~DataSet();
    // XP2 declaration 0x2a2ad80
    DataSet(const GameCore::GameSummary::DataSet &);
    // XP2 declaration 0x2d373d0
    DataSet();
    // XP2 declaration 0x2d38c40
    GameCore::GameSummary::DataSet & operator=(GameCore::GameSummary::DataSet &&);
    GameCore::GameSummary::InternedString Id;  // offset 0x0
    int ObjectId;  // offset 0x8
    GameCore::GameSummary::InternedString Type;  // offset 0x10
    std::__1::deque<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > > Values;  // offset 0x18
    // XP2 declaration 0x2d35650
    bool GetValue(int x, int & y) const;
    // XP2 declaration 0x2d354d0
    void SetValue(int x, int y);
    // XP2 declaration 0x2d356f0
    int AdjustValue(int x, int y_delta);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::InternedString
namespace GameCore::GameSummary {
class InternedString {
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
private:
    const char * m_szString;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Object
namespace GameCore::GameSummary {
class Object {
public:
    // XP2 declaration 0x2a280d0
    Object(const GameCore::GameSummary::Object &);
    // XP2 declaration 0x2d37280
    Object();
    // XP2 declaration 0x2d384c0
    Object(GameCore::GameSummary::Object &&);
    static const int InvalidId = 0;
    int Id;  // offset 0x0
    GameCore::PlayerTypes OwnerPlayer;  // offset 0x4
    GameCore::GameSummary::InternedString Type;  // offset 0x8
    GameCore::GameSummary::InternedString Name;  // offset 0x10
    int PlotIndex;  // offset 0x18
    GameCore::GameSummary::InternedString ExtraData;  // offset 0x20
    GameCore::GameSummary::InternedString Icon;  // offset 0x28
    GameCore::Player::ComponentID ComponentId;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Repository
namespace GameCore::GameSummary {
class Repository {
public:
    // XP2 declaration 0x2d357a0
    Repository();
    // XP2 declaration 0x2a2bfe0
    // XP2 declaration 0x2a2c040
    virtual ~Repository();  // virtual slot 0
    // XP2 declaration 0x2d35810
    const std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> > & GetRulesetTypes() const;
    // XP2 declaration 0x2d35820
    void AddRulesetType(const char * szType, const char * szKind, const char * szName, const char * szIcon);
    // XP2 declaration 0x2d359d0
    const std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > & GetObjects() const;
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
    const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > & GetDataPoints() const;
    // XP2 declaration 0x2d35da0
    GameCore::GameSummary::DataPoint * GetDataPoint(int lookupId);
    // XP2 declaration 0x2d35e10
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > FindDataPoint(const char * szDataPoint, int objectId);
    // XP2 declaration 0x2d35f50
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > FindDataPoint(const char * szDataPoint, int objectId, const char * szType);
    // XP2 declaration 0x2d360e0
    std::__1::pair<int, GameCore::GameSummary::DataPoint *> GetOrCreateDataPoint(const char * szDataPoint, int objectId);
    // XP2 declaration 0x2d361d0
    std::__1::pair<int, GameCore::GameSummary::DataPoint *> GetOrCreateDataPoint(const char * szDataPoint, int objectId, const char * szType);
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
    const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > & GetDataSets() const;
    // XP2 declaration 0x2d36440
    GameCore::GameSummary::DataSet * GetDataSet(int lookupId);
    // XP2 declaration 0x2d364b0
    GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > FindDataSet(const char * szDataSet, int objectId, const char * szType);
    // XP2 declaration 0x2d36600
    std::__1::pair<int, GameCore::GameSummary::DataSet *> GetOrCreateDataSet(const char * szDataSet, int objectId, const char * szType);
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
private:
    uint32_t m_LastObjectId;  // offset 0x8
    std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> > m_RulesetTypes;  // offset 0x10
    std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > m_Objects;  // offset 0x40
    std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > m_DataPoints;  // offset 0x70
    std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > m_DataSets;  // offset 0xa0
    std::__1::set<std::__1::basic_string<char>, std::__1::less<std::__1::basic_string<char> >, std::__1::allocator<std::__1::basic_string<char> > > m_InternalStrings;  // offset 0xd0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::RulesetType
namespace GameCore::GameSummary {
class RulesetType {
public:
    // XP2 declaration 0x2d371f0
    RulesetType();
    GameCore::GameSummary::InternedString Type;  // offset 0x0
    GameCore::GameSummary::InternedString Kind;  // offset 0x8
    GameCore::GameSummary::InternedString Name;  // offset 0x10
    GameCore::GameSummary::InternedString Icon;  // offset 0x18
};
}
#endif // XP2 scaffold

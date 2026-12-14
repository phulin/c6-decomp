#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

class Repository {
public:
    // XP2 declaration 0x2a2bfe0
    // XP2 declaration 0x2a2c040
    virtual ~Repository();
    // XP2 declaration 0x2d357a0
    Repository();
    // XP2 declaration 0x2d35810
    // DWARF: const std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> > & GetRulesetTypes() const;
    const xp2::Type<"std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >"> & GetRulesetTypes() const;
    // XP2 declaration 0x2d35820
    void AddRulesetType(const char * szType, const char * szKind, const char * szName, const char * szIcon);
    // XP2 declaration 0x2d35970
    GameCore::GameSummary::InternedString PoolString(const char * szString);
    // XP2 declaration 0x2d359d0
    // DWARF: const std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> > & GetObjects() const;
    const xp2::Type<"std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >"> & GetObjects() const;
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
    // DWARF: const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > > & GetDataPoints() const;
    const xp2::Type<"std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >"> & GetDataPoints() const;
    // XP2 declaration 0x2d35da0
    GameCore::GameSummary::DataPoint * GetDataPoint(int lookupId);
    // XP2 declaration 0x2d35e10
    // DWARF: GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > FindDataPoint(const char * szDataPoint, int objectId);
    xp2::Type<"GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >"> FindDataPoint(const char * szDataPoint, int objectId);
    // XP2 declaration 0x2d35f50
    // DWARF: GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> > FindDataPoint(const char * szDataPoint, int objectId, const char * szType);
    xp2::Type<"GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint *> >"> FindDataPoint(const char * szDataPoint, int objectId, const char * szType);
    // XP2 declaration 0x2d360e0
    // DWARF: std::__1::pair<int, GameCore::GameSummary::DataPoint *> GetOrCreateDataPoint(const char * szDataPoint, int objectId);
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataPoint *>"> GetOrCreateDataPoint(const char * szDataPoint, int objectId);
    // XP2 declaration 0x2d361d0
    // DWARF: std::__1::pair<int, GameCore::GameSummary::DataPoint *> GetOrCreateDataPoint(const char * szDataPoint, int objectId, const char * szType);
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataPoint *>"> GetOrCreateDataPoint(const char * szDataPoint, int objectId, const char * szType);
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
    // DWARF: const std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > > & GetDataSets() const;
    const xp2::Type<"std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >"> & GetDataSets() const;
    // XP2 declaration 0x2d36440
    GameCore::GameSummary::DataSet * GetDataSet(int lookupId);
    // XP2 declaration 0x2d364b0
    // DWARF: GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> > FindDataSet(const char * szDataSet, int objectId, const char * szType);
    xp2::Type<"GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet *> >"> FindDataSet(const char * szDataSet, int objectId, const char * szType);
    // XP2 declaration 0x2d36600
    // DWARF: std::__1::pair<int, GameCore::GameSummary::DataSet *> GetOrCreateDataSet(const char * szDataSet, int objectId, const char * szType);
    xp2::Type<"std::__1::pair<int, GameCore::GameSummary::DataSet *>"> GetOrCreateDataSet(const char * szDataSet, int objectId, const char * szType);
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
private:
    uint32_t m_LastObjectId;  // 0x8
    xp2::Type<"std::__1::deque<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >"> m_RulesetTypes;  // 0x10
    xp2::Type<"std::__1::deque<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >"> m_Objects;  // 0x40
    xp2::Type<"std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >"> m_DataPoints;  // 0x70
    xp2::Type<"std::__1::deque<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >"> m_DataSets;  // 0xa0
    xp2::Type<"std::__1::set<std::__1::basic_string<char>, std::__1::less<std::__1::basic_string<char> >, std::__1::allocator<std::__1::basic_string<char> > >"> m_InternalStrings;  // 0xd0
};

} // namespace xp2::GameCore::GameSummary

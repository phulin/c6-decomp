#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class AgendaPreferredLeader : public IProperties {
public:
    const RandomAgenda* m_RandomAgendaReference{};

    // Linux XP2 RVA 0x29fbc70
    [[nodiscard]] const RandomAgenda* GetRandomAgendaReference() const { return m_RandomAgendaReference; }

    std::int32_t m_PercentageChance{};

    // Linux XP2 RVA 0x29fbcb0
    [[nodiscard]] std::int32_t GetPercentageChance() const { return m_PercentageChance; }

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeader
    // XP2 declaration 0x2220d20
    AgendaPreferredLeader();
    // XP2 declaration 0x22782a0
    // XP2 declaration 0x22782d0
    virtual ~AgendaPreferredLeader();  // virtual slot 0
    // No separate body
    AgendaPreferredLeader(const GameCore::Definition::AgendaPreferredLeader &);
    // No separate body
    AgendaPreferredLeader(GameCore::Definition::AgendaPreferredLeader &&);
    // No separate body
    GameCore::Definition::AgendaPreferredLeader & operator=(const GameCore::Definition::AgendaPreferredLeader &);
    // No separate body
    GameCore::Definition::AgendaPreferredLeader & operator=(GameCore::Definition::AgendaPreferredLeader &&);
    // XP2 declaration 0x2282d10
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2220d80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a7620
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e81e0
    void SetAgendaType(const char * agendaType);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x21e8200
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2220d90
    void SetPercentageChance(int32 percentageChance);
    // No separate body
    const GameCore::Definition::Leader * GetLeaderReference() const;
    // XP2 declaration 0x2282d90
    void SetLeaderReference(const GameCore::Definition::Leader * leaderReference);
    // XP2 declaration 0x2282dc0
    void SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference);
    // XP2 declaration 0x231a9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AgendaType;  // offset 0x20
    String::Basic m_LeaderType;  // offset 0x28
    const GameCore::Definition::Leader * m_LeaderReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeaderCollectionBuilder
namespace GameCore::Definition {
class AgendaPreferredLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21e8220
    static GameCore::Definition::AgendaPreferredLeader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e82e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e82f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder
namespace GameCore::Definition {
class AgendaPreferredLeaderLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282ce0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282d70
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder
namespace GameCore::Definition {
class AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282db0
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::RandomAgenda * randomAgendaReference);
};
}
#endif // XP2 scaffold

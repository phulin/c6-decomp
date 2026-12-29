#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Leader; }
namespace GameCore::Definition { class RandomAgenda; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class AgendaPreferredLeader final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PercentageChance;
    ::String::Basic m_AgendaType;
    ::String::Basic m_LeaderType;
    const GameCore::Definition::Leader * m_LeaderReference;
    const GameCore::Definition::RandomAgenda * m_RandomAgendaReference;
public:
    // XP2 declaration 0x2220d20
    AgendaPreferredLeader() = default;
    // XP2 declaration 0x22782a0
    // XP2 declaration 0x22782d0
    AgendaPreferredLeader(const GameCore::Definition::AgendaPreferredLeader &);
    AgendaPreferredLeader(GameCore::Definition::AgendaPreferredLeader &&);
    GameCore::Definition::AgendaPreferredLeader & operator=(const GameCore::Definition::AgendaPreferredLeader &);
    GameCore::Definition::AgendaPreferredLeader & operator=(GameCore::Definition::AgendaPreferredLeader &&);
    // XP2 declaration 0x2282d10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2220d80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a7620
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e81e0
    void SetAgendaType(const char * agendaType);
    const char * GetLeaderType() const;
    // XP2 declaration 0x21e8200
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x29fbcb0
    int32 GetPercentageChance() const;
    // XP2 declaration 0x2220d90
    void SetPercentageChance(int32 percentageChance);
    const GameCore::Definition::Leader * GetLeaderReference() const;
    // XP2 declaration 0x2282d90
    void SetLeaderReference(const GameCore::Definition::Leader * leaderReference);
    // XP2 declaration 0x29fbc70
    const GameCore::Definition::RandomAgenda * GetRandomAgendaReference() const;
    // XP2 declaration 0x2282dc0
    void SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference);
    // XP2 declaration 0x231a9d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AgendaPreferredLeader; }

namespace GameCore::Definition {

class AgendaPreferredLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21e8220
    static GameCore::Definition::AgendaPreferredLeader * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e82e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e82f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::AgendaPreferredLeader::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AgendaPreferredLeader::SetPercentageChance(int32 percentageChance) {
    this->m_PercentageChance = percentageChance;
}
inline int32 GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AgendaPreferredLeader::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void AgendaPreferredLeader::SetLeaderReference(const GameCore::Definition::Leader * leaderReference) { m_LeaderReference = leaderReference; }
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference) { m_RandomAgendaReference = randomAgendaReference; }
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x29fbc70
inline const RandomAgenda* AgendaPreferredLeader::GetRandomAgendaReference() const {
    return m_RandomAgendaReference;
}

// Linux XP2 RVA 0x29fbcb0
inline int32 AgendaPreferredLeader::GetPercentageChance() const {
    return m_PercentageChance;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21e8300
void ResolveReferences_AgendaPreferredLeaderLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & agendaPreferredLeader, const GameCore::Definition::LeaderCollection & leaderDefinitions);
// XP2 declaration 0x21e8310
void ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & agendaPreferredLeader, const GameCore::Definition::RandomAgendaCollection & randomAgendaDefinitions);

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class RandomAgenda final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AgendaTypeHash;
    int32 m_GameLimit;
    ::String::Basic m_AgendaType;
    const GameCore::Definition::Agenda * m_AgendaReference;
    GameCore::Definition::LeaderReferenceCollection m_LeaderCollection;
public:
    // XP2 declaration 0x2244340
    RandomAgenda() = default;
    // XP2 declaration 0x227f0f0
    // XP2 declaration 0x227f120
    RandomAgenda(const GameCore::Definition::RandomAgenda &);
    RandomAgenda(GameCore::Definition::RandomAgenda &&);
    GameCore::Definition::RandomAgenda & operator=(const GameCore::Definition::RandomAgenda &);
    GameCore::Definition::RandomAgenda & operator=(GameCore::Definition::RandomAgenda &&);
    // XP2 declaration 0x2282650
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2244390
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x29fbce0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f6170
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f66a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d8b0
    const char * GetTypeName() const;
    const char * GetAgendaType() const;
    // XP2 declaration 0x29fbbe0
    uint32 GetAgendaTypeHash() const;
    // XP2 declaration 0x2207d80
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x29fbb60
    int32 GetGameLimit() const;
    // XP2 declaration 0x22443a0
    void SetGameLimit(int32 gameLimit);
    // XP2 declaration 0x29fbc80
    const GameCore::Definition::Agenda * GetAgendaReference() const;
    // XP2 declaration 0x229bee0
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    const GameCore::Definition::LeaderReferenceCollection & GetLeaderCollection() const;
    // XP2 declaration 0x229c170
    void SetLeaderCollection(GameCore::Definition::LeaderReferenceCollection && leaderCollection);
    // XP2 declaration 0x231d880
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgenda; }

namespace GameCore::Definition {

class RandomAgendaCollectionBuilder {
public:
    // XP2 declaration 0x2207dc0
    static GameCore::Definition::RandomAgenda * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207e80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::RandomAgenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgenda::SetGameLimit(int32 gameLimit) {
    this->m_GameLimit = gameLimit;
}
inline int32 GameCore::Definition::RandomAgenda::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomAgenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomAgenda::GetTypeHash() const {
    return m_AgendaTypeHash;
}

namespace GameCore::Definition {
inline void RandomAgenda::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) { m_AgendaReference = agendaReference; }
}
namespace GameCore::Definition {
inline void RandomAgenda::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void RandomAgenda::SetLeaderCollection(LeaderReferenceCollection && leaderCollection) {
    m_LeaderCollection = std::move(leaderCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x29fbb60
inline int32 RandomAgenda::GetGameLimit() const {
    return m_GameLimit;
}

// Linux XP2 RVA 0x29fbbe0
inline uint32 RandomAgenda::GetAgendaTypeHash() const {
    return m_AgendaTypeHash;
}

// Linux XP2 RVA 0x29fbc80
inline const Agenda* RandomAgenda::GetAgendaReference() const {
    return m_AgendaReference;
}

// Linux XP2 RVA 0x29fbce0
inline uint32 RandomAgenda::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x231d8b0
inline const char * RandomAgenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2207e90
void ResolveReferences_RandomAgendaAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & randomAgenda, const GameCore::Definition::AgendaCollection & agendaDefinitions);
// XP2 declaration 0x2207ea0
void ResolveReferences_RandomAgendaLeaderCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & randomAgenda, const GameCore::Definition::LeaderCollection & leaderDefinitions);

} // namespace GameCore::Definition

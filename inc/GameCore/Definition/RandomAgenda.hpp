#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/LeaderReferenceCollection.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~RandomAgenda();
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

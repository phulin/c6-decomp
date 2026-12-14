#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomAgenda : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2207d80
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244340
    RandomAgenda();
    // XP2 declaration 0x2244390
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22443a0
    void SetGameLimit(int32_t gameLimit);
    // XP2 declaration 0x227f0f0
    // XP2 declaration 0x227f120
    virtual ~RandomAgenda();
    // XP2 declaration 0x2282650
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229bee0
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    // XP2 declaration 0x229c170
    void SetLeaderCollection(GameCore::Definition::LeaderReferenceCollection && leaderCollection);
    // XP2 declaration 0x22f6170
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22f66a0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d880
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d8b0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AgendaTypeHash;  // 0x18
    int32_t m_GameLimit;  // 0x1c
    String::Basic m_AgendaType;  // 0x20
    const GameCore::Definition::Agenda * m_AgendaReference;  // 0x28
    GameCore::Definition::LeaderReferenceCollection m_LeaderCollection;  // 0x30
};

} // namespace xp2::GameCore::Definition

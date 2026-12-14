#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgenda : public IProperties {
public:
    const Agenda* m_AgendaReference{};

    // Linux XP2 RVA 0x29fbc80
    [[nodiscard]] const Agenda* GetAgendaReference() const { return m_AgendaReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};
    std::int32_t m_GameLimit{};

    // Linux XP2 RVA 0x29fbbe0
    [[nodiscard]] std::uint32_t GetAgendaTypeHash() const { return m_AgendaTypeHash; }
    // Linux XP2 RVA 0x29fbce0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x29fbb60
    [[nodiscard]] std::int32_t GetGameLimit() const { return m_GameLimit; }

public:
    // XP2 declaration 0x2207d80
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244340
    static void Construct();
    // XP2 declaration 0x2244390
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22443a0
    void SetGameLimit(int32_t gameLimit);
    // XP2 declaration 0x227f0f0
    // XP2 declaration 0x227f120
    void Destruct();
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
};
}

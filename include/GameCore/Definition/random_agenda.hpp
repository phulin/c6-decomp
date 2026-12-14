#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgenda : public IProperties {
public:
    std::string m_AgendaType{};

    std::int32_t m_DatabaseRowId{};
    LeaderReferenceCollection m_LeaderCollection{};

    // Linux XP2 RVA 0x2282650
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2244390
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f6170
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22f66a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }
    // Linux XP2 RVA 0x22443a0
    void SetGameLimit(std::int32_t gameLimit) { m_GameLimit = gameLimit; }
    // Linux XP2 RVA 0x229bee0
    void SetAgendaReference(const Agenda* agendaReference) { m_AgendaReference = agendaReference; }
    // Linux XP2 RVA 0x229c170
    void SetLeaderCollection(LeaderReferenceCollection&& leaderCollection) { m_LeaderCollection = std::move(leaderCollection); }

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

    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244340
    static void Construct();
    // XP2 declaration 0x227f0f0
    // XP2 declaration 0x227f120
    void Destruct();
    // XP2 declaration 0x231d880
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

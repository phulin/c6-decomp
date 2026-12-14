#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgenda_XP2 : public IProperties {
public:
    std::string m_AgendaTag{};
    std::string m_AgendaType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Agenda* m_AgendaReference{};
    RandomAgendaReferenceCollection m_RandomAgendaCollection{};

    // Linux XP2 RVA 0x229c760
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2244eb0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f69a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2244ec0
    void SetIsRequiresReligion(bool requiresReligion) { m_RequiresReligion = requiresReligion; }
    // Linux XP2 RVA 0x229c780
    void SetAgendaReference(const Agenda* agendaReference) { m_AgendaReference = agendaReference; }
    // Linux XP2 RVA 0x229c7b0
    void SetRandomAgendaCollection(RandomAgendaReferenceCollection&& randomAgendaCollection) { m_RandomAgendaCollection = std::move(randomAgendaCollection); }

    bool m_RequiresReligion{};

    // Linux XP2 RVA 0x29fbbf0
    [[nodiscard]] bool IsRequiresReligion() const { return m_RequiresReligion; }

    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x22f6ed0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

    void SetAgendaTag(const char * agendaTag);
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244e40
    static void Construct();
    // XP2 declaration 0x227f310
    // XP2 declaration 0x227f350
    void Destruct();
    // XP2 declaration 0x231d8c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

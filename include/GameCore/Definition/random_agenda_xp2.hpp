#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgenda_XP2 : public IProperties {
public:
    bool m_RequiresReligion{};

    // Linux XP2 RVA 0x29fbbf0
    [[nodiscard]] bool IsRequiresReligion() const { return m_RequiresReligion; }

    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x22f6ed0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

public:
    // XP2 declaration 0x22083b0
    void SetAgendaTag(const char * agendaTag);
    // XP2 declaration 0x22083d0
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244e40
    static void Construct();
    // XP2 declaration 0x2244eb0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244ec0
    void SetIsRequiresReligion(bool requiresReligion);
    // XP2 declaration 0x227f310
    // XP2 declaration 0x227f350
    void Destruct();
    // XP2 declaration 0x229c760
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229c780
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    // XP2 declaration 0x229c7b0
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x22f69a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d8c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d8f0
    const char * GetTypeName() const;
};
}

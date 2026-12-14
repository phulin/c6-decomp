#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgendaInEra : public IProperties {
public:
    DefinitionReferenceCollection<AgendaTag> m_AgendaTagCollection{};
    const Era* m_EraReference{};
    const Visibility* m_VisibilityReference{};

    // Linux XP2 RVA 0x29fba30
    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& GetAgendaTagCollection() const { return m_AgendaTagCollection; }
    // Linux XP2 RVA 0x29fba10
    [[nodiscard]] const Era* GetEraReference() const { return m_EraReference; }
    // Linux XP2 RVA 0x29fba40
    [[nodiscard]] const Visibility* GetVisibilityReference() const { return m_VisibilityReference; }

    std::int32_t m_NumAgendas{};

    // Linux XP2 RVA 0x29fba20
    [[nodiscard]] std::int32_t GetNumAgendas() const { return m_NumAgendas; }

public:
    // XP2 declaration 0x2208230
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2208270
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2244a80
    static void Construct();
    // XP2 declaration 0x2244af0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244b00
    void SetNumAgendas(int32_t numAgendas);
    // XP2 declaration 0x227f2b0
    // XP2 declaration 0x227f2f0
    void Destruct();
    // XP2 declaration 0x229c6a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229c6c0
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x229c6f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x229c720
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x22f8000
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22f8530
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d9d0
    const char * GetTypeName() const;
};
}

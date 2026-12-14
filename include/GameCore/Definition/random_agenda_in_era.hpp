#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgendaInEra : public IProperties {
public:
    std::string m_EraType{};
    std::string m_VisibilityType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};

    // Linux XP2 RVA 0x229c6a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2244af0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f8000
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22f8530
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }
    // Linux XP2 RVA 0x2244b00
    void SetNumAgendas(std::int32_t numAgendas) { m_NumAgendas = numAgendas; }
    // Linux XP2 RVA 0x229c6c0
    void SetAgendaTagCollection(AgendaTagReferenceCollection&& agendaTagCollection) { m_AgendaTagCollection = std::move(agendaTagCollection); }
    // Linux XP2 RVA 0x229c6f0
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x229c720
    void SetVisibilityReference(const Visibility* visibilityReference) { m_VisibilityReference = visibilityReference; }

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

    void SetEraType(const char * eraType);
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2244a80
    static void Construct();
    // XP2 declaration 0x227f2b0
    // XP2 declaration 0x227f2f0
    void Destruct();
    // XP2 declaration 0x231d9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

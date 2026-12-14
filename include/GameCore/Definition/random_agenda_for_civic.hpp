#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgendaForCivic : public IProperties {
public:
    std::string m_CivicType{};
    std::string m_VisibilityType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CivicTypeHash{};

    // Linux XP2 RVA 0x229c240
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2244730
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f77d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22f7d00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivicTypeHash; }
    // Linux XP2 RVA 0x2244740
    void SetNumAgendas(std::int32_t numAgendas) { m_NumAgendas = numAgendas; }
    // Linux XP2 RVA 0x229c510
    void SetAgendaTagCollection(AgendaTagReferenceCollection&& agendaTagCollection) { m_AgendaTagCollection = std::move(agendaTagCollection); }
    // Linux XP2 RVA 0x229c5d0
    void SetCivicReference(const Civic* civicReference) { m_CivicReference = civicReference; }
    // Linux XP2 RVA 0x229c660
    void SetVisibilityReference(const Visibility* visibilityReference) { m_VisibilityReference = visibilityReference; }

    DefinitionReferenceCollection<AgendaTag> m_AgendaTagCollection{};
    const Civic* m_CivicReference{};
    const Visibility* m_VisibilityReference{};

    // Linux XP2 RVA 0x2b02780
    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& GetAgendaTagCollection() const { return m_AgendaTagCollection; }
    // Linux XP2 RVA 0x2b02760
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }
    // Linux XP2 RVA 0x2b02790
    [[nodiscard]] const Visibility* GetVisibilityReference() const { return m_VisibilityReference; }

    std::int32_t m_NumAgendas{};

    // Linux XP2 RVA 0x2b02770
    [[nodiscard]] std::int32_t GetNumAgendas() const { return m_NumAgendas; }

    void SetCivicType(const char * civicType);
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x22446c0
    static void Construct();
    // XP2 declaration 0x227f220
    // XP2 declaration 0x227f260
    void Destruct();
    // XP2 declaration 0x231d960
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

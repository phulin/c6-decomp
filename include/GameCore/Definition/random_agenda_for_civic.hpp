#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgendaForCivic : public IProperties {
public:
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

public:
    // XP2 declaration 0x22080b0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x22080f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x22446c0
    static void Construct();
    // XP2 declaration 0x2244730
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244740
    void SetNumAgendas(int32_t numAgendas);
    // XP2 declaration 0x227f220
    // XP2 declaration 0x227f260
    void Destruct();
    // XP2 declaration 0x229c240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229c510
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x229c5d0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x229c660
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x22f77d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22f7d00
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d960
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d990
    const char * GetTypeName() const;
};
}

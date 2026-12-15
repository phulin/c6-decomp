#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgendaInEra : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_NumAgendas{};
    std::string m_EraType{};
    std::string m_VisibilityType{};
    DefinitionReferenceCollection<AgendaTag> m_AgendaTagCollection{};
    const Era* m_EraReference{};
    const Visibility* m_VisibilityReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetNumAgendas(std::int32_t numAgendas);
    void SetAgendaTagCollection(AgendaTagReferenceCollection&& agendaTagCollection);
    void SetEraReference(const Era* eraReference);
    void SetVisibilityReference(const Visibility* visibilityReference);

    [[nodiscard]] const DefinitionReferenceCollection<AgendaTag>& GetAgendaTagCollection() const;
    [[nodiscard]] const Era* GetEraReference() const;
    [[nodiscard]] const Visibility* GetVisibilityReference() const;

    [[nodiscard]] std::int32_t GetNumAgendas() const;

    void SetEraType(const char * eraType);
    void SetVisibilityType(const char * visibilityType);
    RandomAgendaInEra();
    ~RandomAgendaInEra() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

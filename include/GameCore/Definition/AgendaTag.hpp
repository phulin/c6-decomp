#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AgendaTag : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTagTypeHash{};
    std::string m_AgendaTagType{};
    DefinitionReferenceCollection<Agenda> m_RandomAgendaCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetRandomAgendaCollection(AgendaReferenceCollection&& randomAgendaCollection);

    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetRandomAgendaCollection() const;

    void SetAgendaTagType(const char * agendaTagType);
    AgendaTag();
    ~AgendaTag() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

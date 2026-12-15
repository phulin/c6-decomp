#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgenda_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};
    std::string m_AgendaTag{};
    std::string m_AgendaType{};
    bool m_RequiresReligion{};
    const Agenda* m_AgendaReference{};
    RandomAgendaReferenceCollection m_RandomAgendaCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsRequiresReligion(bool requiresReligion);
    void SetAgendaReference(const Agenda* agendaReference);
    void SetRandomAgendaCollection(RandomAgendaReferenceCollection&& randomAgendaCollection);

    [[nodiscard]] bool IsRequiresReligion() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetAgendaTag(const char * agendaTag);
    void SetAgendaType(const char * agendaType);
    RandomAgenda_XP2();
    ~RandomAgenda_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

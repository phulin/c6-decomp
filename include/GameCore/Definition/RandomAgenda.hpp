#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomAgenda : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};
    std::int32_t m_GameLimit{};
    std::string m_AgendaType{};
    const Agenda* m_AgendaReference{};
    LeaderReferenceCollection m_LeaderCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetGameLimit(std::int32_t gameLimit);
    void SetAgendaReference(const Agenda* agendaReference);
    void SetLeaderCollection(LeaderReferenceCollection&& leaderCollection);

    [[nodiscard]] const Agenda* GetAgendaReference() const;

    [[nodiscard]] std::uint32_t GetAgendaTypeHash() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetGameLimit() const;

    void SetAgendaType(const char * agendaType);
    RandomAgenda();
    ~RandomAgenda() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

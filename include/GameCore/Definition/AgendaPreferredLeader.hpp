#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AgendaPreferredLeader : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PercentageChance{};
    std::string m_AgendaType{};
    std::string m_LeaderType{};
    const Leader* m_LeaderReference{};
    const RandomAgenda* m_RandomAgendaReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPercentageChance(std::int32_t percentageChance);
    void SetLeaderReference(const Leader* leaderReference);
    void SetRandomAgendaReference(const RandomAgenda* randomAgendaReference);

    [[nodiscard]] const RandomAgenda* GetRandomAgendaReference() const;

    [[nodiscard]] std::int32_t GetPercentageChance() const;

    void SetAgendaType(const char * agendaType);
    void SetLeaderType(const char * leaderType);
    AgendaPreferredLeader();
    ~AgendaPreferredLeader() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

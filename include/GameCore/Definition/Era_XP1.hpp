#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Era_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_LiberatedEnvoys{};
    std::optional<std::int32_t> m_GameEraMaximumTurns{};
    std::optional<std::int32_t> m_GameEraMinimumTurns{};
    std::string m_EraType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetGameEraMaximumTurns(const std::optional<std::int32_t>& gameEraMaximumTurns);
    void SetGameEraMinimumTurns(const std::optional<std::int32_t>& gameEraMinimumTurns);
    void SetLiberatedEnvoys(std::int32_t liberatedEnvoys);

    [[nodiscard]] std::optional<std::int32_t> GetGameEraMaximumTurns() const;
    [[nodiscard]] std::optional<std::int32_t> GetGameEraMinimumTurns() const;

    [[nodiscard]] std::int32_t GetLiberatedEnvoys() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetEraType(const char * eraType);
    Era_XP1();
    ~Era_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

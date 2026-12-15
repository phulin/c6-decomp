#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class StartEra_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_DiploVP{};
    std::optional<std::string> m_EraType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetDiploVP(std::int32_t diploVP);

    [[nodiscard]] std::int32_t GetDiploVP() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetEraType(const char * eraType);
    StartEra_XP2();
    ~StartEra_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

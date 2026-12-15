#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class War : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_WarTypeHash{};
    std::string m_WarType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Name{};

    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetWarTypeHash() const;

    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetWarType(const char * warType);
    War();
    ~War() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

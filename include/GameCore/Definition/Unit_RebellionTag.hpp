#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Unit_RebellionTag : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_NumCreated{};
    std::int32_t m_RebellionLevel{};
    std::string m_Tag{};
    std::optional<std::string> m_ForbiddenTag{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNumCreated(std::int32_t numCreated);
    void SetRebellionLevel(std::int32_t rebellionLevel);

    [[nodiscard]] const char* GetForbiddenTag() const;
    [[nodiscard]] const char* GetTag() const;

    [[nodiscard]] std::int32_t GetNumCreated() const;
    [[nodiscard]] std::int32_t GetRebellionLevel() const;

    void SetForbiddenTag(const char * forbiddenTag);
    void SetTag(const char * tag);
    Unit_RebellionTag();
    ~Unit_RebellionTag() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

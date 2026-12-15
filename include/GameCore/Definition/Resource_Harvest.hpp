#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Resource_Harvest : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};
    std::string m_ResourceType{};
    std::string m_YieldType{};
    std::optional<std::string> m_PrereqTech{};
    const Technology* m_PrereqTechReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAmount(std::int32_t amount);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    [[nodiscard]] const Yield* GetYieldReference() const;
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const Technology* GetPrereqTechReference() const;

    [[nodiscard]] std::int32_t GetAmount() const;
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const;

    void SetPrereqTech(const char * prereqTech);
    void SetResourceType(const char * resourceType);
    void SetYieldType(const char * yieldType);
    Resource_Harvest();
    ~Resource_Harvest() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

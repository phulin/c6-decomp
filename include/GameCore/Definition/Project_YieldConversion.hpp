#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_YieldConversion : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PercentOfProductionRate{};
    std::string m_ProjectType{};
    std::string m_YieldType{};
    const Project* m_ProjectReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPercentOfProductionRate(std::int32_t percentOfProductionRate);
    void SetProjectReference(const Project* projectReference);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const Yield* GetYieldReference() const;

    [[nodiscard]] std::int32_t GetPercentOfProductionRate() const;

    void SetProjectType(const char * projectType);
    void SetYieldType(const char * yieldType);
    Project_YieldConversion();
    ~Project_YieldConversion() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

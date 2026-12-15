#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_MODE : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ImprovementTypeHash{};
    std::string m_ImprovementType{};
    bool m_Corporation{};
    bool m_Industry{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] bool IsCorporation() const;
    void SetIsCorporation(bool corporation);
    void SetIsIndustry(bool industry);

    [[nodiscard]] bool IsIndustry() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetImprovementType(const char * improvementType);
    Improvement_MODE();
    ~Improvement_MODE() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

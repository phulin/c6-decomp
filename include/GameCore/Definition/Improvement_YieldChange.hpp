#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_YieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_YieldChange{};
    std::string m_ImprovementType{};
    std::string m_YieldType{};
    const Improvement* m_ImprovementReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChange(std::int32_t yieldChange);
    void SetImprovementReference(const Improvement* improvementReference);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const Yield* GetYieldReference() const;

    [[nodiscard]] std::int32_t GetYieldChange() const;

    void SetImprovementType(const char * improvementType);
    void SetYieldType(const char * yieldType);
    Improvement_YieldChange();
    ~Improvement_YieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

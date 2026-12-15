#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_BonusYieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_BonusYieldChange{};
    std::int32_t m_Id{};
    std::string m_ImprovementType{};
    std::string m_YieldType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Improvement* m_ImprovementReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBonusYieldChange(std::int32_t bonusYieldChange);
    void SetId(std::int32_t id);
    void SetImprovementReference(const Improvement* improvementReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] const Yield* GetYieldReference() const;

    [[nodiscard]] std::int32_t GetBonusYieldChange() const;

    void SetImprovementType(const char * improvementType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetYieldType(const char * yieldType);
    Improvement_BonusYieldChange();
    ~Improvement_BonusYieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

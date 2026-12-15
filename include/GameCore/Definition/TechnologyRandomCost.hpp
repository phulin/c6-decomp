#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class TechnologyRandomCost : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_Cost{};
    std::string m_TechnologyType{};
    const Technology* m_TechnologyReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetTechnologyReference(const Technology* technologyReference);

    void SetTechnologyType(const char* value);
    TechnologyRandomCost();

    [[nodiscard]] const Technology* GetTechnologyReference() const;

    [[nodiscard]] std::int32_t GetCost() const;
    void SetCost(std::int32_t value);
    void SetDatabaseRowId(std::int32_t value);

    ~TechnologyRandomCost() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

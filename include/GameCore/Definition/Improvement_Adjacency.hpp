#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_Adjacency : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_YieldChangeId{};
    const Adjacency_YieldChange* m_YieldChangeReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChangeReference(const Adjacency_YieldChange* yieldChangeReference);

    [[nodiscard]] const char* GetYieldChangeId() const;
    [[nodiscard]] const Adjacency_YieldChange* GetYieldChangeReference() const;

    void SetImprovementType(const char * improvementType);
    void SetYieldChangeId(const char * yieldChangeId);
    Improvement_Adjacency();
    ~Improvement_Adjacency() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

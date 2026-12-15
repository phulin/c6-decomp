#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_Remove : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_Yield{};
    std::string m_FeatureType{};
    std::string m_YieldType{};
    const Feature* m_FeatureReference{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYield(std::int32_t yield);
    void SetFeatureReference(const Feature* featureReference);
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] const Yield* GetYieldReference() const;

    [[nodiscard]] std::int32_t GetYield() const;

    void SetFeatureType(const char * featureType);
    void SetYieldType(const char * yieldType);
    Feature_Remove();
    ~Feature_Remove() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

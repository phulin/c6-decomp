#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_YieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};
    std::string m_FeatureType{};
    std::string m_YieldType{};
    const Yield* m_YieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChange(std::int32_t yieldChange);
    [[nodiscard]] const Yield* GetYieldReference() const;
    void SetYieldReference(const Yield* yieldReference);

    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const;
    [[nodiscard]] std::int32_t GetYieldChange() const;
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const;

    void SetFeatureType(const char * featureType);
    void SetYieldType(const char * yieldType);
    Feature_YieldChange();
    ~Feature_YieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

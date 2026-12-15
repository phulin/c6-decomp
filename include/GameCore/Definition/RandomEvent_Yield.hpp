#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Yield : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};
    std::int32_t m_Percentage{};
    std::optional<std::int32_t> m_Turn{};
    std::string m_FeatureType{};
    std::string m_RandomEventType{};
    std::string m_YieldType{};
    bool m_ReplaceFeature{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetAmount(std::int32_t amount);
    void SetPercentage(std::int32_t percentage);
    void SetIsReplaceFeature(bool replaceFeature);
    void SetTurn(const std::optional<std::int32_t>& turn);

    [[nodiscard]] std::optional<std::int32_t> GetTurn() const;
    [[nodiscard]] bool IsReplaceFeature() const;

    [[nodiscard]] std::int32_t GetAmount() const;
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const;
    [[nodiscard]] std::int32_t GetPercentage() const;
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const;

    void SetFeatureType(const char * featureType);
    void SetRandomEventType(const char * randomEventType);
    void SetYieldType(const char * yieldType);
    RandomEvent_Yield();
    ~RandomEvent_Yield() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Yield : public IProperties {
public:
    std::string m_FeatureType{};
    std::string m_RandomEventType{};
    std::uint32_t m_RandomEventTypeHash{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229d6c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2246220
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fae40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2246230
    void SetAmount(std::int32_t amount) { m_Amount = amount; }
    // Linux XP2 RVA 0x2246240
    void SetPercentage(std::int32_t percentage) { m_Percentage = percentage; }
    // Linux XP2 RVA 0x2246250
    void SetIsReplaceFeature(bool replaceFeature) { m_ReplaceFeature = replaceFeature; }
    // Linux XP2 RVA 0x2246260
    void SetTurn(const std::optional<std::int32_t>& turn) { m_Turn = turn; }

    std::optional<std::int32_t> m_Turn{};
    bool m_ReplaceFeature{};

    // Linux XP2 RVA 0x2974dd0
    [[nodiscard]] std::optional<std::int32_t> GetTurn() const { return m_Turn; }
    // Linux XP2 RVA 0x2974df0
    [[nodiscard]] bool IsReplaceFeature() const { return m_ReplaceFeature; }

    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};
    std::int32_t m_Percentage{};

    // Linux XP2 RVA 0x2974b20
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2974e00
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x2974b00
    [[nodiscard]] std::int32_t GetPercentage() const { return m_Percentage; }
    // Linux XP2 RVA 0x2974b10
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    void SetFeatureType(const char * featureType);
    void SetRandomEventType(const char * randomEventType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2246190
    static void Construct();
    // XP2 declaration 0x227f8c0
    // XP2 declaration 0x227f900
    void Destruct();
    // XP2 declaration 0x231dc00
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

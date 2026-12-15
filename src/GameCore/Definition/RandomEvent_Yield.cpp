#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209c80
void RandomEvent_Yield::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2209cc0
void RandomEvent_Yield::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209d00
void RandomEvent_Yield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2246190
RandomEvent_Yield::RandomEvent_Yield() = default;

// Linux XP2 RVA 0x227f8c0
// Linux XP2 RVA 0x227f900
RandomEvent_Yield::~RandomEvent_Yield() = default;

// Linux XP2 RVA 0x231dc00
void RandomEvent_Yield::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229d6c0
    [[nodiscard]] std::int32_t RandomEvent_Yield::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2246220
    void RandomEvent_Yield::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fae40
    void RandomEvent_Yield::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2246230
    void RandomEvent_Yield::SetAmount(std::int32_t amount) { m_Amount = amount; }

    // Linux XP2 RVA 0x2246240
    void RandomEvent_Yield::SetPercentage(std::int32_t percentage) { m_Percentage = percentage; }

    // Linux XP2 RVA 0x2246250
    void RandomEvent_Yield::SetIsReplaceFeature(bool replaceFeature) { m_ReplaceFeature = replaceFeature; }

    // Linux XP2 RVA 0x2246260
    void RandomEvent_Yield::SetTurn(const std::optional<std::int32_t>& turn) { m_Turn = turn; }

    // Linux XP2 RVA 0x2974dd0
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Yield::GetTurn() const { return m_Turn; }

    // Linux XP2 RVA 0x2974df0
    [[nodiscard]] bool RandomEvent_Yield::IsReplaceFeature() const { return m_ReplaceFeature; }

    // Linux XP2 RVA 0x2974b20
    [[nodiscard]] std::int32_t RandomEvent_Yield::GetAmount() const { return m_Amount; }

    // Linux XP2 RVA 0x2974e00
    [[nodiscard]] std::uint32_t RandomEvent_Yield::GetFeatureTypeHash() const { return m_FeatureTypeHash; }

    // Linux XP2 RVA 0x2974b00
    [[nodiscard]] std::int32_t RandomEvent_Yield::GetPercentage() const { return m_Percentage; }

    // Linux XP2 RVA 0x2974b10
    [[nodiscard]] std::uint32_t RandomEvent_Yield::GetYieldTypeHash() const { return m_YieldTypeHash; }

}

#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char* damageType) {
    m_DamageType = damageType ? damageType : "";
    m_DamageTypeHash = damageType ? GameCore::Utilities::MakeHash(damageType) : 0;
}

// Linux XP2 RVA 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245b00
RandomEvent_Damage::RandomEvent_Damage() = default;

// Linux XP2 RVA 0x227f590
// Linux XP2 RVA 0x227f5c0
RandomEvent_Damage::~RandomEvent_Damage() = default;

// Linux XP2 RVA 0x231da20
void RandomEvent_Damage::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229c890
    [[nodiscard]] std::int32_t RandomEvent_Damage::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2245b80
    void RandomEvent_Damage::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f9040
    void RandomEvent_Damage::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2245b90
    void RandomEvent_Damage::SetCoastalLowlandPercentage(const std::optional<std::int32_t>& coastalLowlandPercentage) { m_CoastalLowlandPercentage = coastalLowlandPercentage; }

    // Linux XP2 RVA 0x2245ba0
    void RandomEvent_Damage::SetExtraRangePercentage(std::int32_t extraRangePercentage) { m_ExtraRangePercentage = extraRangePercentage; }

    // Linux XP2 RVA 0x2245bb0
    void RandomEvent_Damage::SetFalloutDuration(std::int32_t falloutDuration) { m_FalloutDuration = falloutDuration; }

    // Linux XP2 RVA 0x2245bc0
    void RandomEvent_Damage::SetMaxHP(std::int32_t maxHP) { m_MaxHP = maxHP; }

    // Linux XP2 RVA 0x2245bd0
    void RandomEvent_Damage::SetMaxTurn(const std::optional<std::int32_t>& maxTurn) { m_MaxTurn = maxTurn; }

    // Linux XP2 RVA 0x2245be0
    void RandomEvent_Damage::SetMinHP(std::int32_t minHP) { m_MinHP = minHP; }

    // Linux XP2 RVA 0x2245bf0
    void RandomEvent_Damage::SetMinTurn(const std::optional<std::int32_t>& minTurn) { m_MinTurn = minTurn; }

    // Linux XP2 RVA 0x2245c00
    void RandomEvent_Damage::SetPercentage(std::int32_t percentage) { m_Percentage = percentage; }

    // Linux XP2 RVA 0x229da30
    void RandomEvent_Damage::SetRandomEventReference(const RandomEvent* randomEventReference) { m_RandomEventReference = randomEventReference; }

    // Linux XP2 RVA 0x2974a80
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Damage::GetCoastalLowlandPercentage() const { return m_CoastalLowlandPercentage; }

    // Linux XP2 RVA 0x2974a50
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Damage::GetMaxTurn() const { return m_MaxTurn; }

    // Linux XP2 RVA 0x2974a30
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Damage::GetMinTurn() const { return m_MinTurn; }

    // Linux XP2 RVA 0x2a13490
    [[nodiscard]] const RandomEvent* RandomEvent_Damage::GetRandomEventReference() const { return m_RandomEventReference; }

    // Linux XP2 RVA 0x2974aa0
    [[nodiscard]] std::uint32_t RandomEvent_Damage::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2a133e0
    [[nodiscard]] std::uint32_t RandomEvent_Damage::GetDamageTypeHash() const { return m_DamageTypeHash; }

    // Linux XP2 RVA 0x2dd94d0
    [[nodiscard]] std::int32_t RandomEvent_Damage::GetExtraRangePercentage() const { return m_ExtraRangePercentage; }

    // Linux XP2 RVA 0x2a134a0
    [[nodiscard]] std::int32_t RandomEvent_Damage::GetFalloutDuration() const { return m_FalloutDuration; }

    // Linux XP2 RVA 0x2a13430
    [[nodiscard]] std::int32_t RandomEvent_Damage::GetMaxHP() const { return m_MaxHP; }

    // Linux XP2 RVA 0x2a13420
    [[nodiscard]] std::int32_t RandomEvent_Damage::GetMinHP() const { return m_MinHP; }

    // Linux XP2 RVA 0x2974a70
    [[nodiscard]] std::int32_t RandomEvent_Damage::GetPercentage() const { return m_Percentage; }

    // Linux XP2 RVA 0x2a13410
    [[nodiscard]] std::uint32_t RandomEvent_Damage::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Damage : public IProperties {
public:
    std::string m_DamageType{};
    std::string m_RandomEventType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x229c890
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2245b80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f9040
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2245b90
    void SetCoastalLowlandPercentage(const std::optional<std::int32_t>& coastalLowlandPercentage) { m_CoastalLowlandPercentage = coastalLowlandPercentage; }
    // Linux XP2 RVA 0x2245ba0
    void SetExtraRangePercentage(std::int32_t extraRangePercentage) { m_ExtraRangePercentage = extraRangePercentage; }
    // Linux XP2 RVA 0x2245bb0
    void SetFalloutDuration(std::int32_t falloutDuration) { m_FalloutDuration = falloutDuration; }
    // Linux XP2 RVA 0x2245bc0
    void SetMaxHP(std::int32_t maxHP) { m_MaxHP = maxHP; }
    // Linux XP2 RVA 0x2245bd0
    void SetMaxTurn(const std::optional<std::int32_t>& maxTurn) { m_MaxTurn = maxTurn; }
    // Linux XP2 RVA 0x2245be0
    void SetMinHP(std::int32_t minHP) { m_MinHP = minHP; }
    // Linux XP2 RVA 0x2245bf0
    void SetMinTurn(const std::optional<std::int32_t>& minTurn) { m_MinTurn = minTurn; }
    // Linux XP2 RVA 0x2245c00
    void SetPercentage(std::int32_t percentage) { m_Percentage = percentage; }
    // Linux XP2 RVA 0x229da30
    void SetRandomEventReference(const RandomEvent* randomEventReference) { m_RandomEventReference = randomEventReference; }

    std::optional<std::int32_t> m_CoastalLowlandPercentage{};
    std::optional<std::int32_t> m_MaxTurn{};
    std::optional<std::int32_t> m_MinTurn{};
    const RandomEvent* m_RandomEventReference{};

    // Linux XP2 RVA 0x2974a80
    [[nodiscard]] std::optional<std::int32_t> GetCoastalLowlandPercentage() const { return m_CoastalLowlandPercentage; }
    // Linux XP2 RVA 0x2974a50
    [[nodiscard]] std::optional<std::int32_t> GetMaxTurn() const { return m_MaxTurn; }
    // Linux XP2 RVA 0x2974a30
    [[nodiscard]] std::optional<std::int32_t> GetMinTurn() const { return m_MinTurn; }
    // Linux XP2 RVA 0x2a13490
    [[nodiscard]] const RandomEvent* GetRandomEventReference() const { return m_RandomEventReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DamageTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::int32_t m_ExtraRangePercentage{};
    std::int32_t m_FalloutDuration{};
    std::int32_t m_MaxHP{};
    std::int32_t m_MinHP{};
    std::int32_t m_Percentage{};

    // Linux XP2 RVA 0x2974aa0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2a133e0
    [[nodiscard]] std::uint32_t GetDamageTypeHash() const { return m_DamageTypeHash; }
    // Linux XP2 RVA 0x2dd94d0
    [[nodiscard]] std::int32_t GetExtraRangePercentage() const { return m_ExtraRangePercentage; }
    // Linux XP2 RVA 0x2a134a0
    [[nodiscard]] std::int32_t GetFalloutDuration() const { return m_FalloutDuration; }
    // Linux XP2 RVA 0x2a13430
    [[nodiscard]] std::int32_t GetMaxHP() const { return m_MaxHP; }
    // Linux XP2 RVA 0x2a13420
    [[nodiscard]] std::int32_t GetMinHP() const { return m_MinHP; }
    // Linux XP2 RVA 0x2974a70
    [[nodiscard]] std::int32_t GetPercentage() const { return m_Percentage; }
    // Linux XP2 RVA 0x2a13410
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    void SetDamageType(const char * damageType);
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245b00
    static void Construct();
    // XP2 declaration 0x227f590
    // XP2 declaration 0x227f5c0
    void Destruct();
    // XP2 declaration 0x231da20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

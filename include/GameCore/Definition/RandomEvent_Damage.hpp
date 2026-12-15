#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Damage : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DamageTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::int32_t m_ExtraRangePercentage{};
    std::int32_t m_FalloutDuration{};
    std::int32_t m_MaxHP{};
    std::int32_t m_MinHP{};
    std::int32_t m_Percentage{};
    std::optional<std::int32_t> m_CoastalLowlandPercentage{};
    std::optional<std::int32_t> m_MaxTurn{};
    std::optional<std::int32_t> m_MinTurn{};
    std::string m_DamageType{};
    std::string m_RandomEventType{};
    const RandomEvent* m_RandomEventReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetCoastalLowlandPercentage(const std::optional<std::int32_t>& coastalLowlandPercentage);
    void SetExtraRangePercentage(std::int32_t extraRangePercentage);
    void SetFalloutDuration(std::int32_t falloutDuration);
    void SetMaxHP(std::int32_t maxHP);
    void SetMaxTurn(const std::optional<std::int32_t>& maxTurn);
    void SetMinHP(std::int32_t minHP);
    void SetMinTurn(const std::optional<std::int32_t>& minTurn);
    void SetPercentage(std::int32_t percentage);
    void SetRandomEventReference(const RandomEvent* randomEventReference);

    [[nodiscard]] std::optional<std::int32_t> GetCoastalLowlandPercentage() const;
    [[nodiscard]] std::optional<std::int32_t> GetMaxTurn() const;
    [[nodiscard]] std::optional<std::int32_t> GetMinTurn() const;
    [[nodiscard]] const RandomEvent* GetRandomEventReference() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetDamageTypeHash() const;
    [[nodiscard]] std::int32_t GetExtraRangePercentage() const;
    [[nodiscard]] std::int32_t GetFalloutDuration() const;
    [[nodiscard]] std::int32_t GetMaxHP() const;
    [[nodiscard]] std::int32_t GetMinHP() const;
    [[nodiscard]] std::int32_t GetPercentage() const;
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const;

    void SetDamageType(const char * damageType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_Damage();
    ~RandomEvent_Damage() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

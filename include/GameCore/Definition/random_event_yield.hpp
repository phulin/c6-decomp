#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Yield : public IProperties {
public:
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

public:
    // XP2 declaration 0x2209c80
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2209cc0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209d00
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2246190
    static void Construct();
    // XP2 declaration 0x2246220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2246230
    void SetAmount(int32_t amount);
    // XP2 declaration 0x2246240
    void SetPercentage(int32_t percentage);
    // XP2 declaration 0x2246250
    void SetIsReplaceFeature(bool replaceFeature);
    // XP2 declaration 0x2246260
    // DWARF: void SetTurn(const GameCore::Optional<int> & turn);
    void SetTurn(const ::xp2::Type<"GameCore::Optional<int>"> & turn);
    // XP2 declaration 0x227f8c0
    // XP2 declaration 0x227f900
    void Destruct();
    // XP2 declaration 0x229d6c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fae40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dc00
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GameSpeed_Scaling : public IProperties {
public:
    std::string m_GameSpeedScalingType{};
    std::string m_GameSpeedType{};
    std::string m_ScalingType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GameSpeedScalingTypeHash{};

    // Linux XP2 RVA 0x2293b20
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22354e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ce8e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22cee10
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GameSpeedScalingTypeHash; }
    // Linux XP2 RVA 0x22354f0
    void SetDefaultCostMultiplier(std::int32_t defaultCostMultiplier) { m_DefaultCostMultiplier = defaultCostMultiplier; }
    // Linux XP2 RVA 0x2294480
    void SetGameSpeedDurationCollection(GameSpeed_DurationReferenceCollection&& gameSpeedDurationCollection) { m_GameSpeedDurationCollection = std::move(gameSpeedDurationCollection); }

    DefinitionReferenceCollection<GameSpeed_Duration> m_GameSpeedDurationCollection{};

    // Linux XP2 RVA 0x2be59d0
    [[nodiscard]] const DefinitionReferenceCollection<GameSpeed_Duration>& GetGameSpeedDurationCollection() const { return m_GameSpeedDurationCollection; }

    std::uint32_t m_ScalingTypeHash{};
    std::int32_t m_DefaultCostMultiplier{};

    // Linux XP2 RVA 0x2be5a20
    [[nodiscard]] std::int32_t GetDefaultCostMultiplier() const { return m_DefaultCostMultiplier; }
    // Linux XP2 RVA 0x2be59c0
    [[nodiscard]] std::uint32_t GetScalingTypeHash() const { return m_ScalingTypeHash; }

    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    void SetGameSpeedType(const char * gameSpeedType);
    void SetScalingType(const char * scalingType);
    // XP2 declaration 0x2235450
    static void Construct();
    // XP2 declaration 0x227c230
    // XP2 declaration 0x227c270
    void Destruct();
    // XP2 declaration 0x231c150
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

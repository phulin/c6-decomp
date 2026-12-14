#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Scaling : public IProperties {
public:
    DefinitionReferenceCollection<GameSpeed_Duration> m_GameSpeedDurationCollection{};

    // Linux XP2 RVA 0x2be59d0
    [[nodiscard]] const DefinitionReferenceCollection<GameSpeed_Duration>& GetGameSpeedDurationCollection() const { return m_GameSpeedDurationCollection; }

    std::uint32_t m_ScalingTypeHash{};
    std::int32_t m_DefaultCostMultiplier{};

    // Linux XP2 RVA 0x2be5a20
    [[nodiscard]] std::int32_t GetDefaultCostMultiplier() const { return m_DefaultCostMultiplier; }
    // Linux XP2 RVA 0x2be59c0
    [[nodiscard]] std::uint32_t GetScalingTypeHash() const { return m_ScalingTypeHash; }

public:
    // XP2 declaration 0x21f9e20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // XP2 declaration 0x21f9e60
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x21f9e80
    void SetScalingType(const char * scalingType);
    // XP2 declaration 0x2235450
    static void Construct();
    // XP2 declaration 0x22354e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22354f0
    void SetDefaultCostMultiplier(int32_t defaultCostMultiplier);
    // XP2 declaration 0x227c230
    // XP2 declaration 0x227c270
    void Destruct();
    // XP2 declaration 0x2293b20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294480
    void SetGameSpeedDurationCollection(GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
    // XP2 declaration 0x22ce8e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22cee10
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c150
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c180
    const char * GetTypeName() const;
};
}

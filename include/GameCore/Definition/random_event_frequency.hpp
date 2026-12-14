#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Frequency : public IProperties {
public:
    float m_OccurrencesPerGame{};

    // Linux XP2 RVA 0x29aabb0
    [[nodiscard]] float GetOccurrencesPerGame() const { return m_OccurrencesPerGame; }

    std::uint32_t m_RealismSettingTypeHash{};

    // Linux XP2 RVA 0x29aaba0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

public:
    // XP2 declaration 0x2209230
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209270
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x2245df0
    static void Construct();
    // XP2 declaration 0x2245e50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2245e60
    void SetOccurrencesPerGame(float occurrencesPerGame);
    // XP2 declaration 0x227f680
    // XP2 declaration 0x227f6b0
    void Destruct();
    // XP2 declaration 0x229cc10
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22f9940
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Frequency : public IProperties {
public:
    std::string m_RandomEventType{};
    std::uint32_t m_RandomEventTypeHash{};
    std::string m_RealismSettingType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229cc10
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2245e50
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f9940
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2245e60
    void SetOccurrencesPerGame(float occurrencesPerGame) { m_OccurrencesPerGame = occurrencesPerGame; }

    float m_OccurrencesPerGame{};

    // Linux XP2 RVA 0x29aabb0
    [[nodiscard]] float GetOccurrencesPerGame() const { return m_OccurrencesPerGame; }

    std::uint32_t m_RealismSettingTypeHash{};

    // Linux XP2 RVA 0x29aaba0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

    void SetRandomEventType(const char * randomEventType);
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x2245df0
    static void Construct();
    // XP2 declaration 0x227f680
    // XP2 declaration 0x227f6b0
    void Destruct();
    // XP2 declaration 0x231dab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_ImprovementPlacement : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::string m_ImprovementType{};
    std::string m_RandomEventType{};

    // Linux XP2 RVA 0x2245ed0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f9c40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2974e50
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }
    // Linux XP2 RVA 0x2974e40
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    void SetImprovementType(const char * improvementType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_ImprovementPlacement();
    ~RandomEvent_ImprovementPlacement() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

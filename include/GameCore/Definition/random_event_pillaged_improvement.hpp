#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_PillagedImprovement : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_RandomEventType{};

    // Linux XP2 RVA 0x229cfc0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2246110
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fa840
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x29740b0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }

    void SetImprovementType(const char * improvementType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_PillagedImprovement();
    ~RandomEvent_PillagedImprovement() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

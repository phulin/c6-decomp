#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_PillagedImprovement : public IProperties {
public:
    std::string m_RandomEventType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229cfc0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2246110
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fa840
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::string m_ImprovementType{};

    // Linux XP2 RVA 0x29740b0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }

    void SetImprovementType(const char * improvementType);
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x22460b0
    static void Construct();
    // XP2 declaration 0x227f820
    // XP2 declaration 0x227f850
    void Destruct();
    // XP2 declaration 0x231dba0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

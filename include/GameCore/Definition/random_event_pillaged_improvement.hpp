#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedImprovement : public IProperties {
public:
    std::string m_ImprovementType{};

    // Linux XP2 RVA 0x29740b0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }

public:
    // XP2 declaration 0x2209a40
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2209a60
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x22460b0
    static void Construct();
    // XP2 declaration 0x2246110
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f820
    // XP2 declaration 0x227f850
    void Destruct();
    // XP2 declaration 0x229cfc0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fa840
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dba0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

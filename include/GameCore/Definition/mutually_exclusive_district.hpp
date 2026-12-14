#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class MutuallyExclusiveDistrict : public IProperties {
public:
    const District* m_MutuallyExclusiveDistrictReference{};

    // Linux XP2 RVA 0x285fcd0
    [[nodiscard]] const District* GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

public:
    // XP2 declaration 0x2203620
    void SetDistrict(const char * district);
    // XP2 declaration 0x2203640
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    // XP2 declaration 0x223f760
    static void Construct();
    // XP2 declaration 0x223f7c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e1d0
    // XP2 declaration 0x227e200
    void Destruct();
    // XP2 declaration 0x228eb40
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299eb0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2299ee0
    void SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x22e8b30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d0e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

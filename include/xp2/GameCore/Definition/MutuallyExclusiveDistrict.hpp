#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class MutuallyExclusiveDistrict : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203620
    void SetDistrict(const char * district);
    // XP2 declaration 0x2203640
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    // XP2 declaration 0x223f760
    MutuallyExclusiveDistrict();
    // XP2 declaration 0x223f7c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e1d0
    // XP2 declaration 0x227e200
    virtual ~MutuallyExclusiveDistrict();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_District;  // 0x18
    String::Basic m_MutuallyExclusiveDistrict;  // 0x20
    const GameCore::Definition::District * m_DistrictReference;  // 0x28
    const GameCore::Definition::District * m_MutuallyExclusiveDistrictReference;  // 0x30
};

} // namespace xp2::GameCore::Definition

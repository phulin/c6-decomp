#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_MODE : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200150
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223c050
    Improvement_MODE();
    // XP2 declaration 0x223c090
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223c0a0
    void SetIsCorporation(bool corporation);
    // XP2 declaration 0x223c0b0
    void SetIsIndustry(bool industry);
    // XP2 declaration 0x227d720
    // XP2 declaration 0x227d750
    virtual ~Improvement_MODE();
    // XP2 declaration 0x22de9b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cab0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cae0
    const char * GetTypeName() const;
    // XP2 declaration 0x264cab0
    bool IsCorporation() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ImprovementTypeHash;  // 0x18
    String::Basic m_ImprovementType;  // 0x20
    bool m_Corporation;  // 0x28
    bool m_Industry;  // 0x28
};

} // namespace xp2::GameCore::Definition

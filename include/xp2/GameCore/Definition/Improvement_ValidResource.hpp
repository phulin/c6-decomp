#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidResource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200b40
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200b60
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x223ce80
    Improvement_ValidResource();
    // XP2 declaration 0x223cee0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223cef0
    void SetIsMustRemoveFeature(bool mustRemoveFeature);
    // XP2 declaration 0x227d920
    // XP2 declaration 0x227d950
    virtual ~Improvement_ValidResource();
    // XP2 declaration 0x2298320
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298e90
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298ec0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22e05f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    bool m_MustRemoveFeature;  // 0x28
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x30
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

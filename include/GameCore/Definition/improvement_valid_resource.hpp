#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidResource : public IProperties {
public:
    bool m_MustRemoveFeature{};
    const Improvement* m_ImprovementReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2194ca0
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x21d5f50
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }
    // Linux XP2 RVA 0x21d5f60
    [[nodiscard]] bool IsMustRemoveFeature() const { return m_MustRemoveFeature; }

public:
    // XP2 declaration 0x2200b40
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200b60
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x223ce80
    static void Construct();
    // XP2 declaration 0x223cee0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223cef0
    void SetIsMustRemoveFeature(bool mustRemoveFeature);
    // XP2 declaration 0x227d920
    // XP2 declaration 0x227d950
    void Destruct();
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
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidAdjacentResource : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e430
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

public:
    // XP2 declaration 0x2200540
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200560
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x223c470
    static void Construct();
    // XP2 declaration 0x223c4d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d7d0
    // XP2 declaration 0x227d800
    void Destruct();
    // XP2 declaration 0x2297870
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298c80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298cb0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22df9f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeature : public IProperties {
public:
    const Feature* m_FeatureReference{};

    // Linux XP2 RVA 0x2a3e4a0
    [[nodiscard]] const Feature* GetFeatureReference() const { return m_FeatureReference; }

public:
    // XP2 declaration 0x2200030
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2200050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223bde0
    static void Construct();
    // XP2 declaration 0x223be40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d6d0
    // XP2 declaration 0x227d700
    void Destruct();
    // XP2 declaration 0x2297430
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298b50
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2298b80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x22de690
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

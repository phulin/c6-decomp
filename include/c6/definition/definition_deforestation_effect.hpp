#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DeforestationEffect : public IProperties {
public:
    float m_MaxAverageDeforestation{};

    // Linux XP2 RVA 0x29743d0
    [[nodiscard]] float GetMaxAverageDeforestation() const { return m_MaxAverageDeforestation; }

    std::int32_t m_CO2PercentModifier{};

    // Linux XP2 RVA 0x29743e0
    [[nodiscard]] std::int32_t GetCO2PercentModifier() const { return m_CO2PercentModifier; }

#if 0 // XP2 scaffold
// GameCore::Definition::DeforestationEffect
    // XP2 declaration 0x222b6a0
    DeforestationEffect();
    // XP2 declaration 0x227a530
    // XP2 declaration 0x227a560
    virtual ~DeforestationEffect();  // virtual slot 0
    // No separate body
    DeforestationEffect(const GameCore::Definition::DeforestationEffect &);
    // No separate body
    DeforestationEffect(GameCore::Definition::DeforestationEffect &&);
    // No separate body
    GameCore::Definition::DeforestationEffect & operator=(const GameCore::Definition::DeforestationEffect &);
    // No separate body
    GameCore::Definition::DeforestationEffect & operator=(GameCore::Definition::DeforestationEffect &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b700
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295e640
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bc320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bc850
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b6f0
    const char * GetTypeName() const;
    // XP2 declaration 0x222b710
    void SetCO2PercentModifier(int32 cO2PercentModifier);
    // No separate body
    const char * GetDeforestationEffectType() const;
    // No separate body
    uint32 GetDeforestationEffectTypeHash() const;
    // XP2 declaration 0x21f1f20
    void SetDeforestationEffectType(const char * deforestationEffectType);
    // XP2 declaration 0x222b720
    void SetMaxAverageDeforestation(float maxAverageDeforestation);
    // XP2 declaration 0x295e7b0
    const char * GetName() const;
    // XP2 declaration 0x21f1f60
    void SetName(const char * name);
    // XP2 declaration 0x231b6c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_DeforestationEffectTypeHash;  // offset 0x18
    String::Basic m_DeforestationEffectType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Name;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DeforestationEffectCollectionBuilder
namespace GameCore::Definition {
class DeforestationEffectCollectionBuilder {
public:
    // XP2 declaration 0x21f1fc0
    static GameCore::Definition::DeforestationEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f20c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f20d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

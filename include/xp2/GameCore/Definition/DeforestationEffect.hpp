#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DeforestationEffect : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f1f20
    void SetDeforestationEffectType(const char * deforestationEffectType);
    // XP2 declaration 0x21f1f60
    void SetName(const char * name);
    // XP2 declaration 0x222b6a0
    DeforestationEffect();
    // XP2 declaration 0x222b700
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b710
    void SetCO2PercentModifier(int32_t cO2PercentModifier);
    // XP2 declaration 0x222b720
    void SetMaxAverageDeforestation(float maxAverageDeforestation);
    // XP2 declaration 0x227a530
    // XP2 declaration 0x227a560
    virtual ~DeforestationEffect();
    // XP2 declaration 0x22bc320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22bc850
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231b6c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b6f0
    const char * GetTypeName() const;
    // XP2 declaration 0x295e640
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x295e7b0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DeforestationEffectTypeHash;  // 0x18
    int32_t m_CO2PercentModifier;  // 0x1c
    float m_MaxAverageDeforestation;  // 0x20
    String::Basic m_DeforestationEffectType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x30
};

} // namespace xp2::GameCore::Definition

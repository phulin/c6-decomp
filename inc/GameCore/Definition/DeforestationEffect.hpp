#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class DeforestationEffect final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DeforestationEffectTypeHash;
    int32 m_CO2PercentModifier;
    float m_MaxAverageDeforestation;
    ::String::Basic m_DeforestationEffectType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
public:
    // XP2 declaration 0x222b6a0
    DeforestationEffect() = default;
    // XP2 declaration 0x227a530
    // XP2 declaration 0x227a560
    virtual ~DeforestationEffect();
    DeforestationEffect(const GameCore::Definition::DeforestationEffect &);
    DeforestationEffect(GameCore::Definition::DeforestationEffect &&);
    GameCore::Definition::DeforestationEffect & operator=(const GameCore::Definition::DeforestationEffect &);
    GameCore::Definition::DeforestationEffect & operator=(GameCore::Definition::DeforestationEffect &&);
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
    // XP2 declaration 0x29743e0
    int32 GetCO2PercentModifier() const;
    // XP2 declaration 0x222b710
    void SetCO2PercentModifier(int32 cO2PercentModifier);
    const char * GetDeforestationEffectType() const;
    uint32 GetDeforestationEffectTypeHash() const;
    // XP2 declaration 0x21f1f20
    void SetDeforestationEffectType(const char * deforestationEffectType);
    // XP2 declaration 0x29743d0
    float GetMaxAverageDeforestation() const;
    // XP2 declaration 0x222b720
    void SetMaxAverageDeforestation(float maxAverageDeforestation);
    // XP2 declaration 0x295e7b0
    const char * GetName() const;
    // XP2 declaration 0x21f1f60
    void SetName(const char * name);
    // XP2 declaration 0x231b6c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

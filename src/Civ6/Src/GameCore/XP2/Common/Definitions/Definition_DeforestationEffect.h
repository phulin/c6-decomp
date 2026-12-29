#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DeforestationEffect; }

namespace GameCore::Definition {

class DeforestationEffectCollectionBuilder {
public:
    // XP2 declaration 0x21f1fc0
    static GameCore::Definition::DeforestationEffect * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f20c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f20d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DeforestationEffect::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DeforestationEffect::SetCO2PercentModifier(int32 cO2PercentModifier) {
    this->m_CO2PercentModifier = cO2PercentModifier;
}
inline void GameCore::Definition::DeforestationEffect::SetMaxAverageDeforestation(float maxAverageDeforestation) {
    this->m_MaxAverageDeforestation = maxAverageDeforestation;
}
inline void GameCore::Definition::DeforestationEffect::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DeforestationEffect::GetTypeHash() const {
    return m_DeforestationEffectTypeHash;
}
inline uint32 GameCore::Definition::DeforestationEffect::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline float GameCore::Definition::DeforestationEffect::GetMaxAverageDeforestation() const {
    return m_MaxAverageDeforestation;
}
inline int32 GameCore::Definition::DeforestationEffect::GetCO2PercentModifier() const {
    return m_CO2PercentModifier;
}
namespace GameCore::Definition {
inline void DeforestationEffect::SetDeforestationEffectType(const char * deforestationEffectType) {
    if (deforestationEffectType) {
        m_DeforestationEffectType = deforestationEffectType;
        m_DeforestationEffectTypeHash = GameCore::Utilities::MakeHash(deforestationEffectType);
    } else {
        m_DeforestationEffectType.Empty();
        m_DeforestationEffectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DeforestationEffect::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DeforestationEffect::GetTypeName() const {
    return m_DeforestationEffectType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DeforestationEffect::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}

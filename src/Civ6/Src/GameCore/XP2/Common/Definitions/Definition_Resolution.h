#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Resolution final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResolutionTypeHash;
    uint32 m_TargetKindHash;
    uint32 m_AITargetChooserHash;
    uint32 m_EarliestEraHash;
    uint32 m_LatestEraHash;
    ::String::Basic m_Name;
    ::String::Basic m_ResolutionType;
    ::String::Basic m_TargetKind;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AILuaTargetChooser;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AITargetChooser;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EarliestEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Effect1Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Effect2Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LatestEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ValidationLua;
    bool m_InjectionOnly : 1;
    GameCore::Definition::CongressAiChangeReferenceCollection m_AiChangeCollectionReference;
    GameCore::Definition::ResolutionEffectReferenceCollection m_Effects;
public:
    // XP2 declaration 0x226b060
    Resolution() = default;
    // XP2 declaration 0x227f9e0
    // XP2 declaration 0x227fa80
    Resolution(const GameCore::Definition::Resolution &);
    Resolution(GameCore::Definition::Resolution &&);
    GameCore::Definition::Resolution & operator=(const GameCore::Definition::Resolution &);
    GameCore::Definition::Resolution & operator=(GameCore::Definition::Resolution &&);
    // XP2 declaration 0x210e420
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226b1e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x203c6b0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fc1a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203c670
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231dd20
    const char * GetTypeName() const;
    const char * GetAILuaTargetChooser() const;
    // XP2 declaration 0x2214980
    void SetAILuaTargetChooser(const char * aILuaTargetChooser);
    const char * GetAITargetChooser() const;
    // XP2 declaration 0x2037af0
    uint32 GetAITargetChooserHash() const;
    // XP2 declaration 0x22149e0
    void SetAITargetChooser(const char * aITargetChooser);
    // XP2 declaration 0x2c4f1e0
    const char * GetEarliestEra() const;
    // XP2 declaration 0x2c4f210
    uint32 GetEarliestEraHash() const;
    // XP2 declaration 0x2214a60
    void SetEarliestEra(const char * earliestEra);
    // XP2 declaration 0x280cd60
    const char * GetEffect1Description() const;
    // XP2 declaration 0x2214ae0
    void SetEffect1Description(const char * effect1Description);
    // XP2 declaration 0x280cd90
    const char * GetEffect2Description() const;
    // XP2 declaration 0x2214b40
    void SetEffect2Description(const char * effect2Description);
    // XP2 declaration 0x2c4f380
    bool IsInjectionOnly() const;
    // XP2 declaration 0x226b1f0
    void SetIsInjectionOnly(bool injectionOnly);
    // XP2 declaration 0x2c4f220
    const char * GetLatestEra() const;
    // XP2 declaration 0x2c4f250
    uint32 GetLatestEraHash() const;
    // XP2 declaration 0x2214bb0
    void SetLatestEra(const char * latestEra);
    // XP2 declaration 0x295e110
    const char * GetName() const;
    // XP2 declaration 0x2214c30
    void SetName(const char * name);
    // XP2 declaration 0x2104310
    const char * GetResolutionType() const;
    // XP2 declaration 0x280cd30
    uint32 GetResolutionTypeHash() const;
    // XP2 declaration 0x2214c50
    void SetResolutionType(const char * resolutionType);
    const char * GetTargetKind() const;
    // XP2 declaration 0x2038950
    uint32 GetTargetKindHash() const;
    // XP2 declaration 0x2214c90
    void SetTargetKind(const char * targetKind);
    // XP2 declaration 0x2c5f5f0
    const char * GetValidationLua() const;
    // XP2 declaration 0x2214cd0
    void SetValidationLua(const char * validationLua);
    const GameCore::Definition::CongressAiChangeReferenceCollection & GetAiChangeCollectionReference() const;
    // XP2 declaration 0x231f4e0
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    // XP2 declaration 0x242c460
    const GameCore::Definition::ResolutionEffectReferenceCollection & GetEffects() const;
    // XP2 declaration 0x231f7d0
    void SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects);
    // XP2 declaration 0x231dcf0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resolution; }

namespace GameCore::Definition {

class ResolutionCollectionBuilder {
public:
    // XP2 declaration 0x2214d40
    static GameCore::Definition::Resolution * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215010
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x203c6b0
inline uint32 Resolution::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x242c460
inline const ResolutionEffectReferenceCollection & Resolution::GetEffects() const {
    return m_Effects;
}

// Linux XP2 RVA 0x203c670
inline uint32 Resolution::GetTypeHash() const {
    return m_ResolutionTypeHash;
}

// Linux XP2 RVA 0x2c4f380
inline bool Resolution::IsInjectionOnly() const {
    return m_InjectionOnly;
}

// Linux XP2 RVA 0x2104310
inline const char * Resolution::GetResolutionType() const {
    return m_ResolutionType.c_str();
}

// Linux XP2 RVA 0x2c5f5f0
inline const char * Resolution::GetValidationLua() const {
    return m_ValidationLua.IsValid() ? m_ValidationLua.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2037af0
inline uint32 Resolution::GetAITargetChooserHash() const {
    return m_AITargetChooserHash;
}

// Linux XP2 RVA 0x2038950
inline uint32 Resolution::GetTargetKindHash() const {
    return m_TargetKindHash;
}

// Linux XP2 RVA 0x280cd30
inline uint32 Resolution::GetResolutionTypeHash() const {
    return m_ResolutionTypeHash;
}

inline int32 Resolution::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Resolution::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Resolution::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline const char * Resolution::GetTypeName() const {
    return m_ResolutionType.c_str();
}
}
namespace GameCore::Definition {
inline void Resolution::SetIsInjectionOnly(bool injectionOnly) {
    m_InjectionOnly = injectionOnly;
}
}
namespace GameCore::Definition {
inline const char * Resolution::GetName() const {
    return m_Name.c_str();
}
}

namespace GameCore::Definition {
inline void Resolution::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    m_AiChangeCollectionReference = std::move(aiChangeCollectionReference);
}
}
namespace GameCore::Definition {
inline void Resolution::SetEffects(ResolutionEffectReferenceCollection && effects) {
    m_Effects = std::move(effects);
}
}
namespace GameCore::Definition {
inline void Resolution::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

#include "CivTech/Libs/String/Common/String_Base.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2c4f1e0
inline const char * Resolution::GetEarliestEra() const {
    return m_EarliestEra.IsValid() ? m_EarliestEra.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f210
inline uint32 Resolution::GetEarliestEraHash() const {
    return m_EarliestEraHash;
}

// Linux XP2 RVA 0x2c4f220
inline const char * Resolution::GetLatestEra() const {
    return m_LatestEra.IsValid() ? m_LatestEra.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f250
inline uint32 Resolution::GetLatestEraHash() const {
    return m_LatestEraHash;
}

// Linux XP2 RVA 0x280cd60
inline const char * Resolution::GetEffect1Description() const {
    return m_Effect1Description.IsValid() ? m_Effect1Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x280cd90
inline const char * Resolution::GetEffect2Description() const {
    return m_Effect2Description.IsValid() ? m_Effect2Description.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22118d0
void ResolveReferences_ResolutionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & resolution, const GameCore::Definition::CongressAiChangeCollection & congressAiChangeDefinitions);
// XP2 declaration 0x22118e0
void ResolveReferences_ResolutionEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & resolution, const GameCore::Definition::ResolutionEffectCollection & resolutionEffectDefinitions);

} // namespace GameCore::Definition

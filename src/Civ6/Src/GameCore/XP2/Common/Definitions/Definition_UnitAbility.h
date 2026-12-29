#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class UnitAbility final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_UnitAbilityTypeHash;
    ::String::Basic m_UnitAbilityType;
    bool m_Inactive : 1;
    bool m_Permanent : 1;
    bool m_ShowFloatTextWhenEarned : 1;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Definition::UnitAbilityModifierReferenceCollection m_UnitAbilityModifierCollection;
public:
    // XP2 declaration 0x2275210
    UnitAbility() = default;
    // XP2 declaration 0x2281450
    // XP2 declaration 0x2281490
    UnitAbility(const GameCore::Definition::UnitAbility &);
    UnitAbility(GameCore::Definition::UnitAbility &&);
    GameCore::Definition::UnitAbility & operator=(const GameCore::Definition::UnitAbility &);
    GameCore::Definition::UnitAbility & operator=(GameCore::Definition::UnitAbility &&);
    // XP2 declaration 0x23249a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22752a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e3340
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2311d60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2312290
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e3330
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x221c1a0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c2c5e0
    bool IsInactive() const;
    // XP2 declaration 0x22752b0
    void SetIsInactive(bool inactive);
    // XP2 declaration 0x295b9e0
    const char * GetName() const;
    // XP2 declaration 0x221c200
    void SetName(const char * name);
    // XP2 declaration 0x2d81980
    bool IsPermanent() const;
    // XP2 declaration 0x22752c0
    void SetIsPermanent(bool permanent);
    bool IsShowFloatTextWhenEarned() const;
    // XP2 declaration 0x22752d0
    void SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned);
    // XP2 declaration 0x242f970
    const char * GetUnitAbilityType() const;
    uint32 GetUnitAbilityTypeHash() const;
    // XP2 declaration 0x221c260
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x20dfbb0
    const GameCore::Definition::UnitAbilityModifierReferenceCollection & GetUnitAbilityModifierCollection() const;
    // XP2 declaration 0x2324c80
    void SetUnitAbilityModifierCollection(GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
    // XP2 declaration 0x231ee70
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAbility; }

namespace GameCore::Definition {

class UnitAbilityCollectionBuilder {
public:
    // XP2 declaration 0x221c2a0
    static GameCore::Definition::UnitAbility * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c400
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c410
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20e3340
inline uint32 UnitAbility::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20dfbb0
inline const UnitAbilityModifierReferenceCollection & UnitAbility::GetUnitAbilityModifierCollection() const {
    return m_UnitAbilityModifierCollection;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::UnitAbility::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAbility::SetIsInactive(bool inactive) {
    this->m_Inactive = inactive;
}
inline void GameCore::Definition::UnitAbility::SetIsPermanent(bool permanent) {
    this->m_Permanent = permanent;
}
inline void GameCore::Definition::UnitAbility::SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) {
    this->m_ShowFloatTextWhenEarned = showFloatTextWhenEarned;
}
inline void GameCore::Definition::UnitAbility::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitAbility::GetTypeHash() const {
    return m_UnitAbilityTypeHash;
}
inline int32 GameCore::Definition::UnitAbility::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::UnitAbility::IsInactive() const {
    return m_Inactive;
}
namespace GameCore::Definition {
inline const char * UnitAbility::GetTypeName() const { return m_UnitAbilityType.c_str(); }
}

namespace GameCore::Definition {
inline void UnitAbility::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitAbility::GetUnitAbilityType() const { return m_UnitAbilityType.c_str(); }
}
namespace GameCore::Definition {
inline const char * UnitAbility::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void UnitAbility::SetUnitAbilityModifierCollection(UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    m_UnitAbilityModifierCollection = std::move(unitAbilityModifierCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d81980
inline bool UnitAbility::IsPermanent() const {
    return m_Permanent;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2211fb0
void ResolveReferences_UnitAbilityUnitAbilityModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAbilityCollection & unitAbility, const GameCore::Definition::UnitAbilityModifierCollection & unitAbilityModifierDefinitions);

} // namespace GameCore::Definition

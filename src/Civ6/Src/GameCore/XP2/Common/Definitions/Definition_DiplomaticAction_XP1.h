#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Alliance; }
namespace GameCore::Definition { class CommemorationType; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticAction_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DiplomaticActionTypeHash;
    ::String::Basic m_DiplomaticActionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AllianceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiresGoldenAgeCommemorationType;
    bool m_RequiresAllianceSoonToEnd : 1;
    bool m_RequiresBrokenPromise : 1;
    bool m_RequiresDifferentLateGovernment : 1;
    const GameCore::Definition::Alliance * m_AllianceReference;
    const GameCore::Definition::CommemorationType * m_RequiresGoldenAgeCommemorationTypeReference;
public:
    // XP2 declaration 0x222c2c0
    DiplomaticAction_XP1() = default;
    // XP2 declaration 0x227a720
    // XP2 declaration 0x227a760
    DiplomaticAction_XP1(const GameCore::Definition::DiplomaticAction_XP1 &);
    DiplomaticAction_XP1(GameCore::Definition::DiplomaticAction_XP1 &&);
    GameCore::Definition::DiplomaticAction_XP1 & operator=(const GameCore::Definition::DiplomaticAction_XP1 &);
    GameCore::Definition::DiplomaticAction_XP1 & operator=(GameCore::Definition::DiplomaticAction_XP1 &&);
    // XP2 declaration 0x228c090
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222c340
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22be3a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x208edf0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b830
    const char * GetTypeName() const;
    // XP2 declaration 0x2ab7000
    const char * GetAllianceType() const;
    // XP2 declaration 0x21f2d40
    void SetAllianceType(const char * allianceType);
    const char * GetDiplomaticActionType() const;
    uint32 GetDiplomaticActionTypeHash() const;
    // XP2 declaration 0x21f2da0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x2ab6ff0
    bool IsRequiresAllianceSoonToEnd() const;
    // XP2 declaration 0x222c350
    void SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd);
    bool IsRequiresBrokenPromise() const;
    // XP2 declaration 0x222c360
    void SetIsRequiresBrokenPromise(bool requiresBrokenPromise);
    bool IsRequiresDifferentLateGovernment() const;
    // XP2 declaration 0x222c370
    void SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment);
    const char * GetRequiresGoldenAgeCommemorationType() const;
    // XP2 declaration 0x21f2de0
    void SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType);
    // XP2 declaration 0x208ed20
    const GameCore::Definition::Alliance * GetAllianceReference() const;
    // XP2 declaration 0x228c0b0
    void SetAllianceReference(const GameCore::Definition::Alliance * allianceReference);
    // XP2 declaration 0x2ab6da0
    const GameCore::Definition::CommemorationType * GetRequiresGoldenAgeCommemorationTypeReference() const;
    // XP2 declaration 0x228c0e0
    void SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
    // XP2 declaration 0x231b800
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction_XP1; }

namespace GameCore::Definition {

class DiplomaticAction_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f2e40
    static GameCore::Definition::DiplomaticAction_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2fa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2fb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::DiplomaticAction_XP1::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) {
    this->m_RequiresAllianceSoonToEnd = requiresAllianceSoonToEnd;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool requiresBrokenPromise) {
    this->m_RequiresBrokenPromise = requiresBrokenPromise;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) {
    this->m_RequiresDifferentLateGovernment = requiresDifferentLateGovernment;
}
inline int32 GameCore::Definition::DiplomaticAction_XP1::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticAction_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::DiplomaticAction_XP1::IsRequiresAllianceSoonToEnd() const {
    return m_RequiresAllianceSoonToEnd;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Alliance * DiplomaticAction_XP1::GetAllianceReference() const { return m_AllianceReference; }
}

namespace GameCore::Definition {
inline void DiplomaticAction_XP1::SetAllianceReference(const GameCore::Definition::Alliance * allianceReference) { m_AllianceReference = allianceReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference) { m_RequiresGoldenAgeCommemorationTypeReference = requiresGoldenAgeCommemorationTypeReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::CommemorationType * DiplomaticAction_XP1::GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP1::GetAllianceType() const { return m_AllianceType.IsValid() ? m_AllianceType.Get().c_str() : nullptr; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b830
inline const char * DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f2fc0
void ResolveReferences_DiplomaticAction_XP1AllianceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & diplomaticAction_XP1, const GameCore::Definition::AllianceCollection & allianceDefinitions);
// XP2 declaration 0x21f2fd0
void ResolveReferences_DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticAction_XP1Collection & diplomaticAction_XP1, const GameCore::Definition::CommemorationTypeCollection & commemorationTypeDefinitions);

} // namespace GameCore::Definition

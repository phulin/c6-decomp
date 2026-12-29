#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DistrictReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivUniqueDistrictTypeHash;
    ::String::Basic m_CivUniqueDistrictType;
    ::String::Basic m_ReplacesDistrictType;
    const GameCore::Definition::District * m_BaseDistrictReference;
    const GameCore::Definition::District * m_ReplacementDistrictReference;
public:
    // XP2 declaration 0x222ffb0
    DistrictReplace() = default;
    // XP2 declaration 0x227b0a0
    // XP2 declaration 0x227b0d0
    DistrictReplace(const GameCore::Definition::DistrictReplace &);
    DistrictReplace(GameCore::Definition::DistrictReplace &&);
    GameCore::Definition::DistrictReplace & operator=(const GameCore::Definition::DistrictReplace &);
    GameCore::Definition::DistrictReplace & operator=(GameCore::Definition::DistrictReplace &&);
    // XP2 declaration 0x228f240
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2230010
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c4d90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c52c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bb70
    const char * GetTypeName() const;
    const char * GetCivUniqueDistrictType() const;
    // XP2 declaration 0x2939440
    uint32 GetCivUniqueDistrictTypeHash() const;
    // XP2 declaration 0x21f5320
    void SetCivUniqueDistrictType(const char * civUniqueDistrictType);
    // XP2 declaration 0x2baaff0
    const char * GetReplacesDistrictType() const;
    // XP2 declaration 0x21f5360
    void SetReplacesDistrictType(const char * replacesDistrictType);
    // XP2 declaration 0x20dd960
    const GameCore::Definition::District * GetBaseDistrictReference() const;
    // XP2 declaration 0x228f9d0
    void SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference);
    // XP2 declaration 0x20f32b0
    const GameCore::Definition::District * GetReplacementDistrictReference() const;
    // XP2 declaration 0x228fa00
    void SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference);
    // XP2 declaration 0x231bb40
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DistrictReplace; }

namespace GameCore::Definition {

class DistrictReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21f5380
    static GameCore::Definition::DistrictReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5420
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5430
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::DistrictReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DistrictReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DistrictReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DistrictReplace::GetTypeHash() const {
    return m_CivUniqueDistrictTypeHash;
}
inline uint32 GameCore::Definition::DistrictReplace::GetCivUniqueDistrictTypeHash() const {
    return m_CivUniqueDistrictTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * DistrictReplace::GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }
}

namespace GameCore::Definition {
inline void DistrictReplace::SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference) { m_BaseDistrictReference = baseDistrictReference; }
}
namespace GameCore::Definition {
inline void DistrictReplace::SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference) { m_ReplacementDistrictReference = replacementDistrictReference; }
}
namespace GameCore::Definition {
inline void DistrictReplace::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DistrictReplace::GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dd960
inline const District * DistrictReplace::GetBaseDistrictReference() const { return m_BaseDistrictReference; }

// Linux XP2 RVA 0x231bb70
inline const char * DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f5440
void ResolveReferences_DistrictReplaceBaseDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & districtReplace, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21f5450
void ResolveReferences_DistrictReplaceReplacementDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & districtReplace, const GameCore::Definition::DistrictCollection & districtDefinitions);

} // namespace GameCore::Definition

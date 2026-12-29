#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

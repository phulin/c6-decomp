#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Improvement_MODE final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    ::String::Basic m_ImprovementType;
    bool m_Corporation : 1;
    bool m_Industry : 1;
public:
    // XP2 declaration 0x223c050
    Improvement_MODE() = default;
    // XP2 declaration 0x227d720
    // XP2 declaration 0x227d750
    Improvement_MODE(const GameCore::Definition::Improvement_MODE &);
    Improvement_MODE(GameCore::Definition::Improvement_MODE &&);
    GameCore::Definition::Improvement_MODE & operator=(const GameCore::Definition::Improvement_MODE &);
    GameCore::Definition::Improvement_MODE & operator=(GameCore::Definition::Improvement_MODE &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223c090
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de9b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22deee0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cae0
    const char * GetTypeName() const;
    // XP2 declaration 0x264cab0
    bool IsCorporation() const;
    // XP2 declaration 0x223c0a0
    void SetIsCorporation(bool corporation);
    const char * GetImprovementType() const;
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2200150
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x264caa0
    bool IsIndustry() const;
    // XP2 declaration 0x223c0b0
    void SetIsIndustry(bool industry);
    // XP2 declaration 0x231cab0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_MODE; }

namespace GameCore::Definition {

class Improvement_MODECollectionBuilder {
public:
    // XP2 declaration 0x2200190
    static GameCore::Definition::Improvement_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200260
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

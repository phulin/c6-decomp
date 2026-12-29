#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Project_YieldConversion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PercentOfProductionRate;
    ::String::Basic m_ProjectType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Project * m_ProjectReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2243df0
    Project_YieldConversion() = default;
    // XP2 declaration 0x227ef00
    // XP2 declaration 0x227ef30
    Project_YieldConversion(const GameCore::Definition::Project_YieldConversion &);
    Project_YieldConversion(GameCore::Definition::Project_YieldConversion &&);
    GameCore::Definition::Project_YieldConversion & operator=(const GameCore::Definition::Project_YieldConversion &);
    GameCore::Definition::Project_YieldConversion & operator=(GameCore::Definition::Project_YieldConversion &&);
    // XP2 declaration 0x229b4f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2243e50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f3ab0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x285f790
    int32 GetPercentOfProductionRate() const;
    // XP2 declaration 0x2243e60
    void SetPercentOfProductionRate(int32 percentOfProductionRate);
    const char * GetProjectType() const;
    // XP2 declaration 0x2207400
    void SetProjectType(const char * projectType);
    const char * GetYieldType() const;
    // XP2 declaration 0x2207420
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229be60
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x285f780
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x229be90
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231d6c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_YieldConversion; }

namespace GameCore::Definition {

class Project_YieldConversionCollectionBuilder {
public:
    // XP2 declaration 0x2207440
    static GameCore::Definition::Project_YieldConversion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207510
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

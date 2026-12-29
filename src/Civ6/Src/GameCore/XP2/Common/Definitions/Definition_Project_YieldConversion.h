#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Project_YieldConversion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_YieldConversion::SetPercentOfProductionRate(int32 percentOfProductionRate) {
    this->m_PercentOfProductionRate = percentOfProductionRate;
}
inline int32 GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_YieldConversion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Project_YieldConversion::GetPercentOfProductionRate() const {
    return m_PercentOfProductionRate;
}

namespace GameCore::Definition {
inline void Project_YieldConversion::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_YieldConversion::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Project_YieldConversion::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Project_YieldConversion::GetYieldReference() const { return m_YieldReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2207520
void ResolveReferences_Project_YieldConversionProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & project_YieldConversion, const GameCore::Definition::ProjectCollection & projectDefinitions);
// XP2 declaration 0x2207530
void ResolveReferences_Project_YieldConversionYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & project_YieldConversion, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class StartingBoostedTechnology final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Era;
    ::String::Basic m_Technology;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::Technology * m_TechnologyReference;
public:
    // XP2 declaration 0x226f350
    StartingBoostedTechnology() = default;
    // XP2 declaration 0x2280680
    // XP2 declaration 0x22806b0
    StartingBoostedTechnology(const GameCore::Definition::StartingBoostedTechnology &);
    StartingBoostedTechnology(GameCore::Definition::StartingBoostedTechnology &&);
    GameCore::Definition::StartingBoostedTechnology & operator=(const GameCore::Definition::StartingBoostedTechnology &);
    GameCore::Definition::StartingBoostedTechnology & operator=(GameCore::Definition::StartingBoostedTechnology &&);
    // XP2 declaration 0x22921f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226f3b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307930
    void SetCollectionIndex(uint32 index);
    const char * GetEra() const;
    // XP2 declaration 0x2218640
    void SetEra(const char * era);
    const char * GetTechnology() const;
    // XP2 declaration 0x2218660
    void SetTechnology(const char * technology);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321170
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c580
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x23211a0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e650
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingBoostedTechnology; }

namespace GameCore::Definition {

class StartingBoostedTechnologyCollectionBuilder {
public:
    // XP2 declaration 0x2218680
    static GameCore::Definition::StartingBoostedTechnology * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218720
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218730
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
inline void GameCore::Definition::StartingBoostedTechnology::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingBoostedTechnology::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void StartingBoostedTechnology::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * StartingBoostedTechnology::GetTechnologyReference() const { return m_TechnologyReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211b60
void ResolveReferences_StartingBoostedTechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & startingBoostedTechnology, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x2211b70
void ResolveReferences_StartingBoostedTechnologyTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & startingBoostedTechnology, const GameCore::Definition::TechnologyCollection & technologyDefinitions);

} // namespace GameCore::Definition

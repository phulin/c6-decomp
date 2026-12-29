#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class StartingCivic final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Civic;
    ::String::Basic m_Era;
    const GameCore::Definition::Civic * m_CivicReference;
    const GameCore::Definition::Era * m_EraReference;
public:
    // XP2 declaration 0x226fa70
    StartingCivic() = default;
    // XP2 declaration 0x2280730
    // XP2 declaration 0x2280760
    StartingCivic(const GameCore::Definition::StartingCivic &);
    StartingCivic(GameCore::Definition::StartingCivic &&);
    GameCore::Definition::StartingCivic & operator=(const GameCore::Definition::StartingCivic &);
    GameCore::Definition::StartingCivic & operator=(GameCore::Definition::StartingCivic &&);
    // XP2 declaration 0x22892e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226fad0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307f30
    void SetCollectionIndex(uint32 index);
    const char * GetCivic() const;
    // XP2 declaration 0x22189a0
    void SetCivic(const char * civic);
    const char * GetEra() const;
    // XP2 declaration 0x22189c0
    void SetEra(const char * era);
    // XP2 declaration 0x2b2c4f0
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x2321290
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23212c0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e6b0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingCivic; }

namespace GameCore::Definition {

class StartingCivicCollectionBuilder {
public:
    // XP2 declaration 0x22189e0
    static GameCore::Definition::StartingCivic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218a80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218a90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
inline void GameCore::Definition::StartingCivic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::StartingCivic::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingCivic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void StartingCivic::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }
}
namespace GameCore::Definition {
inline void StartingCivic::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * StartingCivic::GetCivicReference() const { return m_CivicReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211bc0
void ResolveReferences_StartingCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & startingCivic, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2211bd0
void ResolveReferences_StartingCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & startingCivic, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition

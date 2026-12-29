#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Government; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class StartingGovernment final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Era;
    ::String::Basic m_Government;
    bool m_Change : 1;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::Government * m_GovernmentReference;
public:
    // XP2 declaration 0x226fce0
    StartingGovernment() = default;
    // XP2 declaration 0x2280780
    // XP2 declaration 0x22807b0
    StartingGovernment(const GameCore::Definition::StartingGovernment &);
    StartingGovernment(GameCore::Definition::StartingGovernment &&);
    GameCore::Definition::StartingGovernment & operator=(const GameCore::Definition::StartingGovernment &);
    GameCore::Definition::StartingGovernment & operator=(GameCore::Definition::StartingGovernment &&);
    // XP2 declaration 0x2291e70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226fd40
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308230
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2b2c4b0
    bool IsChange() const;
    // XP2 declaration 0x226fd50
    void SetIsChange(bool change);
    const char * GetEra() const;
    // XP2 declaration 0x2218aa0
    void SetEra(const char * era);
    const char * GetGovernment() const;
    // XP2 declaration 0x2218ac0
    void SetGovernment(const char * government);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x23212f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2b2c4a0
    const GameCore::Definition::Government * GetGovernmentReference() const;
    // XP2 declaration 0x2321320
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x231e6e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingGovernment; }

namespace GameCore::Definition {

class StartingGovernmentCollectionBuilder {
public:
    // XP2 declaration 0x2218ae0
    static GameCore::Definition::StartingGovernment * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218ba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218bb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
inline void GameCore::Definition::StartingGovernment::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartingGovernment::SetIsChange(bool change) {
    this->m_Change = change;
}
inline int32 GameCore::Definition::StartingGovernment::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingGovernment::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::StartingGovernment::IsChange() const {
    return m_Change;
}

namespace GameCore::Definition {
inline void StartingGovernment::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingGovernment::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void StartingGovernment::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) { m_GovernmentReference = governmentReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Government * StartingGovernment::GetGovernmentReference() const { return m_GovernmentReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211be0
void ResolveReferences_StartingGovernmentEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & startingGovernment, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x2211bf0
void ResolveReferences_StartingGovernmentGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & startingGovernment, const GameCore::Definition::GovernmentCollection & governmentDefinitions);

} // namespace GameCore::Definition

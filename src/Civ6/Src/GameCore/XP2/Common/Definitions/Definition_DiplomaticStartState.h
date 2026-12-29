#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticState; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticStartState final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_DiplomaticStateType;
    ::String::Basic m_OpponentCivLevel;
    ::String::Basic m_PlayerCivLevel;
    const GameCore::Definition::DiplomaticState * m_DiplomaticStateReference;
    const GameCore::Definition::CivilizationLevel * m_OpponentCivLevelReference;
    const GameCore::Definition::CivilizationLevel * m_PlayerCivLevelReference;
public:
    // XP2 declaration 0x222c650
    DiplomaticStartState() = default;
    // XP2 declaration 0x227a7e0
    // XP2 declaration 0x227a820
    DiplomaticStartState(const GameCore::Definition::DiplomaticStartState &);
    DiplomaticStartState(GameCore::Definition::DiplomaticStartState &&);
    GameCore::Definition::DiplomaticStartState & operator=(const GameCore::Definition::DiplomaticStartState &);
    GameCore::Definition::DiplomaticStartState & operator=(GameCore::Definition::DiplomaticStartState &&);
    // XP2 declaration 0x228b080
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222c6d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bf3d0
    void SetCollectionIndex(uint32 index);
    const char * GetDiplomaticStateType() const;
    // XP2 declaration 0x21f32b0
    void SetDiplomaticStateType(const char * diplomaticStateType);
    const char * GetOpponentCivLevel() const;
    // XP2 declaration 0x21f32d0
    void SetOpponentCivLevel(const char * opponentCivLevel);
    const char * GetPlayerCivLevel() const;
    // XP2 declaration 0x21f32f0
    void SetPlayerCivLevel(const char * playerCivLevel);
    // XP2 declaration 0x2096e70
    const GameCore::Definition::DiplomaticState * GetDiplomaticStateReference() const;
    // XP2 declaration 0x228c130
    void SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference);
    // XP2 declaration 0x2096e60
    const GameCore::Definition::CivilizationLevel * GetOpponentCivLevelReference() const;
    // XP2 declaration 0x228c1b0
    void SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
    const GameCore::Definition::CivilizationLevel * GetPlayerCivLevelReference() const;
    // XP2 declaration 0x228c1e0
    void SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
    // XP2 declaration 0x231b8a0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticStartState; }

namespace GameCore::Definition {

class DiplomaticStartStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3310
    static GameCore::Definition::DiplomaticStartState * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f33d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f33e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::DiplomaticStartState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticStartState::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticStartState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::CivilizationLevel * DiplomaticStartState::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::DiplomaticState * DiplomaticStartState::GetDiplomaticStateReference() const { return m_DiplomaticStateReference; }
}

namespace GameCore::Definition {
inline void DiplomaticStartState::SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference) { m_DiplomaticStateReference = diplomaticStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference) { m_PlayerCivLevelReference = playerCivLevelReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStartState::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f33f0
void ResolveReferences_DiplomaticStartStateDiplomaticStateReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & diplomaticStartState, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);
// XP2 declaration 0x21f3400
void ResolveReferences_DiplomaticStartStateOpponentCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & diplomaticStartState, const GameCore::Definition::CivilizationLevelCollection & civilizationLevelDefinitions);
// XP2 declaration 0x21f3410
void ResolveReferences_DiplomaticStartStatePlayerCivLevelReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStartStateCollection & diplomaticStartState, const GameCore::Definition::CivilizationLevelCollection & civilizationLevelDefinitions);

} // namespace GameCore::Definition

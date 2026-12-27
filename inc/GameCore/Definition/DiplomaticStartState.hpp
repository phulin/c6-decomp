#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticState; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~DiplomaticStartState();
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

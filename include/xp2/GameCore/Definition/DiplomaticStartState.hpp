#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStartState : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2096e60
    const GameCore::Definition::CivilizationLevel * GetOpponentCivLevelReference() const;
    // XP2 declaration 0x2096e70
    const GameCore::Definition::DiplomaticState * GetDiplomaticStateReference() const;
    // XP2 declaration 0x21f32b0
    void SetDiplomaticStateType(const char * diplomaticStateType);
    // XP2 declaration 0x21f32d0
    void SetOpponentCivLevel(const char * opponentCivLevel);
    // XP2 declaration 0x21f32f0
    void SetPlayerCivLevel(const char * playerCivLevel);
    // XP2 declaration 0x222c650
    DiplomaticStartState();
    // XP2 declaration 0x222c6d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a7e0
    // XP2 declaration 0x227a820
    virtual ~DiplomaticStartState();
    // XP2 declaration 0x228b080
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228c130
    void SetDiplomaticStateReference(const GameCore::Definition::DiplomaticState * diplomaticStateReference);
    // XP2 declaration 0x228c1b0
    void SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
    // XP2 declaration 0x228c1e0
    void SetPlayerCivLevelReference(const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
    // XP2 declaration 0x22bf3d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b8a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_DiplomaticStateType;  // 0x18
    String::Basic m_OpponentCivLevel;  // 0x20
    String::Basic m_PlayerCivLevel;  // 0x28
    const GameCore::Definition::DiplomaticState * m_DiplomaticStateReference;  // 0x30
    const GameCore::Definition::CivilizationLevel * m_OpponentCivLevelReference;  // 0x38
    const GameCore::Definition::CivilizationLevel * m_PlayerCivLevelReference;  // 0x40
};

} // namespace xp2::GameCore::Definition

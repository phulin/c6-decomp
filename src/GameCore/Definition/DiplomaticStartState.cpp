#include "GameCore/Definition/DiplomaticStartState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f32b0
void DiplomaticStartState::SetDiplomaticStateType(const char* diplomaticStateType) {
    m_DiplomaticStateType = diplomaticStateType ? diplomaticStateType : "";
}

// Linux XP2 RVA 0x21f32d0
void DiplomaticStartState::SetOpponentCivLevel(const char* opponentCivLevel) {
    m_OpponentCivLevel = opponentCivLevel ? opponentCivLevel : "";
}

// Linux XP2 RVA 0x21f32f0
void DiplomaticStartState::SetPlayerCivLevel(const char* playerCivLevel) {
    m_PlayerCivLevel = playerCivLevel ? playerCivLevel : "";
}

// Linux XP2 RVA 0x222c650
DiplomaticStartState::DiplomaticStartState() = default;

// Linux XP2 RVA 0x227a7e0
// Linux XP2 RVA 0x227a820
DiplomaticStartState::~DiplomaticStartState() = default;

// Linux XP2 RVA 0x231b8a0
void DiplomaticStartState::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228b080
    [[nodiscard]] std::int32_t DiplomaticStartState::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222c6d0
    void DiplomaticStartState::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bf3d0
    void DiplomaticStartState::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2096e70
    [[nodiscard]] const DiplomaticState* DiplomaticStartState::GetDiplomaticStateReference() const { return m_DiplomaticStateReference; }

    // Linux XP2 RVA 0x228c130
    void DiplomaticStartState::SetDiplomaticStateReference(const DiplomaticState* diplomaticStateReference) { m_DiplomaticStateReference = diplomaticStateReference; }

    // Linux XP2 RVA 0x2096e60
    [[nodiscard]] const CivilizationLevel* DiplomaticStartState::GetOpponentCivLevelReference() const { return m_OpponentCivLevelReference; }

    // Linux XP2 RVA 0x228c1b0
    void DiplomaticStartState::SetOpponentCivLevelReference(const CivilizationLevel* opponentCivLevelReference) { m_OpponentCivLevelReference = opponentCivLevelReference; }

    // Linux XP2 RVA 0x228c1e0
    void DiplomaticStartState::SetPlayerCivLevelReference(const CivilizationLevel* playerCivLevelReference) { m_PlayerCivLevelReference = playerCivLevelReference; }

    [[nodiscard]] const CivilizationLevel* DiplomaticStartState::player_civ_level_reference() const { return m_PlayerCivLevelReference; }

}

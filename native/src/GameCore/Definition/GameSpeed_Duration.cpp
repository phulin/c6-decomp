#include "String/BasicT.inl"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2235420
void GameCore::Definition::GameSpeed_Duration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2235430
void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsOnStandard(int32 numberOfTurnsOnStandard) {
    this->m_NumberOfTurnsOnStandard = numberOfTurnsOnStandard;
}

// Linux XP2 RVA 0x2235440
void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsScaled(int32 numberOfTurnsScaled) {
    this->m_NumberOfTurnsScaled = numberOfTurnsScaled;
}

// Linux XP2 RVA 0x2294240
int32 GameCore::Definition::GameSpeed_Duration::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ce5c0
void GameCore::Definition::GameSpeed_Duration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2be5a00
int32 GameCore::Definition::GameSpeed_Duration::GetNumberOfTurnsOnStandard() const {
    return m_NumberOfTurnsOnStandard;
}

// Linux XP2 RVA 0x2be5a10
int32 GameCore::Definition::GameSpeed_Duration::GetNumberOfTurnsScaled() const {
    return m_NumberOfTurnsScaled;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9d20
void GameSpeed_Duration::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
    } else {
        m_GameSpeedScalingType.Empty();
    }
}

// Linux XP2 RVA 0x231c140
void GameSpeed_Duration::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22353e0
GameSpeed_Duration::GameSpeed_Duration() = default;

// Linux XP2 RVA 0x227c1d0
// Linux XP2 RVA 0x227c200
GameSpeed_Duration::~GameSpeed_Duration() = default;

} // namespace GameCore::Definition

#include "GameCore/City/Religion.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2428620
void GameCore::City::Religion::SetReligionIgnoreCombat(bool bNewValue) {
    this->m_bReligionIgnoreCombat = bNewValue;
}

// Linux XP2 RVA 0x2428640
void GameCore::City::Religion::SetReligionIgnorePressure(bool bNewValue) {
    this->m_bReligionIgnorePressure = bNewValue;
}

// Linux XP2 RVA 0x271fad0
int GameCore::City::Religion::GetTurnsToNextReligion() const {
    return m_iTurnsToNextReligion;
}

// Linux XP2 RVA 0x28c2cb0
void GameCore::City::Religion::Uninitialize() {
}

// Linux XP2 RVA 0x28c2d40
void GameCore::City::Religion::DoFoundCity() {
}

// Linux XP2 RVA 0x2b625c0
bool GameCore::City::Religion::IsReligionIgnorePressure() const {
    return m_bReligionIgnorePressure;
}

// Linux XP2 RVA 0x2b62620
bool GameCore::City::Religion::IsReligionIgnoreCombat() const {
    return m_bReligionIgnoreCombat;
}

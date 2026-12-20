#include "GameCore/Unit/Religion.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x20e0910
bool GameCore::Unit::Religion::IsNoForeignSpread() const {
    return m_bNoForeignSpread;
}

// Linux XP2 RVA 0x2422700
void GameCore::Unit::Religion::SetConvertsBarbarians(bool bNewValue) {
    this->m_bConvertsBarbarians = bNewValue;
}

// Linux XP2 RVA 0x2422d20
void GameCore::Unit::Religion::SetNoForeignSpread(bool bNewValue) {
    this->m_bNoForeignSpread = bNewValue;
}

// Linux XP2 RVA 0x2ce6460
bool GameCore::Unit::Religion::IsConvertsBarbarians() const {
    return m_bConvertsBarbarians;
}

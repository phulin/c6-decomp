#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Units.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe4da0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::begin() {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x1fe4db0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator Units::end() {
    return m_kUnits.end();
}

// Linux XP2 RVA 0x2036bb0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return m_kUnits.begin();
}

// Linux XP2 RVA 0x2036bc0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return m_kUnits.end();
}

// Linux XP2 RVA 0x20bd020
const GameCore::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x24230f0
void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges = m_iExtraSpreadCharges.get() + iChange;
}

} // namespace GameCore::Player

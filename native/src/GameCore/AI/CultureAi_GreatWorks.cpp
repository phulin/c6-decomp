#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/GreatWorkBuildingInfo.hpp"
#include "GameCore/AI/GreatWorkComboInfo.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Request.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2051800
void CultureAi_GreatWorks::ResetTurn() {
    m_doneOffTurn = false;
    m_requests.clear();
}

// Linux XP2 RVA 0x2053f40
AutoVariableString CultureAi_GreatWorks::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}

// Linux XP2 RVA 0x2053f80
CultureAi_GreatWorks::CultureAi_GreatWorks()
    : m_doneOffTurn(false) {}

// Linux XP2 RVA 0x2054010
void CultureAi_GreatWorks::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    m_doneOffTurn = false;
    m_requests.clear();
}

// Linux XP2 RVA 0x2054050
void CultureAi_GreatWorks::DoTurnActivate() {
    m_greatWorkValues = m_workingGreatWorkValues;
}

} // namespace GameCore::AI

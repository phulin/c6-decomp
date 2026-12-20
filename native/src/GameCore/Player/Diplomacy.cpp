#include "GameCore/Player/Diplomacy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/PlayerDiploInitParameters.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "Localization/String.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2421780
void Diplomacy::SetNoOccupationPenalties(bool value) {
    m_bNoOccupationPenalties.edit() = value;
}

// Linux XP2 RVA 0x2429200
void Diplomacy::SetAllianceTourismMultiplier(int rate) { m_AllianceTourismMultiplier.edit() = rate; }

// Linux XP2 RVA 0x281a2f0
void Diplomacy::ChangeNumCitiesLiberated(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesLiberated.edit().at(unsigned(other));
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x281a3d0
void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit().at(unsigned(other));
    count = int(unsigned(count) + unsigned(delta));
}

// Linux XP2 RVA 0x2aac210
void Diplomacy::SetOccupyingOriginalCity(GameCore::PlayerTypes other, bool value) {
    if (unsigned(other) < 64) m_bOccupiesOriginalCity.edit()[unsigned(other)] = value;
}

// Linux XP2 RVA 0x2aaec30
GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    return static_cast<AI::DiplomaticStates>(m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eOtherPlayer));
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa0a90
Diplomacy::~Diplomacy() = default;

} // namespace GameCore::Player

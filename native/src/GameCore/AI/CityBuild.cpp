#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd1090
FAutoArchive & CityBuild::GetAutoArchive() { return m_syncArchive; }

// Linux XP2 RVA 0x1fe23b0
const GameCore::AI::CityPlanner * CityBuild::GetCityPlanner() const {
    return m_cityPlanner;
}

// Linux XP2 RVA 0x1fe4a90
bool CityBuild::IsUnderThreat() const { return GetCityThreat() >= 0; }

// Linux XP2 RVA 0x200dc70
GameCore::City::Instance * CityBuild::GetCity() { return m_pCity; }

// Linux XP2 RVA 0x200dce0
const GameCore::City::Instance * CityBuild::GetCity() const { return m_pCity; }

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fe4ff0
GameCore::ImprovementTypes GameCore::AI::CityBuild::GetBestImprovementToMake() const { return m_bestImprovementToMake.get(); }

// Linux XP2 RVA 0x20a8e40
const GameCore::PlotCoord & GameCore::AI::CityBuild::GetBestPlotToBuy() const { return m_bestPlotToBuy.get(); }

// Linux XP2 RVA 0x20039b0
const GameCore::AI::Trade::City & GameCore::AI::CityBuild::GetTrade() const { return m_cityTrade.get(); }

// Linux XP2 RVA 0x214f1e0
int GameCore::AI::CityBuild::DefendersNeeded() const { return m_defendersNeeded.get(); }

// Linux XP2 RVA 0x1fde5b0
void GameCore::AI::CityBuild::DoTurnDeactivate(GameCore::AI::Control::ControlPriority) {}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd81c0
void CityBuild::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& player = Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetCityEventHandler();
    handler.ExecuteAgendaQuery(m_eventHandles.edit(), agenda, player.GetHandicap());
}

// Linux XP2 RVA 0x1fe08f0
void CityBuild::AssignDefender(GameCore::Unit::Instance * defender) {
    defender->SetAiController(UINT32_MAX);
    defender->SetAIType(UnitAITypes::UNITAI_DEFENDER);
    defender->SetBarbarianTribeIndex(int(m_pCity->GetID()));
}

} // namespace GameCore::AI

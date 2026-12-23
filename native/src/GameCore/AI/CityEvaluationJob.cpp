#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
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
#include "GameCore/Definitions/Functions.hpp"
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
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/AI/CityEvaluationJob.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"

// Linux XP2 RVA 0x1fd0a50
void GameCore::AI::CityEvaluationJob::ResetTurn() {
    this->m_isUpdated = false;
}

// Linux XP2 RVA 0x1fd10a0
bool GameCore::AI::CityEvaluationJob::IsUpdated() const {
    return m_isUpdated;
}

// Linux XP2 RVA 0x1fe6430
void GameCore::AI::CityEvaluationJob::MarkUpdated() {
    this->m_isUpdated = true;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd3bb0
CityEvaluationJob::CityEvaluationJob() : m_evaluations(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x1fd3be0
void CityEvaluationJob::Initialize(
    ::Types::Vector<CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0>> & evaluations) {
    m_evaluations = &evaluations;
}

// Linux XP2 RVA 0x1fd3bf0
void CityEvaluationJob::Execute(const uint32 threadId) {
    if (m_evaluations) {
        for (auto & evaluation : *m_evaluations) {
            evaluation.Execute(threadId);
        }
        m_isUpdated = true;
    }
}

} // namespace GameCore::AI

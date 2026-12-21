#include "GameEffects/Requirements/NearCultureBorder.hpp"
#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "HEXVec_i.hpp"
#include "../../../../include/Hex/EnumerateNeighborhood.hpp"

#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b5ac0
void NearCultureBorder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5ad0
bool NearCultureBorder::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_AllowedDistance = args.GetNumericValue("AllowedDistance", GameEffects::ArgumentNumeric(2)).AsInt();
    m_NumberUnits = args.GetNumericValue("NumUnits", GameEffects::ArgumentNumeric(3)).AsInt();
    m_iNumberOfTurnsToIgnoreTroopsAfterLiberation = args.GetNumericValue(
        "TurnsToIgnoreLiberatorTroops", GameEffects::ArgumentNumeric(10)).AsInt();
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24115a0
        [this](GameCore::Player::Instance * const & player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23b5d20
GameEffects::RequirementState NearCultureBorder::Test() {
    auto * contextInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto * subjectInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!contextInterface || !subjectInterface) return GameEffects::RequirementState::NotMet;
    const auto * context = contextInterface->GetPlayer();
    const auto * subject = subjectInterface->GetPlayer();
    if (context == subject) return GameEffects::RequirementState::NeverMet;

    const int since = std::max(0, GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() -
        m_iNumberOfTurnsToIgnoreTroopsAfterLiberation);
    if (context->GetDiplomacy().GetIncursionsSince(
            subject->GetID(), GameCore::PromiseTypes::INCURSION_LIBERATED_CITY, since, nullptr) > 0)
        return GameEffects::RequirementState::NeverMet;

    std::uint32_t foreign = 0;
    std::uint32_t domestic = 0;
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto observer = context->GetID();
    const auto & army = context->GetTargets().GetKnowledgeBase().GetArmyKnowledge(subject->GetID());
    for (auto type = army.begin(); type != army.end(); ++type) {
        const auto typeIndex = type - army.begin();
        const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(typeIndex);
        if (definition->IsMakeTradeRoute() || definition->IsSpy() ||
            GameCore::Definition::Utility::NameToFormationClassType(definition->GetFormationClassHash()) ==
                GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
            continue;
        const auto unitsBegin = type->begin();
        const auto unitsEnd = type->end();
        for (auto unit = unitsBegin; unit != unitsEnd; ++unit) {
            if (unit->TurnsSinceObservation > 2) continue;
            const HEXVec_i location(unit->Location.x, unit->Location.y);
            bool close = false;
            // Linux XP2 RVA 0x24115b0
            const auto visit = [&close, map, observer](const HEXVec_i & coord) {
                close |= map->GetPlot(coord.i, coord.j) &&
                    map->GetPlot(coord.i, coord.j)->GetOwner() == observer;
            };
            Hex::EnumerateNeighborhood(location, static_cast<unsigned>(m_AllowedDistance), visit);
            if (!close) continue;
            const auto * plot = map->GetPlot(unit->Location.x, unit->Location.y);
            if (plot->GetOwner() == subject->GetID()) ++domestic;
            else ++foreign;
        }
    }
    if (static_cast<int>(foreign + static_cast<int>(domestic) / 4) < m_NumberUnits)
        return GameEffects::RequirementState::NotMet;
    contextInterface->EditPlayer()->EditDiplomacy().UpdatePromise(
        subject->GetID(), GameCore::PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME);
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23b5ca0
// Linux XP2 RVA 0x23b5d00
NearCultureBorder::~NearCultureBorder() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b5ab0
const char* NearCultureBorder::GetTypeName() {
    return "REQUIREMENT_NEAR_CULTURE_BORDER";
}

// Linux XP2 RVA 0x23b61d0
void NearCultureBorder::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

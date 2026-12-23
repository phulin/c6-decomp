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
#include "Hex/EnumerateNeighborhood.inl"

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
    auto* ownerPlayerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto* opponentPlayerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!ownerPlayerInterface || !opponentPlayerInterface) return GameEffects::RequirementState::NotMet;
    const auto* playerOwner = ownerPlayerInterface->GetPlayer();
    const auto* playerOpponent = opponentPlayerInterface->GetPlayer();
    if (playerOwner == playerOpponent) return GameEffects::RequirementState::NeverMet;

    const int since = std::max(0, GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() -
        m_iNumberOfTurnsToIgnoreTroopsAfterLiberation);
    if (playerOwner->GetDiplomacy().GetIncursionsSince(
            playerOpponent->GetID(), GameCore::PromiseTypes::INCURSION_LIBERATED_CITY, since, nullptr) > 0)
        return GameEffects::RequirementState::NeverMet;

    const auto* map = GameCore::Context::Globals::GetMap();
    const GameCore::PlayerTypes ownerId = playerOwner->GetID();
    const auto& knownArmy = playerOwner->GetTargets().GetKnowledgeBase().GetArmyKnowledge(playerOpponent->GetID());
    int numUnitsInRange = 0;
    int numUnitsInRangeButInTheirTerritory = 0;
    for (auto unitTypeKnowledge = knownArmy.begin(); unitTypeKnowledge != knownArmy.end(); ++unitTypeKnowledge) {
        const int unitType = unitTypeKnowledge - knownArmy.begin();
        const auto* unitDef = GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unitType));
        if (unitDef->IsMakeTradeRoute() || unitDef->IsSpy() ||
            GameCore::Definition::Utility::NameToFormationClassType(unitDef->GetFormationClassHash()) ==
                GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
            continue;
        for (const auto& unitKnowledge : *unitTypeKnowledge) {
            if (unitKnowledge.TurnsSinceObservation > 2) continue;
            const HEXVec_i hexLoc(unitKnowledge.Location.x, unitKnowledge.Location.y);
            bool inRange = false;
            // Linux XP2 RVA 0x24115b0
            auto visit = [&inRange, map, ownerId](const HEXVec_i& coord) {
                inRange |= map->GetPlot(coord.i, coord.j) &&
                    map->GetPlot(coord.i, coord.j)->GetOwner() == ownerId;
            };
            Hex::EnumerateNeighborhood(hexLoc, static_cast<unsigned>(m_AllowedDistance), visit);
            if (inRange) {
                const auto* plot = map->GetPlot(unitKnowledge.Location.x, unitKnowledge.Location.y);
                if (plot->GetOwner() != playerOpponent->GetID()) ++numUnitsInRange;
                else ++numUnitsInRangeButInTheirTerritory;
            }
        }
    }
    if (numUnitsInRange + numUnitsInRangeButInTheirTerritory / 4 < m_NumberUnits)
        return GameEffects::RequirementState::NotMet;
    ownerPlayerInterface->EditPlayer()->EditDiplomacy().UpdatePromise(
        playerOpponent->GetID(), GameCore::PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME);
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

#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_NearCultureBorder.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "au/GameEffects/Requirements/NearCultureBorder.cpp.h"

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
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24115a0
        [this](GameCore::Player::Instance * const & player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23b5d20
GameEffects::RequirementState NearCultureBorder::Test() {
    int numUnitsInRange = 0;
    int numUnitsInRangeButInTheirTerritory = 0;
    auto* ownerPlayerInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto* opponentPlayerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (ownerPlayerInterface && opponentPlayerInterface) {
        const auto* playerOwner = ownerPlayerInterface->GetPlayer();
        const auto* playerOpponent = opponentPlayerInterface->GetPlayer();
        if (playerOwner == playerOpponent) return RequirementState::NeverMet;

        int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int sinceTurn = currentTurn - m_iNumberOfTurnsToIgnoreTroopsAfterLiberation;
        sinceTurn = std::max(0, sinceTurn);
        if (playerOwner->GetDiplomacy().GetIncursionsSince(
                playerOpponent->GetID(), GameCore::PromiseTypes::INCURSION_LIBERATED_CITY, sinceTurn, nullptr) > 0)
            return RequirementState::NeverMet;

        const auto* const map = GameCore::Context::Globals::GetMap();
        const GameCore::PlayerTypes ownerId = playerOwner->GetID();
        const auto& knownArmy = playerOwner->GetTargets().GetKnowledgeBase().GetArmyKnowledge(playerOpponent->GetID());
        for (auto unitTypeKnowledge = knownArmy.begin(); unitTypeKnowledge != knownArmy.end(); ++unitTypeKnowledge) {
            int unitType = unitTypeKnowledge - knownArmy.begin();
            const auto* const unitDef = GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(unitType));
            if (unitDef->IsMakeTradeRoute() || unitDef->IsSpy() ||
                GameCore::Definition::Utility::NameToFormationClassType(unitDef->GetFormationClassHash()) ==
                    GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
                continue;

            for (const auto& unitKnowledge : *unitTypeKnowledge) {
                if (unitKnowledge.TurnsSinceObservation <= 2) {
                    const auto& location = unitKnowledge.Location;
                    HEXVec_i hexLoc(location.x, location.y);
                    bool inRange = false;
                    // Linux XP2 RVA 0x24115b0
                    auto enumerateNeighborhood = [&inRange, map, ownerId](const HEXVec_i& coord) {
                        inRange |= map->GetPlot(coord.i, coord.j) &&
                            map->GetPlot(coord.i, coord.j)->GetOwner() == ownerId;
                    };
                    Hex::EnumerateNeighborhood(hexLoc, static_cast<unsigned>(m_AllowedDistance), enumerateNeighborhood);
                    if (inRange) {
                        if (map->GetPlot(location.x, location.y)->GetOwner() == playerOpponent->GetID()) {
                            ++numUnitsInRangeButInTheirTerritory;
                        } else {
                            ++numUnitsInRange;
                        }
                    }
                }
            }
        }

        numUnitsInRange = numUnitsInRange + numUnitsInRangeButInTheirTerritory / 4;
        if (numUnitsInRange >= m_NumberUnits) {
            ownerPlayerInterface->EditPlayer()->EditDiplomacy().UpdatePromise(
                playerOpponent->GetID(), GameCore::PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME);
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NearCultureBorder>> autoregNearCultureBorder;
}

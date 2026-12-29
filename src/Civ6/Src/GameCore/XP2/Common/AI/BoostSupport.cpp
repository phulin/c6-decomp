#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "au/GameCore/AI/BoostManager.cpp.h"

#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98a0
BoostManager::BoostManager()
    : m_allowedActiveBoosts(0) {}

// Linux XP2 RVA 0x1fc9940
void BoostManager::Uninitialize() {
    m_managedBoosts.clear();
    m_supportFunctions.clear();
    m_allowedActiveBoosts = 0;
    m_player = nullptr;
}

// Linux XP2 RVA 0x1fc9970
void BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechBoostHandler();
    handler.ExecuteAgendaQuery(m_supportFunctions, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x1fc9700
void BoostManager::Initialize(GameCore::Player::Instance * player, uint allowedActiveBoosts) {
    m_player = player;
    m_allowedActiveBoosts = allowedActiveBoosts;
    m_managedBoosts.reserve(allowedActiveBoosts);
    if (!GlobalAi::HasAiPersonality(m_player)) return;

    const GameCore::LeaderTypes leader = GlobalAi::GetLeaderType(m_player);
    if (leader != static_cast<GameCore::LeaderTypes>(-1)) {
        const GameCore::Definition::Leader * leaderDef =
            Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader));
        const char * leaderName = leaderDef->GetLeaderType();
        auto & boostHandler = Context::Globals::GetGame()->GetGlobalAi().GetTechBoostHandler();
        boostHandler.ExecuteLeaderQuery(m_supportFunctions, leaderName,
                                        m_player->GetCivilizationType(), m_player->GetHandicap());
    }
    Context::Globals::GetGame()->GetGlobalAi().GetBoostSupport().SetUpFunctions(m_supportFunctions);
}

// Linux XP2 RVA 0x1fc99c0
void BoostManager::ManageBoosts(
    const ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0>> & desiredCivics,
    const char * systemName) {
    ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0>> desiredTriggers;
    desiredTriggers.reserve(static_cast<unsigned>(desiredCivics.size() * 2u));
    for (const GameCore::CivicTypes & civic : desiredCivics) {
        const GameCore::Definition::Boost * boost = GetBoostPtr(civic);
        if (boost) desiredTriggers.push_back(boost);
    }

    const GameCore::Game::Eras & gameEras = GameCore::Game::Eras::Get();
    GameCore::FixedPoint timeValue = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{gameEras.GetPlayerEraScorePerCivicBoost(m_player->GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, m_player, static_cast<GameCore::PlayerTypes>(-1));
    GameCore::FixedPoint discountedValue = ValueManager::DiscountTimedIncomeStream(
        timeValue, m_player->GetGrandStrategicAI().GetPlayerDiscount(), 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD));

    ManageBoosts(
        desiredTriggers,
        // Linux XP2 RVA 0x1fcb2f0
        // Linux XP2 RVA 0x1fcb310
        // Linux XP2 RVA 0x1fcb340
        [this, discountedValue](int id) {
            return discountedValue +
                   (m_player->GetCultureAI().CivicValue(static_cast<GameCore::CivicTypes>(id)) *
                    GameCore::FixedPoint{0.25f});
        },
                 // Linux XP2 RVA 0x1fcb4a0
                 [systemName](int id) {
                     String::Basic name;
                     const char * prefix = systemName;
                     const char * type =
                         Definitions::GetCivicDefinitions().At(static_cast<unsigned>(id))->GetCivicType();
                     name.Format("%s %s", prefix, type);
                     return name;
                 });
}

// Linux XP2 RVA 0x1fca2b0
void BoostManager::ManageBoosts(
    const ::Types::Vector<GameCore::TechTypes, ::Types::LinearAlloc::Default<1, 0>> & desiredTechs,
    const char * systemName) {
    ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0>> desiredTriggers;
    desiredTriggers.reserve(static_cast<unsigned>(desiredTechs.size() * 2u));
    for (const GameCore::TechTypes & tech : desiredTechs) {
        const GameCore::Definition::Boost * boost = GetBoostPtr(tech);
        if (boost) desiredTriggers.push_back(boost);
    }

    const GameCore::Game::Eras & gameEras = GameCore::Game::Eras::Get();
    GameCore::FixedPoint timeValue = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{gameEras.GetPlayerEraScorePerTechBoost(m_player->GetID())},
        GameCore::PSEUDOYIELD_GOLDENAGE_POINT, m_player, static_cast<GameCore::PlayerTypes>(-1));
    GameCore::FixedPoint discountedValue = ValueManager::DiscountTimedIncomeStream(
        timeValue, m_player->GetGrandStrategicAI().GetPlayerDiscount(), 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD));

    ManageBoosts(
        desiredTriggers,
        // Linux XP2 RVA 0x1fcb600
        // Linux XP2 RVA 0x1fcb620
        // Linux XP2 RVA 0x1fcb650
        [this, discountedValue](int id) {
            return discountedValue +
                   (m_player->GetResearchAI().TechValue(static_cast<GameCore::TechTypes>(id)) *
                    GameCore::FixedPoint{0.25f});
        },
                 // Linux XP2 RVA 0x1fcb7b0
                 [systemName](int id) {
                     String::Basic name;
                     const char * prefix = systemName;
                     const char * type =
                         Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(id))->GetTechnologyType();
                     name.Format("%s %s", prefix, type);
                     return name;
                 });
}

// Linux XP2 RVA 0x1fc9be0
void BoostManager::ManageBoosts(
    const ::Types::Vector<const GameCore::Definition::Boost *, ::Types::LinearAlloc::Default<1, 0>> & desiredBoosts,
    BoostPresentValue valueFcn, TreeSystemName nameFcn) {
    if (!m_player || m_player->IsHuman()) return;

    for (GameCore::AI::BoostManager::BoostManagement & ongoingSupport : m_managedBoosts) {
        if (!m_player->GetAiControlManager().Find(ongoingSupport.BehaviorTreeControlId))
            ongoingSupport.BehaviorTreeControlId = 0xffffffff;
    }
    auto eraseIt = std::remove_if(
        m_managedBoosts.begin(), m_managedBoosts.end(),
        // Linux XP2 RVA 0x1fcb820
        [](const GameCore::AI::BoostManager::BoostManagement & ongoingSupport) {
            return ongoingSupport.BehaviorTreeControlId == 0xffffffff;
        });
    m_managedBoosts.erase(eraseIt, m_managedBoosts.end());
    if (m_managedBoosts.size() >= m_allowedActiveBoosts) return;

    for (const GameCore::Definition::Boost * const & desiredBoost : desiredBoosts) {
        const int boostId = desiredBoost->GetBoostReference()->GetBoostValue();
        const GameCore::AI::BoostSupport & supportInfo = m_supportFunctions[boostId];
        if (supportInfo.BehaviorTreeName.IsEmpty() && supportInfo.OperationNameHash == 0xffffffff) continue;
        if (supportInfo.BoostTestFunction && supportInfo.BoostTestFunction(*desiredBoost, *m_player)) continue;

        bool hasUniquenessAlready = false;
        if (supportInfo.UniquenessHash != 0xffffffff) {
            for (GameCore::AI::BoostManager::BoostManagement & ongoingSupport : m_managedBoosts) {
                if (ongoingSupport.BoostUniquenessHash == static_cast<int>(supportInfo.UniquenessHash)) {
                    hasUniquenessAlready = true;
                    break;
                }
            }
        }
        if (hasUniquenessAlready) continue;

        GameCore::AI::GameModifierAnalysis analysis;
        analysis.TimeHorizon = 50;
        analysis.Building = m_player->GetCities().GetBuildBuilding(
            desiredBoost->GetBuildingReference()
                ? static_cast<GameCore::BuildingTypes>(static_cast<int>(
                      desiredBoost->GetBuildingReference()->GetCollectionIndex()))
                : static_cast<GameCore::BuildingTypes>(-1));
        analysis.Unit1 = m_player->GetUnits().GetBuildUnit(
            desiredBoost->GetUnit1Reference()
                ? static_cast<GameCore::UnitTypes>(static_cast<int>(desiredBoost->GetUnit1Reference()->GetCollectionIndex()))
                : static_cast<GameCore::UnitTypes>(-1));
        analysis.Unit2 = m_player->GetUnits().GetBuildUnit(
            desiredBoost->GetUnit2Reference()
                ? static_cast<GameCore::UnitTypes>(static_cast<int>(desiredBoost->GetUnit2Reference()->GetCollectionIndex()))
                : static_cast<GameCore::UnitTypes>(-1));
        analysis.District = m_player->GetDistricts().GetBuildDistrict(
            desiredBoost->GetDistrictReference()
                ? static_cast<GameCore::DistrictTypes>(static_cast<int>(
                      desiredBoost->GetDistrictReference()->GetCollectionIndex()))
                : static_cast<GameCore::DistrictTypes>(-1));
        analysis.Improvement = desiredBoost->GetImprovementReference()
                                   ? static_cast<GameCore::ImprovementTypes>(static_cast<int>(
                                         desiredBoost->GetImprovementReference()->GetCollectionIndex()))
                                   : static_cast<GameCore::ImprovementTypes>(-1);
        analysis.Technology = desiredBoost->GetBoostingTechReference()
                                  ? static_cast<GameCore::TechTypes>(static_cast<int>(
                                        desiredBoost->GetBoostingTechReference()->GetCollectionIndex()))
                                  : static_cast<GameCore::TechTypes>(-1);

        int desiredIndex;
        if (desiredBoost->GetTechnologyReference()) {
            desiredIndex = static_cast<int>(desiredBoost->GetTechnologyReference()->GetCollectionIndex());
            analysis.ExpectedBonusValue = valueFcn(desiredIndex).AsInt() >> 1;
        } else if (desiredBoost->GetCivicReference()) {
            desiredIndex = static_cast<int>(desiredBoost->GetCivicReference()->GetCollectionIndex());
            analysis.ExpectedBonusValue = valueFcn(desiredIndex).AsInt() >> 1;
        } else {
            desiredIndex = -1;
        }

        if (!supportInfo.BehaviorTreeName.IsEmpty()) {
            GameCore::AI::BehaviorTree::Manager & manager = m_player->GetBehaviorTreeManager();
            GameCore::AI::BehaviorTree::BehaviorTree * tree = manager.CreateOneUseBehaviorTree(
                supportInfo.BehaviorTreeName.c_str(), desiredIndex >= 0 ? nameFcn(desiredIndex).c_str() : "UNKNOWN");
            if (tree) {
                tree->AddToAiControl(*m_player, static_cast<GameCore::AI::Control::ControlPriority>(2));
                if (desiredBoost->GetBoostReference()->GetBoostValue() == 12)
                    analysis.BestImprovement = true;
                tree->AssignTrigger(analysis);
                m_managedBoosts.push_back();
                m_managedBoosts.back().BehaviorTreeControlId = tree->GetControlId();
                m_managedBoosts.back().BoostUniquenessHash = supportInfo.UniquenessHash;
            }
        } else if (supportInfo.OperationNameHash != 0xffffffff) {
            GameCore::AI::Operation::Operation * op = m_player->GetMilitaryAI().StartMilitaryOperation(
                supportInfo.OperationNameHash, GameCore::PlotCoord{}, true);
            if (op) {
                m_managedBoosts.push_back();
                m_managedBoosts.back().BehaviorTreeControlId = op->GetTreeControlId();
                m_managedBoosts.back().BoostUniquenessHash = supportInfo.UniquenessHash;
                const uint treeId = op->GetTreeManagerId();
                GameCore::AI::BehaviorTree::BehaviorTree * behaviorTree =
                    m_player->GetBehaviorTreeManager().FindById(treeId);
                if (behaviorTree) behaviorTree->AssignTrigger(analysis);
            }
        }
        if (m_managedBoosts.size() >= m_allowedActiveBoosts) break;
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fc97d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BoostManager & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

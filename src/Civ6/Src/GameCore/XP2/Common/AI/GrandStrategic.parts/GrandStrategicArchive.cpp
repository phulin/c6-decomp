// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Reconstruction/inc/c6ops.hpp"
#include "Reconstruction/inc/c6prog.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariable.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "au/GameCore/AI/GrandStrategicArchive.cpp.h"
#include <algorithm>
#include <functional>
#include <utility>

// The XP2 analysis records can unwind through their last fixed-point copy.

namespace GameCore::AI {

// Linux XP2 RVA 0x211e180
void GrandStrategic::Write(Serialization::OStream& stream) const {
    uint version = 12;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_cityPlanner;
    stream << m_primaryRegions;
    stream << m_expansionRegions;
    stream << m_tertiaryRegions;
    stream << m_settleCities;
    stream << m_doneIslandCheck;
    stream << m_isOnIsland;
    stream << m_commemorateEra;
    stream << m_victoryManager;
    stream << m_pseudoYieldPriorityBoost;
    stream << m_pseudoYieldAdjustments;
    stream << m_unitProduction;
    stream << m_yieldSensitivityBoost;
}

// Linux XP2 RVA 0x211e2b0
void GrandStrategic::Read(Serialization::IStream& stream) {
    uint version;
    int owner;
    stream >> version;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));

    stream >> m_cityPlanner;
    stream >> m_primaryRegions;
    stream >> m_expansionRegions;
    Serialization::ReadVersioned(stream, m_tertiaryRegions, version, 9, m_tertiaryRegions);

    if (version < 5) {
        ::Types::Vector<GameCore::AI::SiteEvaluationJob,
                        ::Types::LinearAlloc::Default<1, 0> > dummyVar;
        Serialization::ReadVersioned(stream, dummyVar, version, 3, dummyVar);
    }
    if (version < 3) {
        ::Types::Vector<GameCore::AI::SiteEvaluationJob,
                        ::Types::LinearAlloc::Default<1, 0> > dummyVar;
        GameCore::IdList regions;
        stream >> regions;
        for (unsigned int region : regions) {
            dummyVar.push_back();
            dummyVar.back().Initialize(static_cast<GameCore::PlayerTypes>(owner), region);
        }
    }

    Serialization::ReadVersioned(stream, m_settleCities, version, 5, m_settleCities);
    stream >> m_doneIslandCheck;
    Serialization::ReadVersioned(stream, m_isOnIsland, version, 6, false);
    Serialization::ReadVersioned(stream, m_commemorateEra, version, 11, false);

    auto& victoryManager = m_victoryManager.edit();
    Serialization::ReadVersioned(
        stream, victoryManager, version, 2, GameCore::AI::VictoryStrategy());

    if (version < 7) {
        Serialization::ReadVersioned(stream, m_pseudoYieldPriorityBoost,
                                     version, 4, m_pseudoYieldPriorityBoost);
    } else {
        stream >> m_pseudoYieldPriorityBoost;
    }
    m_pseudoYieldAdjustments.Reset(FixedPointT<8>(0));
    Serialization::ReadVersioned(stream, m_pseudoYieldAdjustments,
                                 version, 10, m_pseudoYieldAdjustments);
    Serialization::ReadVersioned(stream, m_unitProduction, version, 8, m_unitProduction);

    auto& yieldSensitivityBoost = m_yieldSensitivityBoost.edit();
    yieldSensitivityBoost.Reset(FixedPointT<8>(0));
    Serialization::ReadVersioned(stream, m_yieldSensitivityBoost,
                                 version, 12, m_yieldSensitivityBoost);

    if (m_pPlayer) {
        InitializeSignals();
        InitArchive();
        for (auto& settle : m_settleCities.edit()) {
            settle.InitializeFromLoad(
                // Linux XP2 RVA 0x2126320
                [this](const GameCore::Map::Plot::Instance* plot,
                       GameCore::AI::CitySettleSiteEvaluation& evaluation,
                       GameCore::AI::PlotEvaluation& scratchpad) {
                    return m_cityPlanner.get().EvaluateSettleLocation(
                        plot, evaluation, scratchpad);
                });
        }
    }
    m_unitProduction.Initialize(m_pPlayer);
}

// Linux XP2 RVA 0x21208b0
void GrandStrategic::InitArchive() {
    if (m_pPlayer->IsParticipant()) {
        m_syncArchive.SetID(GameCore::Player::ComponentID{
            m_pPlayer->GetID(), 0, GameCore::Player::ComponentID::AI_GRANDSTRATEGIC}.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }

    if (GlobalAi::HasAiPersonality(m_pPlayer)) {
        const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(m_pPlayer);
        auto& agendaHandler = Context::Globals::GetGame()->GetGlobalAi().GetAgendaHandler();
        auto& commemorationHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetCommemorationsHandler();
        auto& settlementHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetCitySettlementHandler();
        auto& unitPriorityHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetUnitPriorityHandler();
        auto& yieldBonusHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetYieldBonusHandler();
        auto& yieldSensitivityHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetYieldSensitivityHandler();
        auto& pseudoYieldBonusHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetPseudoYieldBonusHandler();
        auto& projectHandler = Context::Globals::GetGame()->GetGlobalAi().GetProjectsHandler();

        if (type == static_cast<GameCore::LeaderTypes>(-1)) {
            m_favoredAgendas.assign(Definitions::GetAgendaDefinitions().GetCount(), 0);
            m_favoredCommemorations.assign(
                Definitions::GetCommemorationTypeDefinitions().GetCount(), 0);
            m_settlementValues.assign(Definitions::GetSettlementPreferenceDefinitions().GetCount(), 0);
            m_unitPriorityBoost.assign(Definitions::GetUnitDefinitions().GetCount(), 0);
            m_yieldPriorityBoost.assign(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
            m_favoredProjects.assign(Definitions::GetProjectDefinitions().GetCount(), 0);
            m_yieldSensitivity.Reset(FixedPointT<8>(0));
        } else {
            const char* leaderName =
                Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(type))->GetLeaderType();
            agendaHandler.ExecuteLeaderQuery(
                m_favoredAgendas, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            commemorationHandler.ExecuteLeaderQuery(
                m_favoredCommemorations, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            settlementHandler.ExecuteLeaderQuery(
                m_settlementValues, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            unitPriorityHandler.ExecuteLeaderQuery(
                m_unitPriorityBoost, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            yieldBonusHandler.ExecuteLeaderQuery(
                m_yieldPriorityBoost, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            yieldSensitivityHandler.ExecuteLeaderQuery(
                m_yieldSensitivity.edit(), leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            pseudoYieldBonusHandler.ExecuteLeaderQuery(
                m_pseudoYieldPriorityBoost.edit(), leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
            projectHandler.ExecuteLeaderQuery(
                m_favoredProjects, leaderName,
                m_pPlayer->GetCivilizationType(), m_pPlayer->GetHandicap());
        }
    }

    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> queryStr;
    queryStr = "SELECT scenario.CommandName, scenario.TargetHeuristic FROM ScenarioSpecificCommand scenario "
               "WHERE scenario.TraitName IN ( SELECT TraitType FROM CivilizationTraits "
               "WHERE CivilizationType = ? )";
    auto* connection = Context::Globals::GetContext()->GetGameplayDatabase();
    Database::QueryPtr query(connection->Query(queryStr.c_str(), -1));
    const auto* civilizationDef =
        Definitions::GetCivilizationDefinitions().Find(
            static_cast<unsigned int>(m_pPlayer->GetCivilizationType()));
    if (civilizationDef) {
        const char* civilizationName = civilizationDef->GetCivilizationType();
        query->Reset();
        query->BindText(1, civilizationName, -1);
        while (query->Step()) {
            m_scenarioSpecificCommands.push_back();
            m_scenarioSpecificCommands.back().first = query->GetText(0);
            m_scenarioSpecificCommands.back().second = query->GetText(1);
        }
    }
}

} // namespace GameCore::AI

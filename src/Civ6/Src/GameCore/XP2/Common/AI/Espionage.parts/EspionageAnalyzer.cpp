#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyDisruptRocketry.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGreatWorkHeist.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyRecruitPartisans.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySabotageProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySiphonFunds.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyStealTechBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFabricateScandal.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFomentUnrest.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyNeutralizeGovernor.h"
#include "au/GameCore/AI/EspionageAnalyzer.cpp.h"

#include <algorithm>
#include <iterator>

template FixedPointT<8>::FixedPointT(const FixedPointT<8>&);

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_GPP_ARTIST;
} // namespace GameCore

namespace GameCore::AI {

// Linux XP2 RVA 0x20b0180
void EspionageAnalyzer::Execute(const uint32 nThreadID) {
    using ::GameCore::Unit::Operations::SpyDisruptRocketry;
    using ::GameCore::Unit::Operations::SpyGreatWorkHeist;
    using ::GameCore::Unit::Operations::SpyRecruitPartisans;
    using ::GameCore::Unit::Operations::SpySabotageProduction;
    using ::GameCore::Unit::Operations::SpySiphonFunds;
    using ::GameCore::Unit::Operations::SpyStealTechBoost;
    namespace XP1 = ::GameCore::Unit::Operations::XP1;

    if (m_analyzers) {
        const Player::Instance& player = Player::Manager::GetInstance().GetPlayer(m_playerId);
        for (EspionageCityAnalysis& analysis : *m_analyzers) {
            std::fill(std::begin(analysis.m_actionValues), std::end(analysis.m_actionValues),
                      ValueManager::INVALID_PV);

            const City::Instance* city = City::CManager::GetCity(analysis.m_cityId);
            if (!city) continue;
            const Player::Instance& owner = Player::Manager::GetInstance().GetPlayer(analysis.m_cityId.GetOwner());

            if (owner.IsMinor()
                && Definitions::GetUnitOperationDefinitions().Find(XP1::SpyFabricateScandal::GetOperationHash())
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::FABRICATE_SCANDAL),
                    city->GetLocation())) {
                if (player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity())) {
                    const int envoysRemoved =
                        Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED();
                    FixedPoint value = ValueManager::InfluenceValue(
                        envoysRemoved, player.GetGrandStrategicAI().GetPlayerDiscount(), 0,
                        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD), player, owner,
                        &owner.GetDiplomaticAI().GetInfluenceModifiers());
                    if (owner.GetInfluence().GetSuzerain() != PlayerTypes(-1)
                        && owner.GetInfluence().GetSuzerain() != player.GetID()
                        && owner.GetInfluence().GetMostTokensReceived()
                                - owner.GetInfluence().GetTokensReceived(player.GetID()) <= envoysRemoved) {
                        value += FixedPoint(75);
                        if (player.GetDiplomacy().HasDenounced(owner.GetInfluence().GetSuzerain())
                            || player.GetDiplomacy().IsAtWarWith(owner.GetInfluence().GetSuzerain()))
                            value += FixedPoint(75);
                    }
                    for (const auto& major : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (major != &player && Player::Governors::Get(major).GetAssignedGovernor(city)) {
                            value += FixedPoint(25);
                            if (player.GetDiplomacy().HasDenounced(major->GetID())
                                || player.GetDiplomacy().IsAtWarWith(major->GetID()))
                                value += FixedPoint(25);
                        }
                    }
                    analysis.m_actionValues[static_cast<int>(EspionageAct::FABRICATE_SCANDAL)] = 0;
                }
            }

            if (!owner.IsMajor() || owner.GetID() == m_playerId) continue;
            if (player.GetDiplomacy().IsPromiseMade(owner.GetID(), PromiseTypes::PROMISE_DONT_SPY_ON_ME, nullptr,
                                                    nullptr, nullptr))
                continue;

            if (owner.GetID() != m_playerId
                && static_cast<int>(player.GetDiplomacy().GetVisibilityOn(owner.GetID())) <= 3
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::LISTENING_POST),
                    city->GetLocation())) {
                FixedPoint value(static_cast<int>(player.GetDiplomacy().GetVisibilityOn(owner.GetID())));
                value += FixedPoint(owner.GetScore() > player.GetScore() ? 2 : 0);
                analysis.m_actionValues[static_cast<int>(EspionageAct::LISTENING_POST)] = value;
            }

            const TechTypes tech = SpyStealTechBoost::FindBestBoostToSteal(m_playerId, owner.GetID());
            if (tech != TechTypes(-1)) {
                const auto* operation =
                    Definitions::GetUnitOperationDefinitions().Find(SpyStealTechBoost::GetOperationHash());
                if (operation
                    && city->GetDistricts().GetDistrict(
                        static_cast<DistrictTypes>(operation->GetTargetDistrictReference()->GetCollectionIndex()), true)
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::STEAL_TECH_BOOST),
                        city->GetDistricts().GetDistrict(
                            static_cast<DistrictTypes>(operation->GetTargetDistrictReference()->GetCollectionIndex()),
                            true)->GetLocation())) {
                    analysis.m_actionValues[static_cast<int>(EspionageAct::STEAL_TECH_BOOST)] =
                        player.GetResearchAI().TechValue(tech);
                }
            }

            for (int i = 0; i < city->GetDistricts().GetNumDistricts(false, false, false, false, false); ++i) {
                const District::Instance* district = city->GetDistricts().GetDistrictByIndex(i);
                if (!Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::FABRICATE_SCANDAL),
                        district->GetLocation())
                    && SpyGreatWorkHeist::FindBestGreatWorkToSteal(m_playerId, district) != GreatWorkListIndex(-1)) {
                    analysis.m_actionValues[static_cast<int>(EspionageAct::STEAL_GREAT_WORK)] =
                        ValueManager::NormalizePseudoYields(FixedPoint(250), PSEUDOYIELD_GPP_ARTIST, &player,
                                                            PlayerTypes(-1));
                }
            }

            const auto* sabotage =
                Definitions::GetUnitOperationDefinitions().Find(SpySabotageProduction::GetOperationHash());
            if (sabotage
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(sabotage->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(sabotage->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::SABOTAGE_PRODUCTION),
                        district->GetLocation())) {
                    FixedPoint value(0);
                    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildings;
                    city->GetBuildings().GetBuildingsAtLocation(district->GetPlot()->GetIndex(), buildings);
                    for (const BuildingTypes& building : buildings)
                        value += FixedPoint(
                            Definitions::GetBuildingDefinitions().At(static_cast<uint>(building))->GetCost() * 0.5f);
                    value = ValueManager::NormalizeYields(value, YIELD_PRODUCTION, &player);
                    analysis.m_actionValues[static_cast<int>(EspionageAct::SABOTAGE_PRODUCTION)] = value;
                }
            }

            const auto* siphon = Definitions::GetUnitOperationDefinitions().Find(SpySiphonFunds::GetOperationHash());
            if (siphon
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(siphon->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(siphon->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::STEAL_FUNDS),
                        district->GetLocation())) {
                    FixedPoint value = city->GetYield(YIELD_GOLD) * FixedPoint(siphon->GetTurns());
                    value = ValueManager::NormalizeYields(value, YIELD_GOLD, &player);
                    analysis.m_actionValues[static_cast<int>(EspionageAct::STEAL_FUNDS)] = value;
                }
            }

            const auto* partisans =
                Definitions::GetUnitOperationDefinitions().Find(SpyRecruitPartisans::GetOperationHash());
            const bool isFriend = player.GetDiplomacy().HasDeclaredFriendship(owner.GetID());
            if (partisans && !isFriend
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(partisans->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(partisans->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::RECRUIT_PARTISANS),
                        district->GetLocation())) {
                    const CityKnowledge* known = player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity());
                    if (known)
                        analysis.m_actionValues[static_cast<int>(EspionageAct::RECRUIT_PARTISANS)] =
                            ValueManager::CityValue(*known, &player);
                }
            }

            const auto* rocketry =
                Definitions::GetUnitOperationDefinitions().Find(SpyDisruptRocketry::GetOperationHash());
            if (rocketry
                && city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(rocketry->GetTargetDistrictReference()->GetCollectionIndex()), true)) {
                const District::Instance* district = city->GetDistricts().GetDistrict(
                    static_cast<DistrictTypes>(rocketry->GetTargetDistrictReference()->GetCollectionIndex()), true);
                if (district && district->IsComplete()
                    && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                        m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::DISRUPT_ROCKETRY),
                        district->GetLocation())) {
                    if (player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity())) {
                        FixedPoint value((player.GetDiplomaticAI().GetNumMajorsMet()
                                          - player.GetDiplomaticAI().GetThreatRanking(owner.GetID())) * 150);
                        if (city->GetBuildQueue().GetCurrentProductionProject() != ProjectTypes(-1)
                            && Definitions::GetProjectDefinitions()
                                   .At(static_cast<uint>(city->GetBuildQueue().GetCurrentProductionProject()))
                                   ->IsSpaceRace())
                            value *= FixedPoint(3);
                        analysis.m_actionValues[static_cast<int>(EspionageAct::DISRUPT_ROCKETRY)] = value;
                    }
                }
            }

            if (Definitions::GetUnitOperationDefinitions().Find(XP1::SpyFomentUnrest::GetOperationHash())
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::FOMENT_UNREST),
                    city->GetLocation())) {
                const CityKnowledge* known = player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity());
                if (known
                    && ((known->GetLoyaltyChange() < FixedPoint(0) && known->GetNextHighestIdentity() == m_playerId)
                        || (player.GetDiplomacy().IsAtWarWith(known->GetOwner())
                            && known->GetLoyalty() < FixedPoint(20))))
                    analysis.m_actionValues[static_cast<int>(EspionageAct::FOMENT_UNREST)] =
                        ValueManager::CityValue(*known, &player);
            }

            if (Definitions::GetUnitOperationDefinitions().Find(XP1::SpyNeutralizeGovernor::GetOperationHash())
                && !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                    m_playerId, Espionage::GetUnitOperationOperationType(EspionageAct::NEUTRALIZE_GOVERNOR),
                    city->GetLocation())) {
                const CityKnowledge* known = player.GetTargets().GetKnowledgeBase().GetKnownCity(analysis.GetCity());
                if (known
                    && (player.GetDiplomacy().HasDenounced(known->GetOwner())
                        || player.GetDiplomacy().IsAtWarWith(known->GetOwner()))
                    && Player::Governors::Get(owner).GetAssignedGovernor(known->GetId()))
                    analysis.m_actionValues[static_cast<int>(EspionageAct::NEUTRALIZE_GOVERNOR)] =
                        ValueManager::CityValue(*known, &player);
            }

            if (analysis.m_numCaptures > 0) {
                for (FixedPoint& value : analysis.m_actionValues)
                    if (value > FixedPoint(0)) value -= FixedPoint(analysis.m_numCaptures * 150);
            }
        }
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

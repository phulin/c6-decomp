#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/EspionageAnalyzer.hpp"
#include "GameCore/AI/EspionageCityAnalysis.inl"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Operations/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFomentUnrest.hpp"
#include "GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.hpp"

#include <algorithm>
#include <iterator>

template FixedPointT<8>::FixedPointT(const FixedPointT<8>&);

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_GPP_ARTIST;
} // namespace GameCore

namespace GameCore::AI {

// Linux XP2 RVA 0x20b0140
EspionageAnalyzer::EspionageAnalyzer() {
    m_analyzers = nullptr;
    m_playerId = static_cast<PlayerTypes>(-1);
    m_isUpdated = false;
}

// Linux XP2 RVA 0x20b0170
void EspionageAnalyzer::Initialize(
    ::Types::Vector<EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0>>& analyzers, PlayerTypes playerId) {
    m_analyzers = &analyzers;
    m_playerId = playerId;
    m_isUpdated = false;
}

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

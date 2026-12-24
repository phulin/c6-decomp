#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/ObjectPairing/IDArray.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/ImprovementPlotVec.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Events/ImprovementEvent/EventSubTypes.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Tag/Repository.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Types/Functions.inl"
#include "GameCore/Unit/Instance.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

namespace GameCore { extern YieldTypes YIELD_GOLD, YIELD_FAITH; }

// Linux XP2 RVA 0x2bea950
void GameCore::Rules::Improvements::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8c0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xd23c514a) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bea8e0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd23c514a; }

// Linux XP2 RVA 0x2bec1b0
uint Instance::GetID() const { return 0xd23c514a; }

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8f0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Improvements

// Linux XP2 RVA 0x2bea930
void GameCore::Rules::Improvements::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bebea0
void GameCore::Rules::Improvements::Instance::HandleImprovementVisResets(GameCore::PlayerTypes) {}

// Linux XP2 RVA 0x2bea990
void GameCore::Rules::Improvements::Instance::UnitMoved(
    GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation) {
    const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    UnitActivateImprovement(pkUnit, pkPlot);
    UnitTakeMovementDamage(pkUnit, kPreviousLocation);
}

// Linux XP2 RVA 0x2bea9e0
bool GameCore::Rules::Improvements::Instance::UnitActivateImprovement(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    const GameCore::ImprovementTypes eBarbCampImprovementType =
        GameCore::Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (pkUnit) {
        if (pkUnit->IsBarbarian()) return false;
        GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        if (eImprovement == GameCore::ImprovementTypes(-1)) return false;
        const GameCore::Definition::ImprovementReference pkImprovementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovement));
        GameCore::Context::Globals::EditMap();
        const GameCore::Barbarian::Manager & kBarbarianManager = GameCore::Barbarian::Manager::Get();
        const bool bClansActive = kBarbarianManager.GetClansManager().IsActive();
        if (eImprovement == eBarbCampImprovementType && bClansActive) {
            GameCore::Barbarian::Manager::Edit().EditClansManager().OnUnitEnterBarbarianCamp(pkUnit, pkPlot);
            return true;
        }
        bool bCanRemove = pkImprovementDef->IsRemoveOnEntry();
        if (!bCanRemove) return false;
        GameCore::Player::Instance & kPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
        GameCore::ImprovementTypes modifiedGoody = kPlayer.GetModifiedGoody(eImprovement);
        if (pkPlot->IsGoodyHut() ||
            (modifiedGoody != GameCore::ImprovementTypes(-1) &&
             GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
            if (!kPlayer.IsMajor()) return false;
        }
        bCanRemove = true;
        if (pkUnit->GetDefinition() && pkUnit->GetDefinition()->IsMakeTradeRoute()) bCanRemove = false;
        const GameCore::UnitTypes eUnitTypeIndex = GameCore::Types::GetIndex(pkUnit->GetType());
        if (eUnitTypeIndex != GameCore::UnitTypes(-1) &&
            GameCore::Context::Globals::GetTags()->HasTag(
                GameCore::Types::GetHash(pkUnit->GetType()), "CLASS_RELIGIOUS_ALL")) {
            bCanRemove = false;
        }
        if (!bCanRemove) return false;

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xf391d7b3), pkPlot->GetLocation(), 0);
        if (pkPlot->IsGoodyHut() ||
            (modifiedGoody != GameCore::ImprovementTypes(-1) &&
             GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
            kPlayer.EditGoodyHut().ApplyGoodyHut(
                pkUnit, pkPlot, modifiedGoody == GameCore::ImprovementTypes(-1) ? eImprovement : modifiedGoody);
        }

        int iGold = pkImprovementDef->GetDispersalGold() +
            kPlayer.GetTreasury().GetGoldDispersalForImprovmenet(eImprovement).AsInt();
        GameCore::Events::ImprovementEvent::EventSubTypes eActivationSubType =
            GameCore::Events::ImprovementEvent::EventSubTypes::NONE;
        if (iGold != 0) {
            iGold = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iGold);
            kPlayer.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(iGold));
            const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkPlot->GetLocation());
            if (bVisible) {
                Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION");
                szString << iGold;
                GameCore::Reporting::Event::Type hType(0x45b517d6, static_cast<uint>(GameCore::YIELD_GOLD));
                GameCore::Reporting::Event::Send(
                    hType, pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
            int iFaith = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                kPlayer.GetReligion().GetFaithFromDispersal());
            if (iFaith > 0) {
                kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(iFaith));
                if (bVisible) {
                    Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_FAITH");
                    szString << iFaith;
                    GameCore::Reporting::Event::Type hType(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH));
                    GameCore::Reporting::Event::Send(
                        hType, pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            }
            eActivationSubType = GameCore::Events::ImprovementEvent::EventSubTypes::GOLD;
            int iHealing = kPlayer.GetHealingFromDispersal();
            if (iHealing > 0) {
                pkUnit->ChangeDamage(-iHealing);
                if (bVisible) {
                    Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_HEALING");
                    szString << iHealing;
                    GameCore::Reporting::Event::Type hType(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH));
                    GameCore::Reporting::Event::Send(
                        hType, pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            }
        }
        GameCore::Reporting::Event::Type hEventType(
            0xd857b21b, static_cast<uint>(eActivationSubType));
        GameCore::Reporting::Event::Send(
            hEventType, pkUnit->GetComponentID(), pkUnit->GetLocation(), static_cast<int>(eImprovement),
            static_cast<int>(pkPlot->GetImprovementOwner()), iGold);
        GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
            const_cast<GameCore::Map::Plot::Instance *>(pkPlot), GameCore::ImprovementTypes(-1),
            GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
        if (eImprovement == eBarbCampImprovementType) kPlayer.EditStats().ChangeBarbarianCampsCleared(1);
        GameCore::Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Dispatch(eImprovement, pkUnit);
        uint32 replaceImprovHash = pkImprovementDef->GetImprovementOnRemoveHash();
        if (replaceImprovHash != 0) {
            GameCore::ImprovementTypes replaceImprov = GameCore::Types::GetIndex(
                GameCore::ImprovementTypes(replaceImprovHash));
            if (replaceImprov != GameCore::ImprovementTypes(-1)) {
                GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
                    const_cast<GameCore::Map::Plot::Instance *>(pkPlot),
                    replaceImprov, GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
            }
        }
        return true;
    }

    if (!pkPlot) return false;
    if (pkPlot->GetOwner() == GameCore::PlayerTypes(-1)) return false;
    GameCore::Player::Instance & kPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(pkPlot->GetOwner());
    if (kPlayer.IsBarbarian()) return false;
    GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    if (eImprovement == GameCore::ImprovementTypes(-1)) return false;
    const GameCore::Definition::ImprovementReference pkImprovementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(eImprovement));
    bool bCanRemove = pkImprovementDef->IsRemoveOnEntry();
    if (eImprovement != eBarbCampImprovementType && !bCanRemove) return false;
    GameCore::ImprovementTypes modifiedGoody = kPlayer.GetModifiedGoody(eImprovement);
    if (pkPlot->IsGoodyHut() ||
        (modifiedGoody != GameCore::ImprovementTypes(-1) &&
         GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
        if (!kPlayer.IsMajor()) return false;
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xf391d7b3), pkPlot->GetLocation(), 0);
    if (pkPlot->IsGoodyHut() ||
        (modifiedGoody != GameCore::ImprovementTypes(-1) &&
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
        kPlayer.EditGoodyHut().ApplyGoodyHut(
            nullptr, pkPlot, modifiedGoody == GameCore::ImprovementTypes(-1) ? eImprovement : modifiedGoody);
    }
    int iGold = pkImprovementDef->GetDispersalGold() +
        kPlayer.GetTreasury().GetGoldDispersalForImprovmenet(eImprovement).AsInt();
    GameCore::Events::ImprovementEvent::EventSubTypes eActivationSubType =
        GameCore::Events::ImprovementEvent::EventSubTypes::NONE;
    const GameCore::Barbarian::Manager & kBarbarianManager = GameCore::Barbarian::Manager::Get();
    if (iGold != 0) {
        if (!kBarbarianManager.GetClansManager().IsActive()) {
            kPlayer.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(iGold));
            const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkPlot->GetLocation());
            if (bVisible) {
                GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
                if (kPlotCity != GameCore::Player::ComponentID(nullptr)) {
                    const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(
                        pkPlot->GetCityAttributes().GetOwningCity());
                    Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION");
                    szString << iGold;
                    GameCore::Reporting::Event::Type hEventType(0x45b517d6, static_cast<uint>(GameCore::YIELD_GOLD));
                    GameCore::Reporting::Event::Send(
                        hEventType, pCity->GetComponentID(), pkPlot->GetLocation(), szString);
                }
            }
            int iFaith = kPlayer.GetReligion().GetFaithFromDispersal();
            eActivationSubType = GameCore::Events::ImprovementEvent::EventSubTypes::GOLD;
            if (iFaith > 0) {
                kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(iFaith));
                if (bVisible) {
                    GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
                    if (kPlotCity != GameCore::Player::ComponentID(nullptr)) {
                        const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(
                            pkPlot->GetCityAttributes().GetOwningCity());
                        Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_FAITH");
                        szString << iFaith;
                        GameCore::Reporting::Event::Type hEventType(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH));
                        GameCore::Reporting::Event::Send(
                            hEventType, pCity->GetComponentID(), pkPlot->GetLocation(), szString);
                    }
                }
            }
        }
    }
    GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
    if (kPlotCity != GameCore::Player::ComponentID(nullptr)) {
        const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        GameCore::Reporting::Event::Type hEventType(
            0xd857b21b, static_cast<uint>(eActivationSubType));
        GameCore::Reporting::Event::Send(hEventType, pCity->GetComponentID(), pkPlot->GetLocation(),
            static_cast<int>(eImprovement), static_cast<int>(pkPlot->GetImprovementOwner()),
            static_cast<int>(modifiedGoody));
    }
    GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
        const_cast<GameCore::Map::Plot::Instance *>(pkPlot), GameCore::ImprovementTypes(-1),
        GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
    return true;
}

// Linux XP2 RVA 0x2beb550
int GameCore::Rules::Improvements::Instance::UnitTakeMovementDamage(
    GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation) {
    if (!pkUnit) return 0;
    if (pkUnit->IsDelayedDeath()) return 0;
    if (!pkUnit->GetPlot()) return 0;
    const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    GameCore::Player::Instance & kPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
    const GameCore::Player::Diplomacy & kPlayerDiplomacy = kPlayer.GetDiplomacy();
    const GameCore::Map::Plot::Instance * pkPrevPlot = pkMap->GetPlot(kPreviousLocation);
    if (!pkPrevPlot) return 0;
    int iPlayerDamage[64] = {};
    int iDamageDealt = 0;
    const GameCore::Map::Plot::Instance * pkCenterPlot = pkPlot;
    int iPropertyIncrementValue = 1;
    // Linux XP2 RVA 0x2bebfa0
    auto tilecheck = [this, &iDamageDealt, &iPlayerDamage, &pkCenterPlot, &kPlayerDiplomacy,
                      &iPropertyIncrementValue](const GameCore::Map::Plot::Instance * pkOtherPlot) {
        if (!pkOtherPlot) return;
        if (pkOtherPlot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
        if (pkOtherPlot->GetImprovementOwner() == GameCore::PlayerTypes(-1) ||
            pkOtherPlot->IsImprovementPillaged()) return;
        if (!kPlayerDiplomacy.IsAtWarWith(pkOtherPlot->GetImprovementOwner())) return;
        const GameCore::Definition::Improvement * const pkImprovementDef =
            GameCore::Definitions::GetImprovementDefinitions().Find(
                static_cast<uint>(pkOtherPlot->GetImprovementType()));
        if (!pkImprovementDef) return;
        if (pkOtherPlot->GetLocation() == pkCenterPlot->GetLocation()) {
            const GameCore::Definition::Property * pProp = pkImprovementDef->FindProperty(0x7d27db83);
            if (!pProp) return;
            if (static_cast<int>(*pProp) <= 0) return;
            iDamageDealt += static_cast<int>(*pProp);
            iPlayerDamage[static_cast<int>(pkOtherPlot->GetImprovementOwner())] +=
                static_cast<int>(*pProp);
        } else {
            const GameCore::Definition::Property * pProp = pkImprovementDef->FindProperty(0x8634aa0f);
            if (!pProp) return;
            if (static_cast<int>(*pProp) <= 0) return;
            iDamageDealt += static_cast<int>(*pProp);
            iPlayerDamage[static_cast<int>(pkOtherPlot->GetImprovementOwner())] +=
                static_cast<int>(*pProp);
        }
        HandleImprovementVisUpdates(pkOtherPlot, iPropertyIncrementValue);
    };
    pkMap->IterateNeighbors(pkCenterPlot, 1, tilecheck);
    GameCore::Unit::Manager::Edit().ChangeDamage(pkUnit, iDamageDealt, GameCore::PlayerTypes(-1));
    for (const GameCore::PlayerTypes ePlayer : GameCore::Context::Globals::GetPlayerManager().GetAliveIDs()) {
        if (iPlayerDamage[static_cast<int>(ePlayer)] > 0) {
            GameCore::Game::GetInstance().GetSignals().OnUnitTakeDefenseDamage.Dispatch(
                pkUnit, ePlayer, iPlayerDamage[static_cast<int>(ePlayer)]);
        }
    }
    iPropertyIncrementValue = -1;
    pkCenterPlot = pkPrevPlot;
    pkMap->IterateNeighbors(pkCenterPlot, 1, tilecheck);
    if (iDamageDealt != 0) {
        pkUnit->EditDynamicProperties().SetVariant(0xa281ca07, pkPlot->GetIndex());
    }
    return iDamageDealt;
}

// Linux XP2 RVA 0x2beb930
void GameCore::Rules::Improvements::Instance::ExecuteImprovementCaptures(
    GameCore::Player::Instance * pkOwningPlayer) {
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    const GameCore::Player::ImprovementPlotVec & ownedImprovementPlotIDs =
        pkOwningPlayer->GetImprovements().GetImprovementPlots();
    for (const int & ownedImprovementPlotID : ownedImprovementPlotIDs) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(ownedImprovementPlotID);
        if (!pkPlot) continue;
        GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        const GameCore::Definition::ImprovementReference & improvementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
        if (!improvementDef || !improvementDef->IsCanBuildOutsideTerritory() ||
            !improvementDef->IsCapturable() ||
            !pkOwningPlayer->GetImprovements().IsOccupiedByEnemy(ownedImprovementPlotID)) continue;
        if (improvementDef->GetAirSlots() > 0) {
            GameCore::ObjectPairing::Manager & kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
                    GameCore::Player::ComponentID kImprovementID = pkPlot->GetImprovementID();
        if (kImprovementID != kPairingMgr.GetParent(kImprovementID)) {
                const GameCore::ObjectPairing::IDArray kChildArray = kPairingMgr.GetChildren(kImprovementID);
                for (GameCore::ObjectPairing::IDArray::const_iterator it = kChildArray.begin();
                     it != kChildArray.end(); ++it) {
                    if (it->GetType() != 1) continue;
                    GameCore::Unit::Instance * unit = GameCore::Unit::CManager::EditUnit(
                        GameCore::Player::ComponentID(&*it));
                    if (!unit) continue;
                    if (GameCore::Unit::Manager::Edit().TryReBase(unit, pkPlot, true)) continue;
                    Localization::String szMessage =
                        Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
                    Localization::String szSummary =
                        Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
                    szSummary << unit->GetName();
                    const GameCore::PlayerTypes ePlayer = unit->GetOwner();
                    GameCore::Reporting::Notification::Type hType(0xf9daff70);
                    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
                    GameCore::Reporting::Notification::Send(ePlayer, hType, kLocation, szMessage, szSummary);
                    GameCore::Unit::Manager::Edit().Kill(unit, true, GameCore::PlayerTypes(-1));
                }
            }
        }
        GameCore::PlayerTypes eOccupyingPlayer =
            pkOwningPlayer->GetImprovements().GetOccupyingPlayer(pkPlot->GetIndex());
        const GameCore::Player::CityID cityId = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const & city = GameCore::City::CManager::GetCity(cityId);
        if (city) continue;
        GameCore::Map::Improvement::Builder & kBuilder = pkMap->GetImprovementBuilder();
        if (eOccupyingPlayer == GameCore::PlayerTypes(-1)) continue;
        kBuilder.SetImprovementType(pkPlot->GetX(), pkPlot->GetY(), GameCore::ImprovementTypes(-1),
            GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
        kBuilder.SetImprovementType(pkPlot->GetX(), pkPlot->GetY(), eImprovement,
            eOccupyingPlayer, GameCore::DirectionTypes(-1), false);
    }
}

// Linux XP2 RVA 0x2bebd00
void GameCore::Rules::Improvements::Instance::HandleImprovementVisUpdates(
    const GameCore::Map::Plot::Instance * pkPlot, int iIncrementValue) {
    if (!pkPlot) return;
    if (pkPlot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
    const GameCore::Definition::ImprovementReference improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(pkPlot->GetImprovementType()));
    if (!improvementDef) return;
    const GameCore::Definition::Property * pProp = improvementDef->FindProperty(0x1f3a39fa);
    if (!pProp) return;
    if (static_cast<int>(*pProp) <= 0) return;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return;
    GameCore::Map::Plot::Instance * pkPlotNonConst = pkMap->EditPlot(pkPlot->GetLocation());
    if (!pkPlotNonConst) return;
    const Data::TypedVariant * pState = pkPlot->GetImprovement().GetProperties().FindVariant(0xd4c291d2);
    int iOldValue = 0;
    if (pState) iOldValue = static_cast<int>(*pState);
    pkPlotNonConst->EditImprovement().EditProperties().SetVariant(
        0xd4c291d2, iOldValue + iIncrementValue < 0 ? 0 : iOldValue + iIncrementValue);
    if (iOldValue != 0 && iOldValue + iIncrementValue == 0) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x30ae2a3d, 0xb973bf06), pkPlot->GetLocation());
    }
    if (iOldValue == 0 && iOldValue + iIncrementValue != 0) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x30ae2a3d, 0x6461324a), pkPlot->GetLocation());
    }
}

namespace GameCore::Rules::Improvements {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bea830
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Improvement.cpp",
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bea8b0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bea920
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bea940
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bea960
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Improvements

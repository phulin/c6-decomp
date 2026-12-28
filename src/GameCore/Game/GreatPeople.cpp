#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Context/Globals.hpp"
#include <climits>
#include <EASTL/algorithm.h>
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "String/Basic.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definition/GreatPersonIndividualReferences.inl"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/StartEra.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/AI/AiEvent.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/TextProvider.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Random.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "AutoVariable/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "au/GameCore/Game/GreatPeople.cpp.h"

namespace GameCore { extern YieldTypes YIELD_FAITH, YIELD_GOLD; }
namespace GameCore::AI { extern AiEvent AI_EVENT_MANAGE_GREAT_PERSON; }

namespace GameCore::Game {

// Linux XP2 RVA 0x29ce340
String::Basic GreatPeople::TimelineEntry::toLogString() const {
    String::Basic text("");
    text.Format("%s, %s, %s, %d, %d, %d",
        m_eIndividual == static_cast<GreatPersonIndividualTypes>(-1) ? "No one" :
            Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(m_eIndividual))->GetGreatPersonIndividualType(),
        m_eClass == static_cast<GreatPersonClassTypes>(-1) ? "No class" :
            Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(m_eClass))->GetGreatPersonClassType(),
        m_eEra == EraTypes::NO_ERA ? "Unknown era" :
            Definitions::GetEraDefinitions().At(static_cast<uint>(m_eEra))->GetEraType(),
        m_iCost, static_cast<int>(m_eClaimant), m_iTurnGranted);
    return text;
}

// Linux XP2 RVA 0x29d0e10
void GreatPeople::GetActionNameText(GreatPersonIndividualTypes eIndividual, String::Basic& sText,
                                    bool bIncludePastGreatWorks) const {
    sText = "";
    if (eIndividual == static_cast<GreatPersonIndividualTypes>(-1)) return;

    auto* game = Context::Globals::GetGame();
    const auto* individual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!game || !individual) return;

    if (individual->GetActionNameTextOverride()) {
        sText = Localization::Lookup(individual->GetActionNameTextOverride()).toUTF8();
        return;
    }
    const auto* personClass = individual->GetGreatPersonClassReference();
    if (!personClass) return;
    const auto* unit = personClass->GetUnitReference();
    if (!unit) return;

    if (unit->IsFoundReligion()) {
        sText = Localization::Lookup("LOC_GREATPERSON_ACTION_NAME_FOUND_RELIGION").toUTF8();
    } else if (individual->GetGreatWorkCollection().GetCount()) {
        if (bIncludePastGreatWorks || Culture::Get().CanAddGreatWork(eIndividual))
            sText = Localization::Lookup("LOC_GREATPERSON_ACTION_NAME_CREATE_GREAT_WORK").toUTF8();
    } else if (individual->GetActionCharges() > 0) {
        sText = Localization::Lookup("LOC_GREATPERSON_ACTION_NAME_DEFAULT").toUTF8();
    }
}

// Linux XP2 RVA 0x29d1c90
void GreatPeople::GetActionEffectText(GreatPersonIndividualTypes eIndividual, String::Basic& sText,
                                      bool bIncludePastGreatWorks) const {
    sText = "";
    if (eIndividual == static_cast<GreatPersonIndividualTypes>(-1)) return;

    auto* game = Context::Globals::GetGame();
    const auto* individual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!game || !individual) return;

    if (individual->GetActionEffectTextOverride()) {
        sText = Localization::Lookup(individual->GetActionEffectTextOverride()).toUTF8();
        return;
    }
    const auto* personClass = individual->GetGreatPersonClassReference();
    if (!personClass) return;
    const auto* unit = personClass->GetUnitReference();
    if (!unit) return;
    auto* effects = game->GetGameEffects();
    if (!effects) return;

    if (unit->IsFoundReligion())
        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_EFFECT_FOUND_RELIGION").toUTF8();

    if (individual->GetGreatWorkCollection().GetCount() &&
        (bIncludePastGreatWorks || Culture::Get().CanAddGreatWork(eIndividual))) {
        for (const auto* work : individual->GetGreatWorkCollection()) {
            if (!work) continue;
            const auto type = static_cast<GreatWorkTypes>(work->GetCollectionIndex());
            if (Culture::Get().HasGreatWorkBeenCreated(type) && !bIncludePastGreatWorks) continue;
            const auto* object = work->GetGreatWorkObjectReference();
            if (!object) continue;

            if (sText.GetLength() > 0) sText += "[NEWLINE]";
            auto text = Localization::Lookup("LOC_GREATPERSON_ACTION_EFFECT_GREAT_WORK_OBJECT");
            text << work->GetName();
            text << object->GetIconString();
            text << object->GetName();
            sText += text.toUTF8();
        }
    }

    auto& provider = effects->GetTextProvider();
    const char* query = GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersSql();
    auto modifiers = effects->GetDatabaseUtility().GetModifierDefinitions(query, individual->GetGreatPersonIndividualType());
    for (const auto& modifier : modifiers) {
        String::Basic summary(provider.GetSummary(modifier->GetId()).toUTF8());
        if (summary.GetLength() > 0) {
            if (sText.GetLength()) sText += " ";
            sText += summary;
        }
    }
}

// Linux XP2 RVA 0x29d2240
void GreatPeople::GetPassiveEffectText(GreatPersonIndividualTypes eIndividual, String::Basic& sText) const {
    sText = "";
    if (eIndividual == static_cast<GreatPersonIndividualTypes>(-1)) return;

    auto* game = Context::Globals::GetGame();
    const auto* individual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!game || !individual) return;

    if (individual->GetBirthEffectTextOverride()) {
        sText = Localization::Lookup(individual->GetBirthEffectTextOverride()).toUTF8();
        return;
    }
    auto* effects = game->GetGameEffects();
    if (!effects) return;

    auto& provider = effects->GetTextProvider();
    const char* query = GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql();
    auto modifiers = effects->GetDatabaseUtility().GetModifierDefinitions(query, individual->GetGreatPersonIndividualType());
    for (const auto& modifier : modifiers) {
        String::Basic summary(provider.GetSummary(modifier->GetId()).toUTF8());
        if (summary.GetLength() > 0) {
            if (sText.GetLength() > 0) sText += " ";
            sText += summary;
        }
    }
}

// Linux XP2 RVA 0x29ceb50
void GreatPeople::UnsubscribeFromSignals() {
    m_onGreatPersonPointsChanged.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
}

// Linux XP2 RVA 0x29ceb80
bool GreatPeople::IsClassAvailable(GreatPersonClassTypes type) const {
    const auto* person = GetAvailablePerson(type);
    return person && person->IsValid();
}

// Linux XP2 RVA 0x29cf880
void GreatPeople::CheckLapsedClaims() {
    for (const auto& person : m_vPresentTimeline.edit()) {
        if (person.IsValid() && person.m_eClaimant != PlayerTypes::NO_PLAYER)
            RecruitPerson(person.m_eClaimant, person.m_eIndividual);
    }
}

uint GreatPeople::ms_uiComponentIndex = ~0u;
uint GreatPeople::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29ceb30
void GreatPeople::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x29ce140
const GameCore::Game::GreatPeople & GreatPeople::Get() {
    return *static_cast<const GreatPeople*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ce160
GameCore::Game::GreatPeople & GreatPeople::Edit() {
    return *static_cast<GreatPeople*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ce180
void GreatPeople::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29cf8f0
void GreatPeople::ClaimPerson(GameCore::PlayerTypes ePlayer,
                              GameCore::GreatPersonIndividualTypes eIndividual) {
    if (!CanClaimPerson(ePlayer, eIndividual)) return;
    TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
    if (pEntry && pEntry->IsValid()) {
        pEntry->m_eClaimant = ePlayer;
        GameCore::Reporting::Notification::Send(ePlayer,
            0xeb9cfe56);
        if (!GameCore::Context::Globals::GetPlayer(ePlayer).IsHuman())
            RecruitPerson(ePlayer, eIndividual);
        GameCore::Reporting::Event::Send(0x49ebbfc5);
    }
}

// Linux XP2 RVA 0x29cfb30
bool GreatPeople::GrantPerson(TimelineEntry & kPersonEntry, GameCore::PlayerTypes eRecipient,
        const NewPersonInitializationParameters kParams) {
    if (!kPersonEntry.IsValid()) return false;
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    if (!pGame) return false;
    kPersonEntry.m_eClaimant = eRecipient;
    kPersonEntry.m_iTurnGranted = pGame->GetCurrentGameTurn();
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eRecipient);
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(
            static_cast<uint>(kPersonEntry.m_eIndividual));
    if (!pIndividualInfo) return false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return false;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    if (!pUnitInfo) return false;
    const GameCore::UnitTypes eUnitType =
        static_cast<GameCore::UnitTypes>(pUnitInfo->GetCollectionIndex());
    const GameCore::PlotCoord kLocation = GetBestSpawnLocation(kPersonEntry.m_eClass, eRecipient);
    if (!kLocation.IsValid()) return false;
    GameCore::Unit::Instance *const pUnit = GameCore::Unit::Manager::Edit().InitUnit(
        &kPlayer, eUnitType, GameCore::PlotCoord());
    if (!pUnit) return false;
    const GameCore::GreatPersonIndividualTypes eIndividual = kPersonEntry.m_eIndividual;
    const GameCore::GreatPersonClassTypes eClass = kPersonEntry.m_eClass;
    const int iActionCharges = pIndividualInfo->GetActionCharges();
    pUnit->EditGreatPerson().Set(kPersonEntry.m_eIndividual, kPersonEntry.m_eClass, iActionCharges);
    GameCore::Unit::Placement::Set(pUnit, kLocation, 1, 0);
    if (kParams.bDepleteMovement) pUnit->FinishMoves();
    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pUnit, nullptr);
    GameCore::AI::GameModifierAnalysis treeTrigger;
    treeTrigger.UnitList.push_back(pUnit->GetID());
    LogPersonGrantedToPlayer(kPersonEntry);
    if (kParams.bBypassPresentTimeline) m_vPastTimeline.edit().push_back(kPersonEntry);
    else RemoveAndReplacePerson(kPersonEntry);
    GameCore::Game::Signals& kGameSignals = GameCore::Context::Globals::GetGame()->GetSignals();
    kGameSignals.OnGreatPersonCreated.Dispatch(
        pUnit, eIndividual, kParams.ePatronageYield, kParams.iPatronagePercent);
    if (!(pUnit->GetGreatPerson().HasPassiveEffect() &&
          pUnit->GetGreatPerson().GetGreatPersonEra() != GameCore::EraTypes::NO_ERA &&
          pUnit->GetGreatPerson().GetGreatPersonEraChronologyIndex() + 1 >=
              static_cast<int>(kPlayer.GetEra()))) {
        kPlayer.GetSignals().OnAiUnitEvent.Dispatch(
            GameCore::AI::AI_EVENT_MANAGE_GREAT_PERSON, &treeTrigger);
    }
    GameCore::Reporting::Event::Send(0x8dfa08b7u,
        pUnit->GetComponentID(), static_cast<int>(eClass),
        static_cast<int>(eIndividual));
    GameCore::Reporting::Event::Send(0x49ebbfc5);
    CheckGuarantees(GameCore::EraTypes::NO_ERA, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x29cf9f0
void GreatPeople::RecruitPerson(GameCore::PlayerTypes ePlayer,
                                GameCore::GreatPersonIndividualTypes eIndividual) {
    eIndividual = static_cast<GameCore::GreatPersonIndividualTypes>(
        GameCore::Types::GetIndex(eIndividual));
    if (eIndividual == GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL ||
        !CanRecruitPerson(ePlayer, eIndividual)) return;
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return;
    const int iRecruitCost = GetRecruitCost(ePlayer, eIndividual);
    NewPersonInitializationParameters kParams;
    if (!GrantPerson(*pEntry, ePlayer, kParams)) return;
    GameCore::FixedPoint xPointsChange(-iRecruitCost);
    if (kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() > 0)
        xPointsChange += GameCore::FixedPoint(static_cast<float>(
            kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() * iRecruitCost) / 100.0f);
    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(eClass, xPointsChange);
}

// Linux XP2 RVA 0x29d00f0
bool GreatPeople::RemoveAndReplacePerson(TimelineEntry & kPersonEntry) {
    if (!kPersonEntry.IsValid()) return false;
    const auto eIndividual = kPersonEntry.m_eIndividual;
    const auto eClass = kPersonEntry.m_eClass;
    m_vPastTimeline.edit().push_back(kPersonEntry);
    TimelineEntry kVacantEntry;
    kVacantEntry.m_eClass = eClass;
    m_vPresentTimeline.edit()[static_cast<uint>(eClass)] = kVacantEntry;
    const auto eNextPersonEra = GameCore::Rules::Era::Get().GetMaxEra(CalculateNewPersonEra(), kPersonEntry.m_eEra);
    const TimelineEntry kNextPerson = RollNewPerson(eClass, eNextPersonEra, false, GameCore::PlayerTypes::NO_PLAYER);
    if (kNextPerson.IsValid()) {
        LogPersonAddedToPresentTimeline(kNextPerson);
        m_vPresentTimeline.edit()[static_cast<uint>(eClass)] = kNextPerson;
    }
    // XP2 compacts the rejections without erasing the tail.
    eastl::remove_if(m_vRejectionList.edit().begin(), m_vRejectionList.edit().end(),
        // Linux XP2 RVA 0x29d3580
        [eIndividual](RejectionEntry& entry) {
            return eIndividual == entry.m_eIndividual;
        });
    return true;
}

// Linux XP2 RVA 0x29d04c0
bool GreatPeople::AwardFreePersonByClass(GameCore::PlayerTypes ePlayer,
                                          GameCore::GreatPersonClassTypes eClass) {
    (void)GameCore::Context::Globals::GetPlayer(ePlayer);
    TimelineEntry *pEntry = EditAvailablePerson(eClass);
    if (pEntry && pEntry->IsValid()) {
        NewPersonInitializationParameters kParams;
        return GrantPerson(*pEntry, ePlayer, kParams);
    }
    return false;
}

// Linux XP2 RVA 0x29d2e60
void GreatPeople::OnGreatPersonPointsChanged(GameCore::Player::Instance *pPlayer,
        GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint, GameCore::FixedPoint) {
    if (!pPlayer || !pPlayer->GetGreatPeoplePoints().CanEarnPoints()) return;
    TimelineEntry *const pEntry = EditAvailablePerson(eClass);
    if (!pEntry || !pEntry->IsValid()) return;
    GameCore::FixedPoint xBestPoints(-1);
    GameCore::PlayerTypes eBestPlayer = GameCore::PlayerTypes::NO_PLAYER;
    const GameCore::Player::List & kAlivePlayers = GameCore::Context::Globals::GetPlayerManager().GetAlive();
    for (GameCore::Player::Instance *const pCandidate : kAlivePlayers) {
        if (!CanClaimPerson(pCandidate->GetID(), pEntry->m_eIndividual)) continue;
        const GameCore::FixedPoint xPoints =
            pCandidate->GetGreatPeoplePoints().GetPointsTotal(eClass);
        if (xPoints > xBestPoints) {
            xBestPoints = xPoints;
            eBestPlayer = pCandidate->GetID();
        }
    }
    if (eBestPlayer == pPlayer->GetID()) ClaimPerson(pPlayer->GetID(), pEntry->m_eIndividual);
}

// Linux XP2 RVA 0x29d2040
bool GreatPeople::HasPassiveEffect(GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (eIndividual != GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL) {
        GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
        const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
            GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
        if (pGame && pIndividualInfo) {
            GameEffects::Instance *const pEffects = pGame->GetGameEffects();
            if (pEffects) {
                const auto& kDatabaseUtility = pEffects->GetDatabaseUtility();
                const GameEffects::ModifierDefinitionReferenceList kModifiers =
                    kDatabaseUtility.GetModifierDefinitions(
                        GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql(),
                        pIndividualInfo->GetGreatPersonIndividualType());
                if (!kModifiers.empty()) return true;
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x29d0570
void GreatPeople::AddGuarantee(GameCore::PlayerTypes ePlayer,
                               GameCore::GreatPersonClassTypes eClass,
                               GameCore::EraTypes eEra) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER ||
        eClass == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS) return;
    GuaranteeEntry kEntry(eClass, ePlayer, eEra);
    m_vGuaranteeList.edit().push_back(kEntry);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29ce8e0
void GreatPeople::SubscribeToSignals() {
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    if (!pGame) return;
    GameCore::Game::Signals & kSignals = pGame->GetSignals();
    m_onGreatPersonPointsChanged = kSignals.OnGreatPersonPointsChanged.Subscribe(
        GameCore::Message::Slot(this, &GreatPeople::OnGreatPersonPointsChanged));
    if (pGame->GetComponentByName("GameEras")) {
        m_onGameEraChanged = kSignals.OnGameEraChanged.Subscribe(
            GameCore::Message::Slot(this, &GreatPeople::OnGameEraChanged));
    } else {
        m_onPlayerChangeEra = kSignals.OnPlayerChangeEra.Subscribe(
            GameCore::Message::Slot(this, &GreatPeople::OnPlayerEraChanged));
    }
}

// Linux XP2 RVA 0x29d26f0
int GreatPeople::GetMaximumPeopleAllowedInTimeline(GameCore::GreatPersonClassTypes eClass,
                                                    bool bIgnoreClassMaximums) const {
    int iMaximum = 0x7fffffff;
    if (!bIgnoreClassMaximums) {
        const GameCore::Map::Instance *const pMap = GameCore::Context::Globals::GetMap();
        if (!pMap) return 0;
        const GameCore::Definition::Map *const pMapSizeInfo =
            GameCore::Definitions::GetMapDefinitions().At(static_cast<uint>(pMap->GetMapSize()));
        if (!pMapSizeInfo) return 0;
        for (const GameCore::Definition::Map_GreatPersonClass *const pMapClassInfo :
                pMapSizeInfo->GetGreatPersonClassesReference()) {
            if (!pMapClassInfo || !pMapClassInfo->GetMaxWorldInstances().IsValid()) continue;
            const GameCore::Definition::GreatPersonClass *const pClassInfo =
                pMapClassInfo->GetGreatPersonClassReference();
            if (pClassInfo) {
                const GameCore::GreatPersonClassTypes eRestrictedClass =
                    static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
                if (eRestrictedClass == eClass) {
                    const int iMaximumByMap = pMapClassInfo->GetMaxWorldInstances().Get();
                    if (iMaximumByMap < iMaximum) iMaximum = iMaximumByMap;
                }
            }
        }
    }
    if (!GameCore::Context::Globals::GetGame()) return 0;
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
    if (!pClassInfo) return 0;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    if (!pUnitInfo) return 0;
    if (!pUnitInfo->IsFoundReligion()) return iMaximum;
    int iTotalFollowerBeliefs = 0;
    int iTotalOtherBeliefs = 0;
    for (const GameCore::Definition::Belief *const pBeliefInfo :
            GameCore::Definitions::GetBeliefDefinitions()) {
        const GameCore::BeliefClassTypes eBeliefClass =
            GameCore::Definition::Utility::NameToBeliefClassType(pBeliefInfo->GetBeliefClassTypeHash());
        if (eBeliefClass == GameCore::BeliefClassTypes::BELIEF_CLASS_FOLLOWER) ++iTotalFollowerBeliefs;
        else if (eBeliefClass != GameCore::BeliefClassTypes::NO_BELIEF_CLASS) ++iTotalOtherBeliefs;
    }
    const int iMaximumByBeliefs = std::min(iTotalOtherBeliefs, iTotalFollowerBeliefs);
    return std::min(iMaximum, iMaximumByBeliefs);
}

// Linux XP2 RVA 0x29d28d0
void GreatPeople::FindNewPeopleCandidates(GameCore::GreatPersonClassTypes eClass,
        GameCore::EraTypes eEra, bool bIgnoreClassMaximums,
        GameCore::PlayerTypes eIntendedRecipient, CandidateList & vCandidates) const {
    vCandidates.clear();
    if (eClass == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
        eEra == GameCore::EraTypes::NO_ERA) return;
    if (CountPeopleAnywhereInTimeline(eClass) >=
        GetMaximumPeopleAllowedInTimeline(eClass, bIgnoreClassMaximums)) return;
    for (const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo :
            GameCore::Definitions::GetGreatPersonIndividualDefinitions()) {
        if (!pIndividualInfo) continue;
        const GameCore::Definition::GreatPersonClass *const pClassInfo =
            pIndividualInfo->GetGreatPersonClassReference();
        if (!pClassInfo || static_cast<uint>(eClass) != pClassInfo->GetCollectionIndex()) continue;
        if (!pIndividualInfo->GetEraReference() ||
            pIndividualInfo->GetEraReference()->GetCollectionIndex() != static_cast<uint>(eEra)) continue;
        const GameCore::GreatPersonIndividualTypes eIndividual =
            static_cast<GameCore::GreatPersonIndividualTypes>(pIndividualInfo->GetCollectionIndex());
        if (pClassInfo->IsGenerateDuplicateIndividuals()) {
            if (eIntendedRecipient == GameCore::PlayerTypes::NO_PLAYER ||
                IsPersonClaimedAnywhereInTimeline(eIndividual, eIntendedRecipient)) continue;
        } else if (IsPersonAnywhereInTimeline(eIndividual)) continue;
        vCandidates.push_back(eIndividual, 1);
    }
}

// Linux XP2 RVA 0x29d2d30
GameCore::EraTypes GreatPeople::CalculateNewPersonEra() const {
    if (!GameCore::Context::Globals::GetGame()) return GameCore::EraTypes::NO_ERA;
    return GameCore::Game::Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x29d2450
GameCore::GreatPersonClassTypes GreatPeople::GreatPersonClassTypeForUnitHash(uint32 unitHash) const {
    const auto & greatClassDefs = GameCore::Definitions::GetGreatPersonClassDefinitions();
    auto iter = greatClassDefs.begin();
    while (iter != greatClassDefs.end()) {
        if ((*iter)->GetUnitTypeHash() == unitHash)
            return static_cast<GameCore::GreatPersonClassTypes>((*iter)->GetCollectionIndex());
        ++iter;
    }
    return GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
}

// Linux XP2 RVA 0x29d2a30
const GreatPeople::TimelineEntry GreatPeople::RollNewPerson(
        GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eMinimumEra,
        bool bIgnoreClassMaximums, GameCore::PlayerTypes eIntendedRecipient) {
    CandidateList vCandidates;
    GameCore::EraTypes eCandidateEra = eMinimumEra;
    GameCore::EraTypes ePreviousEra = GameCore::EraTypes::NO_ERA;
    while (vCandidates.size() == 0 && eCandidateEra != GameCore::EraTypes::NO_ERA &&
           eCandidateEra != ePreviousEra) {
        FindNewPeopleCandidates(eClass, eCandidateEra, bIgnoreClassMaximums,
                                eIntendedRecipient, vCandidates);
        ePreviousEra = eCandidateEra;
        eCandidateEra = GameCore::Rules::Era::Get().GetNextEra(eCandidateEra);
    }
    if (vCandidates.size() <= 0) return TimelineEntry();
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    auto kRandomDelegate = fastdelegate::MakeDelegate(pGame, &GameCore::Game::Instance::GetRandNum);
    const GameCore::GreatPersonIndividualTypes eIndividual =
        vCandidates.ChooseAtRandom(&kRandomDelegate, "Generating a random new Great Person");
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return TimelineEntry();
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return TimelineEntry();
    const GameCore::GreatPersonClassTypes eActualClass =
        static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    const GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(
        pIndividualInfo->GetEraReference()->GetCollectionIndex());
    return TimelineEntry(eIndividual, eActualClass, eEra, CalculatePersonCost(eActualClass, eEra));
}

// Linux XP2 RVA 0x29d2bb0
int GreatPeople::CalculatePersonCost(GameCore::GreatPersonClassTypes, GameCore::EraTypes eEra) const {
    const GameCore::Definition::Era *const pEraInfo =
        GameCore::Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    int iCost = pEraInfo ? pEraInfo->GetGreatPersonBaseCost() : 0x7fffffff;
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    const GameCore::Configuration::Game::Instance & kGameConfig =
        GameCore::Context::Globals::GetContext()->GetConfiguration();
    const GameCore::Definition::Era *const pGameStartEraInfo =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(kGameConfig.GetStartEra()));
    if (pGame && pGameStartEraInfo) {
        const GameCore::EraTypes eGameCurrentEra = GameCore::Game::Eras::Get().GetCurrentEra();
        const GameCore::EraTypes eGameStartEra =
            static_cast<GameCore::EraTypes>(pGameStartEraInfo->GetCollectionIndex());
        if (eGameCurrentEra != GameCore::EraTypes::NO_ERA &&
            eGameStartEra != GameCore::EraTypes::NO_ERA && eGameCurrentEra != eGameStartEra &&
            eEra != eGameCurrentEra &&
            GameCore::Rules::Era::Get().GetMaxEra(eEra, eGameCurrentEra) == eEra) {
            uint32 iEraDifference = 0;
            GameCore::EraTypes eEraCheck = eGameCurrentEra;
            while (eEraCheck != eEra && eEraCheck != GameCore::Rules::Era::Get().GetLastEra() &&
                   iEraDifference <= GameCore::Definitions::GetEraDefinitions().GetCount()) {
                ++iEraDifference;
                eEraCheck = GameCore::Rules::Era::Get().GetNextEra(eEraCheck);
            }
            const int iPercentIncreasePerEra = 30;
            for (uint i = 0; i < iEraDifference; ++i)
                iCost += static_cast<int>((iCost * iEraDifference * iPercentIncreasePerEra) / 100);
        }
    }
    iCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iCost);
    const int iPurchaseDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return iCost - iCost % iPurchaseDivisor;
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29cf480
void GreatPeople::DoTurn() {
    if (!m_bTimelineInitialized.get()) {
        InitializeTimeline();
        m_bTimelineInitialized = true;
    }
    CheckGuarantees(GameCore::EraTypes::NO_ERA, GameCore::PlayerTypes::NO_PLAYER);
    CheckLapsedClaims();
}

// Linux XP2 RVA 0x29cf4e0
void GreatPeople::InitializeTimeline() {
    if (m_bTimelineInitialized.get()) return;
    const GameCore::Configuration::Game::Instance & kGameConfig =
        GameCore::Context::Globals::GetContext()->GetConfiguration();
    const GameCore::Definition::Era *const pGameStartEraInfo =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(kGameConfig.GetStartEra()));
    if (!pGameStartEraInfo) return;
    const GameCore::EraTypes eGameStartEra = static_cast<GameCore::EraTypes>(pGameStartEraInfo->GetCollectionIndex());
    if (eGameStartEra == GameCore::EraTypes::NO_ERA) return;
    for (GameCore::Definition::GreatPersonClass *const pClassInfo :
            GameCore::Definitions::GetGreatPersonClassDefinitions()) {
        if (!pClassInfo->IsAvailableInTimeline()) continue;
        const GameCore::GreatPersonClassTypes eClass =
            static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
        const TimelineEntry kPerson = RollNewPerson(eClass, eGameStartEra, false,
            GameCore::PlayerTypes::NO_PLAYER);
        if (!kPerson.IsValid()) continue;
        LogPersonAddedToPresentTimeline(kPerson);
        m_vPresentTimeline.edit()[static_cast<uint>(eClass)] = kPerson;
    }
    GameCore::Reporting::Event::Send(0x49ebbfc5);
}

// Linux XP2 RVA 0x29d2fc0
void GreatPeople::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eNewEra) {
    if (eNewEra != GameCore::EraTypes::NO_ERA)
        CheckGuarantees(eNewEra, GameCore::PlayerTypes::NO_PLAYER);
}

// Linux XP2 RVA 0x29d2fe0
void GreatPeople::OnPlayerEraChanged(GameCore::PlayerTypes ePlayer, GameCore::EraTypes,
                                     GameCore::EraTypes eNewEra) {
    if (ePlayer != GameCore::PlayerTypes::NO_PLAYER && eNewEra != GameCore::EraTypes::NO_ERA)
        CheckGuarantees(eNewEra, ePlayer);
}

// Linux XP2 RVA 0x29d3b60
GreatPeople::NewPersonInitializationParameters::NewPersonInitializationParameters()
    : bDepleteMovement(false), bBypassPresentTimeline(false),
      ePatronageYield(GameCore::YieldTypes::NO_YIELD), iPatronagePercent(0) {}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29ce200
GreatPeople * GreatPeople::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.cpp",
        184, 51, 0) GreatPeople();
}

// Linux XP2 RVA 0x29ce270
GreatPeople::TimelineEntry::TimelineEntry()
    : m_eIndividual(GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL),
      m_eClass(GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS),
      m_eEra(GameCore::EraTypes::NO_ERA), m_iCost(INT_MAX),
      m_eClaimant(GameCore::PlayerTypes::NO_PLAYER), m_iTurnGranted(-1) {}

// Linux XP2 RVA 0x29ce290
GreatPeople::TimelineEntry::TimelineEntry(GameCore::GreatPersonIndividualTypes eIndividual,
                                          GameCore::GreatPersonClassTypes eClass,
                                          GameCore::EraTypes eEra, int iCost)
    : m_eIndividual(eIndividual), m_eClass(eClass), m_eEra(eEra), m_iCost(iCost),
      m_eClaimant(GameCore::PlayerTypes::NO_PLAYER), m_iTurnGranted(-1) {}

// Linux XP2 RVA 0x29ce2b0
bool GreatPeople::TimelineEntry::IsValid() const {
    if (m_eIndividual == GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL ||
        m_eClass == GreatPersonClassTypes::NO_GREAT_PERSON_CLASS || m_eEra == EraTypes::NO_ERA) return false;
    return true;
}

// Linux XP2 RVA 0x29ce430
GreatPeople::RejectionEntry::RejectionEntry()
    : m_eIndividual(GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL),
      m_eRejectingPlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x29ce440
GreatPeople::RejectionEntry::RejectionEntry(GameCore::GreatPersonIndividualTypes eIndividual,
                                            GameCore::PlayerTypes eRejectingPlayer)
    : m_eIndividual(eIndividual), m_eRejectingPlayer(eRejectingPlayer) {}

// Linux XP2 RVA 0x29ce4b0
GreatPeople::GuaranteeEntry::GuaranteeEntry()
    : m_eClass(GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER), m_eEra(GameCore::EraTypes::NO_ERA) {}

// Linux XP2 RVA 0x29ce4c0
GreatPeople::GuaranteeEntry::GuaranteeEntry(GameCore::GreatPersonClassTypes eClass,
                                            GameCore::PlayerTypes ePlayer,
                                            GameCore::EraTypes eEra)
    : m_eClass(eClass), m_ePlayer(ePlayer), m_eEra(eEra) {}

// Linux XP2 RVA 0x29ce530
GreatPeople::GreatPeople()
    : m_syncArchive(*this, AutoVariableString("Game::GreatPeople"), AutoVariable::GetSyncManager()),
      m_bTimelineInitialized(AutoVariableString("m_bTimelineInitialized"), m_syncArchive, false, false),
      m_vPastTimeline(AutoVariableString("m_vPastTimeline"), m_syncArchive),
      m_vPresentTimeline(AutoVariableString("m_vPresentTimeline"), m_syncArchive),
      m_vRejectionList(AutoVariableString("m_vRejectionList"), m_syncArchive),
      m_vGuaranteeList(AutoVariableString("m_vGuaranteeList"), m_syncArchive) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes::NO_PLAYER, 0,
        GameCore::Player::ComponentID::GAME_GREATPEOPLE).GetBits());
}


// Linux XP2 RVA 0x29ceba0
const GreatPeople::TimelineEntry * GreatPeople::GetAvailablePerson(GameCore::GreatPersonClassTypes eClass) const {
    const int iIndex = static_cast<int>(eClass);
    if (iIndex < 0) return nullptr;
    if (static_cast<int>(m_vPresentTimeline.get().size()) <= iIndex) return nullptr;
    return &m_vPresentTimeline.get().at(static_cast<uint>(iIndex));
}

// Linux XP2 RVA 0x29ced60
const GreatPeople::TimelineEntry * GreatPeople::GetAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) const {
    for (const TimelineEntry & kTimelineEntry : m_vPresentTimeline.get()) {
        if (kTimelineEntry.m_eIndividual == eIndividual) return &kTimelineEntry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x29cf9a0
GreatPeople::TimelineEntry * GreatPeople::EditAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) {
    for (TimelineEntry & kTimelineEntry : m_vPresentTimeline.edit()) {
        if (kTimelineEntry.m_eIndividual == eIndividual) return &kTimelineEntry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x29d0530
GreatPeople::TimelineEntry * GreatPeople::EditAvailablePerson(GameCore::GreatPersonClassTypes eClass) {
    const int iIndex = static_cast<int>(eClass);
    if (iIndex < 0) return nullptr;
    if (static_cast<int>(m_vPresentTimeline.get().size()) <= iIndex) return nullptr;
    return &m_vPresentTimeline.edit().at(static_cast<uint>(iIndex));
}

// Linux XP2 RVA 0x29cebe0
GameCore::GreatPersonIndividualTypes GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes eClass) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eClass);
    return pEntry && pEntry->IsValid() ? pEntry->m_eIndividual : GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL;
}

// Linux XP2 RVA 0x29cec10
GameCore::EraTypes GreatPeople::GetAvailablePersonEraByClass(GameCore::GreatPersonClassTypes eClass) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eClass);
    return pEntry && pEntry->IsValid() ? pEntry->m_eEra : GameCore::EraTypes::NO_ERA;
}

// Linux XP2 RVA 0x29cec40
int GreatPeople::GetNumPeopleReceived(GameCore::PlayerTypes ePlayer) const {
    return CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS, ePlayer);
}

// Linux XP2 RVA 0x29cec50
int GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClassFilter,
                                             GameCore::PlayerTypes eRecipient) const {
    int iCount = 0;
    for (const TimelineEntry & kTimelineEntry : m_vPastTimeline.get()) {
        if ((eClassFilter == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
             kTimelineEntry.m_eClass == eClassFilter) && kTimelineEntry.m_eClaimant == eRecipient)
            ++iCount;
    }
    return iCount;
}

// Linux XP2 RVA 0x29d0db0
int GreatPeople::CountPeopleReceivedByPlayer(GameCore::EraTypes eEraFilter,
                                             GameCore::PlayerTypes eRecipient) const {
    int iCount = 0;
    for (const TimelineEntry & kTimelineEntry : m_vPastTimeline.get()) {
        if ((eEraFilter == GameCore::EraTypes::NO_ERA || kTimelineEntry.m_eEra == eEraFilter) &&
            kTimelineEntry.m_eClaimant == eRecipient)
            ++iCount;
    }
    return iCount;
}

// Linux XP2 RVA 0x29cecb0
int GreatPeople::GetNumActiveClaims(GameCore::PlayerTypes ePlayer) const {
    int iClaims = 0;
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.m_eClaimant == ePlayer) ++iClaims;
    }
    return iClaims;
}

// Linux XP2 RVA 0x29ced00
bool GreatPeople::CanClaimPerson(GameCore::PlayerTypes ePlayer,
                                 GameCore::GreatPersonIndividualTypes eIndividual) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid() || !CanRecruitPerson(ePlayer, eIndividual)) return false;
    return pEntry->m_eClaimant == GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x29cf040
GameCore::GreatPersonClassTypes GreatPeople::GetClassOfIndividual(GameCore::GreatPersonIndividualTypes eIndividual) const {
    const auto * pIndividualInfo = GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
    const auto * pClassInfo = pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
    return static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
}

// Linux XP2 RVA 0x29cee30
int GreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer,
                                GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return 0x7fffffff;
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return 0x7fffffff;
    return pEntry->m_iCost;
}

// Linux XP2 RVA 0x29cedb0
bool GreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer,
                                   GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    const int iPoints = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    return iPoints >= GetRecruitCost(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x29cf080
int GreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer,
                               GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return 0x7fffffff;
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return 0x7fffffff;
    return pEntry->m_iCost / 5;
}

// Linux XP2 RVA 0x29cf0e0
bool GreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer,
                                  GameCore::GreatPersonIndividualTypes eIndividual) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid() || pEntry->m_eClaimant != ePlayer) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    const int iPoints = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    if (iPoints < GetRejectCost(ePlayer, eIndividual)) return false;
    return GetRecruitCost(ePlayer, eIndividual) > 0;
}

// Linux XP2 RVA 0x29cf190
int GreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer,
                                  GameCore::GreatPersonIndividualTypes eIndividual,
                                  GameCore::YieldTypes eYield) const {
    if (eYield != GameCore::YIELD_GOLD && eYield != GameCore::YIELD_FAITH) return 0x7fffffff;
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return 0x7fffffff;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    const int iPatronageCostBase = eYield == GameCore::YIELD_GOLD ? 200 : 150;
    const int iPatronageCostPerMissingPoint = eYield == GameCore::YIELD_GOLD ? 15 : 10;
    int iPatronageCost = iPatronageCostBase;
    const int iPoints = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    const int iMissingPoints = GetRecruitCost(ePlayer, eIndividual) - iPoints;
    if (iMissingPoints > 0)
        iPatronageCost += iPatronageCostPerMissingPoint * iMissingPoints;
    if (kPlayer.GetGreatPeoplePoints().GetPatronageDiscountPercent(eYield) > 0) {
        const GameCore::FixedPoint xDiscount = GameCore::FixedPoint(iPatronageCost) *
            (GameCore::FixedPoint(kPlayer.GetGreatPeoplePoints().GetPatronageDiscountPercent(eYield)) /
             GameCore::FixedPoint(100));
        iPatronageCost -= xDiscount.Floor();
    }
    return iPatronageCost > 0 ? iPatronageCost : 1;
}

// Linux XP2 RVA 0x29cf310
bool GreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer,
                                     GameCore::GreatPersonIndividualTypes eIndividual,
                                     GameCore::YieldTypes eYield) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return false;
    const TimelineEntry* pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return false;
    if (pEntry->m_eClaimant == ePlayer) return false;

    if (eYield == GameCore::YIELD_GOLD) {
        const auto& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        return kPlayer.GetTreasury().GetGoldBalance() <
                GameCore::FixedPoint(GetPatronizeCost(ePlayer, eIndividual, eYield)) ||
            kPlayer.GetGreatPeoplePoints().IsNoPatronageWith(GameCore::YIELD_GOLD) ? false : true;
    }
    if (eYield == GameCore::YIELD_FAITH) {
        const auto& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        if (kPlayer.GetReligion().GetFaithBalance() <
                GameCore::FixedPoint(GetPatronizeCost(ePlayer, eIndividual, eYield)) ||
            kPlayer.GetGreatPeoplePoints().IsNoPatronageWith(GameCore::YIELD_FAITH))
            return false;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x29d2500
bool GreatPeople::IsPersonAnywhereInTimeline(GameCore::GreatPersonIndividualTypes eIndividual) const {
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual) return true;
    }
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29d2580
bool GreatPeople::IsPersonClaimedAnywhereInTimeline(GameCore::GreatPersonIndividualTypes eIndividual,
                                                     GameCore::PlayerTypes ePlayer) const {
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual && kEntry.m_eClaimant == ePlayer) return true;
    }
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual && kEntry.m_eClaimant == ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29d24b0
GameCore::PlayerTypes GreatPeople::GetPersonBeenRecruitedBy(GameCore::GreatPersonIndividualTypes eIndividual) const {
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual) return kEntry.m_eClaimant;
    }
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x29d2620
int GreatPeople::CountPeopleAnywhereInTimeline(GameCore::GreatPersonClassTypes eClassFilter) const {
    int iCount = 0;
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.IsValid() && (eClassFilter == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
                                 kEntry.m_eClass == eClassFilter)) ++iCount;
    }
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.IsValid() && (eClassFilter == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
                                 kEntry.m_eClass == eClassFilter)) ++iCount;
    }
    return iCount;
}

// Linux XP2 RVA 0x29cee80
bool GreatPeople::CanEverEarnIndividual(GameCore::PlayerTypes ePlayer,
                                        GameCore::GreatPersonIndividualTypes eIndividual,
                                        ::String::Basic * pText) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return false;
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo = pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return false;
    const GameCore::GreatPersonClassTypes eClass =
        static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    bool bCanEverEarn = CanEverEarnClass(ePlayer, eClass, true, pText);
    if (pEntry->m_eClaimant != GameCore::PlayerTypes::NO_PLAYER && pEntry->m_eClaimant != ePlayer) {
        if (pText) {
            if (!pText->IsEmpty()) *pText += "[NEWLINE]";
            Localization::String sLoc = Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_CLAIMED_BY_OTHER");
            *pText += sLoc.toUTF8();
        }
        bCanEverEarn = false;
    }
    for (const RejectionEntry & kRejection : m_vRejectionList.get()) {
        if (kRejection.m_eRejectingPlayer != ePlayer || kRejection.m_eIndividual != eIndividual) continue;
        bCanEverEarn = false;
        if (pText) {
            if (!pText->IsEmpty()) *pText += "[NEWLINE]";
            Localization::String sLoc = Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_ALREADY_REJECTED");
            *pText += sLoc.toUTF8();
        }
    }
    return bCanEverEarn;
}

// Linux XP2 RVA 0x29d05c0
bool GreatPeople::CanEverEarnClass(GameCore::PlayerTypes ePlayer,
                                   GameCore::GreatPersonClassTypes eClass,
                                   bool bCheckSpawnLocations, ::String::Basic * pText) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eClass);
    if (!pEntry || !pEntry->IsValid()) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    bool bCanEverEarn = kPlayer.GetGreatPeoplePoints().CanEarnPoints();
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
    if (!pClassInfo) return false;
    for (const GameCore::Definition::ExcludedGreatPersonClass *const & pExclusionTraitInfo :
            pClassInfo->GetExclusionReference()) {
        if (!pExclusionTraitInfo) continue;
        const GameCore::Definition::Trait *const pTraitInfo = pExclusionTraitInfo->GetTraitReference();
        if (!pTraitInfo) continue;
        const auto leaderType = kPlayer.GetConfiguration().GetLeaderTypeID();
        const auto* pPlayerLeaderInfo =
            GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<uint>(leaderType));
        const auto civType = kPlayer.GetConfiguration().GetCivilizationTypeID();
        const auto* pPlayerCivInfo =
            GameCore::Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civType));
        if (!pPlayerLeaderInfo || !pPlayerCivInfo) continue;
        const bool bRestrictedByCivTrait = pPlayerCivInfo->GetTraitCollection().Contains(pTraitInfo);
        if (bRestrictedByCivTrait) {
            bCanEverEarn = false;
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                Localization::String sLoc = Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_DISALLOWED_BY_CIV_TRAIT");
                sLoc << pTraitInfo->GetName();
                *pText += sLoc.toUTF8();
            }
        }
        const bool bRestrictedByLeaderTrait = pPlayerLeaderInfo->GetTraitCollection().Contains(pTraitInfo);
        if (bRestrictedByLeaderTrait) {
            bCanEverEarn = false;
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                Localization::String sLoc = Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_DISALLOWED_BY_LEADER_TRAIT");
                sLoc << pTraitInfo->GetName();
                *pText += sLoc.toUTF8();
            }
        }
    }
    if (pClassInfo->GetMaxPlayerInstances().IsValid()) {
        const int iMaxInstances = pClassInfo->GetMaxPlayerInstances().Get();
        const int iCount = CountPeopleReceivedByPlayer(
            static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex()), ePlayer);
        if (iCount >= iMaxInstances) {
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                *pText += Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_ALREADY_EARNED_MAXIMUM").toUTF8();
            }
            bCanEverEarn = false;
        }
    }
    if (bCheckSpawnLocations) {
        const GameCore::PlotCoord kSpawnLocation = GetBestSpawnLocation(eClass, ePlayer);
        if (!kSpawnLocation.IsValid()) {
            if (pText) {
                const auto* pUnitInfo = pClassInfo->GetUnitReference();
                if (pUnitInfo && GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash()) ==
                                     GameCore::DomainTypes::DOMAIN_SEA) {
                    if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                    *pText += Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_NO_VALID_SPAWN_SEA").toUTF8();
                }
            }
            bCanEverEarn = false;
        }
    }
    return bCanEverEarn;
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29ceaa0
void GreatPeople::InitializeLogging() const {
    constexpr unsigned int logType = 0xcfaa18f0u;
    ::String::Basic sLogHeader(
        "Turn, Event, GP Individual, GP Class, GP Era, GP Cost, Recipient Player, Timeline Index");
    Context::Globals::GetLogging()->SetLogFileName(logType, L"Game_GreatPeople.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(logType, true);
}

// Linux XP2 RVA 0x29ce8c0
void GreatPeople::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x29d2d50
void GreatPeople::Reset() {
    m_bTimelineInitialized = false;
    const unsigned count = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_vPastTimeline.edit().clear();
    m_vPresentTimeline.edit().clear();
    m_vPresentTimeline.edit().resize(count, TimelineEntry{});
    for (unsigned i = 0; i < count; ++i)
        m_vPresentTimeline.edit().at(i).m_eClass = static_cast<GreatPersonClassTypes>(i);
    m_vRejectionList.edit().clear();
    m_vGuaranteeList.edit().clear();
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29d0a00
GameCore::PlotCoord GreatPeople::GetBestSpawnLocation(
        GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes eRecipient) const {
    GameCore::PlotCoord kResult;
    kResult.SetInvalid();
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
    if (!pClassInfo) return kResult;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    const GameCore::Definition::District *const pDistrictInfo = pClassInfo->GetDistrictReference();
    if (!pUnitInfo || !pDistrictInfo) return kResult;
    const GameCore::DomainTypes eDomain =
        GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
    const GameCore::DistrictTypes eRequiredDistrict =
        static_cast<GameCore::DistrictTypes>(pDistrictInfo->GetCollectionIndex());
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eRecipient);
    if (eDomain == GameCore::DomainTypes::DOMAIN_LAND) {
        int iHighestPopulation = (-2147483647 - 1);
        for (const GameCore::City::Instance &kCity : kPlayer.GetCities()) {
            if (!kCity.GetDistricts().HasDistrict(eRequiredDistrict, true, false)) continue;
            if (kCity.GetPopulation() <= iHighestPopulation) continue;
            iHighestPopulation = kCity.GetPopulation();
            kResult = kCity.GetLocation();
        }
        if (kResult.IsValid()) return kResult;
        const GameCore::City::Instance *const pCapital = kPlayer.GetCities().GetCapitalCity();
        if (pCapital)
            kResult = pCapital->GetLocation();
        else
            kResult = GameCore::Context::Globals::GetPlayer(eRecipient).GetStartingValues().GetLocation();
        return kResult;
    }
    if (eDomain != GameCore::DomainTypes::DOMAIN_SEA) return kResult;
    int iHighestPopulation = (-2147483647 - 1);
    GameCore::PlotCoord kBestHarbor;
    kBestHarbor.SetInvalid();
    GameCore::PlotCoord kBestOther;
    kBestOther.SetInvalid();
    for (const GameCore::District::Instance &kDistrict : kPlayer.GetDistricts()) {
        const GameCore::Map::Plot::Instance *const pPlot = kDistrict.GetPlot();
        const GameCore::Definition::District *const pDistrictDefinition =
            GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(kDistrict.GetType()));
        if (!pPlot || !pDistrictDefinition || pDistrictDefinition->IsInternalOnly()) continue;
        if (!pPlot->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1))) continue;
        const GameCore::City::Instance *const pCity = kDistrict.GetCity();
        if (!pCity) continue;
        if (kDistrict.GetMilitaryDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
            if (pCity->GetPopulation() > iHighestPopulation) {
                iHighestPopulation = pCity->GetPopulation();
                kBestHarbor = pPlot->GetLocation();
            }
        } else {
            kBestOther = pPlot->GetLocation();
        }
    }
    if (kBestHarbor.IsValid()) kResult = kBestHarbor;
    else if (kBestOther.IsValid()) kResult = kBestOther;
    return kResult;
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29cf630
void GreatPeople::CheckGuarantees(GameCore::EraTypes eNewEra,
                                  GameCore::PlayerTypes ePlayerFilter) {
    GuaranteeList aTempList = m_vGuaranteeList.edit();
    m_vGuaranteeList.edit().clear();
    for (GuaranteeEntry kGuarantee : aTempList) {
        bool bIsMatch = kGuarantee.m_eEra == eNewEra;
        bool bKeepInList = true;
        if (bIsMatch) {
            if (ePlayerFilter == GameCore::PlayerTypes::NO_PLAYER ||
                kGuarantee.m_ePlayer == ePlayerFilter) {
                bKeepInList = false;
                if (kGuarantee.m_eEra == GameCore::EraTypes::NO_ERA &&
                    CountPeopleReceivedByPlayer(kGuarantee.m_eClass, kGuarantee.m_ePlayer) > 0) {
                    bKeepInList = false;
                } else if (!IsClassAvailable(kGuarantee.m_eClass)) {
                    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(
                        GameCore::Context::Globals::GetConfiguration()->GetStartEra());
                    const GameCore::Definition::StartEra *const pStartEra =
                        GameCore::Definitions::GetStartEraDefinitions().At(static_cast<uint>(eEra));
                    const GameCore::Definition::GreatPersonClass *const pClassInfo =
                        GameCore::Definitions::GetGreatPersonClassDefinitions().At(
                            static_cast<uint>(kGuarantee.m_eClass));
                    bool bObsoleteReligion = false;
                    if (pStartEra) {
                        if (pStartEra->IsObsoleteReligion()) {
                            if (pClassInfo)
                                bObsoleteReligion = pClassInfo->GetUnitReference()->IsFoundReligion();
                        }
                    }
                    if (!bObsoleteReligion) {
                        TimelineEntry kNewPerson = RollNewPerson(kGuarantee.m_eClass,
                            GameCore::Rules::Era::Get().GetFirstEra(), true, kGuarantee.m_ePlayer);
                        if (!kNewPerson.IsValid()) {
                            bKeepInList = true;
                        } else {
                            NewPersonInitializationParameters kParams;
                            kParams.bBypassPresentTimeline = true;
                            const bool bPersonAwarded =
                                GrantPerson(kNewPerson, kGuarantee.m_ePlayer, kParams);
                            bKeepInList = !bPersonAwarded;
                        }
                    }
                } else {
                    const int iMaxAllowedInGame =
                        GetMaximumPeopleAllowedInTimeline(kGuarantee.m_eClass, false);
                    if (iMaxAllowedInGame == CountPeopleAnywhereInTimeline(kGuarantee.m_eClass)) {
                        const bool bPersonAwarded =
                            AwardFreePersonByClass(kGuarantee.m_ePlayer, kGuarantee.m_eClass);
                        bKeepInList = !bPersonAwarded;
                    } else {
                        bKeepInList = true;
                    }
                }
            }
        }
        if (bKeepInList == true) {
            m_vGuaranteeList.edit().push_back(kGuarantee);
        }
    }
}

// Linux XP2 RVA 0x29cfe60
void GreatPeople::RejectPerson(GameCore::PlayerTypes ePlayer,
                               GameCore::GreatPersonIndividualTypes eIndividual) {
    if (CanRejectPerson(ePlayer, eIndividual)) {
        const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
        TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
        if (!pEntry || !pEntry->IsValid()) return;
        const int iCost = GetRejectCost(ePlayer, eIndividual);
        pEntry->m_eClaimant = GameCore::PlayerTypes::NO_PLAYER;
        m_vRejectionList.edit().push_back(RejectionEntry(eIndividual, ePlayer));
        GameCore::Context::Globals::GetPlayer(ePlayer).EditGreatPeoplePoints().ChangePointsTotal(eClass, GameCore::FixedPoint(-iCost));
        pEntry->m_iCost = std::max(0, pEntry->m_iCost - iCost);
        GameCore::PlayerTypes eBestPlayer = GameCore::PlayerTypes::NO_PLAYER;
        GameCore::FixedPoint xBestPoints(-1);
        for (const GameCore::Player::Instance *const pCandidate :
                GameCore::Context::Globals::GetPlayerManager().EditAlive()) {
            if (!pCandidate || !CanClaimPerson(pCandidate->GetID(), eIndividual)) continue;
            const GameCore::FixedPoint xPoints =
                pCandidate->GetGreatPeoplePoints().GetPointsTotal(eClass);
            if (xPoints > xBestPoints) {
                xBestPoints = xPoints;
                eBestPlayer = pCandidate->GetID();
            }
        }
        if (eBestPlayer != GameCore::PlayerTypes::NO_PLAYER) {
            ClaimPerson(eBestPlayer, eIndividual);
        } else {
            bool bNobodyCanEarn = true;
            for (const GameCore::PlayerTypes eAlivePlayer :
                    GameCore::Context::Globals::GetPlayerManager().GetAliveIDs()) {
                if (CanEverEarnIndividual(eAlivePlayer, eIndividual, nullptr)) {
                    bNobodyCanEarn = false;
                    break;
                }
            }
            if (bNobodyCanEarn) {
                pEntry->m_eClaimant = GameCore::PlayerTypes::NO_PLAYER;
                auto* const pGame = GameCore::Context::Globals::GetGame();
                if (pGame) pEntry->m_iTurnGranted = pGame->GetCurrentGameTurn();
                RemoveAndReplacePerson(*pEntry);
            }
        }
        GameCore::Reporting::Event::Send(0x49ebbfc5);
    }
}

// Linux XP2 RVA 0x29d0240
void GreatPeople::PatronizePerson(GameCore::PlayerTypes ePlayer,
        GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    if ((eYield != GameCore::YIELD_GOLD && eYield != GameCore::YIELD_FAITH) ||
        !CanPatronizePerson(ePlayer, eIndividual, eYield)) return;
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return;
    const int iBalance = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    const int iPrice = GetPatronizeCost(ePlayer, eIndividual, eYield);
    const int iRecruitCost = GetRecruitCost(ePlayer, eIndividual);
    NewPersonInitializationParameters kParams;
    kParams.bDepleteMovement = true;
    kParams.ePatronageYield = eYield;
    if (0 != iRecruitCost)
        kParams.iPatronagePercent =
            (GameCore::FixedPoint(iRecruitCost - iBalance) /
             GameCore::FixedPoint(iRecruitCost) * GameCore::FixedPoint(100)).AsInt();
    if (!GrantPerson(*pEntry, ePlayer, kParams)) return;
    GameCore::FixedPoint xDelta(kPlayer.GetGreatPeoplePoints().GetFreeGreatPersonPoints() - iBalance);
    if (kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() > 0)
        xDelta += GameCore::FixedPoint(static_cast<float>(
            kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() * iRecruitCost) / 100.0f);
    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(eClass, xDelta);
    if (eYield == GameCore::YIELD_GOLD)
        kPlayer.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-iPrice));
    else if (eYield == GameCore::YIELD_FAITH)
        kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(-iPrice));
}

// Linux XP2 RVA 0x29d3060
bool GreatPeople::CreatePerson(GameCore::PlayerTypes eRecipient,
        GameCore::GreatPersonIndividualTypes eIndividual, const GameCore::PlotCoord &kLocation) {
    eIndividual = GameCore::Types::GetIndex(eIndividual);
    if (eIndividual == GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL) return false;
    GameCore::Context::Globals::GetGame();
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eRecipient);
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return false;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    if (!pUnitInfo) return false;
    const GameCore::UnitTypes eUnitType =
        static_cast<GameCore::UnitTypes>(pUnitInfo->GetCollectionIndex());
    GameCore::Unit::Instance *const pUnit = GameCore::Unit::Manager::Edit().InitUnit(
        &kPlayer, eUnitType, GameCore::PlotCoord());
    if (!pUnit) return false;
    (void)kPlayer.GetEra();
    const GameCore::GreatPersonClassTypes eClass =
        static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    const int iActionCharges = pIndividualInfo->GetActionCharges();
    pUnit->EditGreatPerson().Set(eIndividual, eClass, iActionCharges);
    if (!GameCore::Unit::Placement::Set(pUnit, kLocation, 1, 0)) {
        GameCore::Unit::Manager::Edit().DestroyUnit(pUnit, false);
        return false;
    }
    GameCore::AI::GameModifierAnalysis treeTrigger;
    treeTrigger.UnitList.push_back(pUnit->GetID());
    GameCore::Game::Signals& kSignals = GameCore::Context::Globals::GetGame()->GetSignals();
    kSignals.OnUnitInitialized.Dispatch(pUnit, nullptr);
    kSignals.OnGreatPersonCreated.Dispatch(pUnit, eIndividual, GameCore::YieldTypes::NO_YIELD, 0);
    if (!(pUnit->GetGreatPerson().HasPassiveEffect() &&
          pUnit->GetGreatPerson().GetGreatPersonEra() != GameCore::EraTypes::NO_ERA &&
          pUnit->GetGreatPerson().GetGreatPersonEraChronologyIndex() + 1 >=
              static_cast<int>(kPlayer.GetEra()))) {
        kPlayer.GetSignals().OnAiUnitEvent.Dispatch(
            GameCore::AI::AI_EVENT_MANAGE_GREAT_PERSON, &treeTrigger);
    }
    GameCore::Reporting::Event::Send(0x8dfa08b7u,
        pUnit->GetComponentID(), static_cast<int>(eClass), static_cast<int>(eIndividual));
    return true;
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29d2e40
void GreatPeople::LogPersonAddedToPresentTimeline(const TimelineEntry& entry) const {
    LogEvent("Added to Present Timeline", entry);
}

// Linux XP2 RVA 0x29d3040
void GreatPeople::LogPersonGrantedToPlayer(const TimelineEntry& entry) const {
    LogEvent("Granted to Player", entry);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29d32c0
void GreatPeople::LogEvent(const char* sEvent, const TimelineEntry& entry) const {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xcfaa18f0u);
    if (!log || !log->IsEnabled()) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic line("");
    line.Format("%d, %s, %s", turn, sEvent, entry.toLogString().c_str());
    log->Message(line.c_str());
}

// Linux XP2 RVA 0x29ce450
AutoVariableString GreatPeople::RejectionEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eIndividual = %i, m_eRejectingPlayer = %i", m_eIndividual, m_eRejectingPlayer);
    return text;
}

// Linux XP2 RVA 0x29ce4d0
AutoVariableString GreatPeople::GuaranteeEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eClass = %i, m_ePlayer = %i, m_eEra=%i", m_eClass, m_ePlayer, m_eEra);
    return text;
}

// Linux XP2 RVA 0x29ce2d0
AutoVariableString GreatPeople::TimelineEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eIndividual = %i, m_eClass = %i, m_eEra = %i, m_iCost = %i, m_eClaimant = %i, m_iTurnGranted = %i",
        m_eIndividual, m_eClass, m_eEra, m_iCost, m_eClaimant, m_iTurnGranted);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29d33c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::TimelineEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29d3460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::GuaranteeEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29d3410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::RejectionEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "AutoVariableBodies.hpp"

namespace GameCore::Game {
GreatPeople::~GreatPeople() = default;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x29d0d70
void GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText) const {
    sText.Empty();
    if (eIndividual != static_cast<GameCore::GreatPersonIndividualTypes>(-1)) {
        CanEverEarnIndividual(ePlayer, eIndividual, &sText);
        return;
    }
}

} // namespace GameCore::Game

#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/InstanceUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2430
void Instance::Initialize(const GameCore::Player::Instance* pkPlayer, bool bInitializeChildObjects) {
    Fill(pkPlayer, &m_kConstant);
    Fill(pkPlayer, &m_kVariant, C6_CACHE_FULL);
    if (!bInitializeChildObjects) return;

    m_kProperties.Copy(pkPlayer->GetDynamicProperties(), nullptr, false);
    EditCities().Initialize(&pkPlayer->GetCities(), true);
    EditDistricts().Initialize(&pkPlayer->GetDistricts(), true);
    EditUnits().Initialize(&pkPlayer->GetUnits(), true);
    EditTechs().Initialize(&pkPlayer->GetTechs(), bInitializeChildObjects);
    EditCulture().Initialize(&pkPlayer->GetCulture(), bInitializeChildObjects);
    EditDiplomacy().Initialize(&pkPlayer->GetDiplomacy(), bInitializeChildObjects);
    EditDiplomaticAI().Initialize(&pkPlayer->GetDiplomaticAI(), bInitializeChildObjects);
    EditGrandStrategicAI().Initialize(&pkPlayer->GetGrandStrategicAI(), bInitializeChildObjects);
    EditGrandStrategicAI().Initialize(&pkPlayer->GetCultureAI(), bInitializeChildObjects);
    EditGrandStrategicAI().Initialize(&pkPlayer->GetResearchAI(), bInitializeChildObjects);
    EditReligion().Initialize(&pkPlayer->GetReligion(), bInitializeChildObjects);
    EditResources().Initialize(&pkPlayer->GetResources(), bInitializeChildObjects);
    EditTrade().Initialize(&pkPlayer->GetTrade(), bInitializeChildObjects);
    EditTreasury().Initialize(&pkPlayer->GetTreasury(), bInitializeChildObjects);
    EditWMDs().Initialize(&pkPlayer->GetWMDs());
    EditImprovements().Initialize(&pkPlayer->GetImprovements());
    EditStats().Initialize(&pkPlayer->GetStats(), true);
    EditGreatPeoplePoints().Initialize(&pkPlayer->GetGreatPeoplePoints(), bInitializeChildObjects);
    EditInfluence().Initialize(&pkPlayer->GetInfluence(), bInitializeChildObjects);
    EditInfluenceMap().Initialize(&pkPlayer->GetInfluenceMap());
    EditGovernors().Initialize(&GameCore::Player::Governors::Get(pkPlayer), bInitializeChildObjects);
}

// Linux XP2 RVA 0x27e2750
void Instance::Fill(const GameCore::Player::Instance* pkPlayer, GameCore::Player::Reflection::Constants1* pkData) {
    pkData->m_id = pkPlayer->GetID();
    pkData->m_team = pkPlayer->GetTeam();
    pkData->m_eCivilization = pkPlayer->GetCivilizationType();
    pkData->m_bWasEverAlive = pkPlayer->m_bWasEverAlive.get();
}

// Linux XP2 RVA 0x27e2790
void Instance::Fill(const GameCore::Player::Instance* pkPlayer, GameCore::Player::Reflection::Variants1* pkData, bool) {
    pkData->m_iScore = pkPlayer->GetScore();
    pkData->m_eEra = pkPlayer->GetEras().GetEra();
    pkData->m_bIsAlive = pkPlayer->m_bIsAlive.get();
    pkData->m_bIsMajor = pkPlayer->IsMajor();
    pkData->m_bIsMinor = pkPlayer->IsMinor();
    pkData->m_bIsFreeCities = pkPlayer->IsFreeCities();
    pkData->m_bIsTurnActive = pkPlayer->m_bIsTurnActive.get();
    pkData->m_bNeedsTurnActiveUpdate = GameCore::Player::Processor::NeedsTurnActivateUpdate(*pkPlayer);
    pkData->m_bDynamicTurnsSimultaneousMode = pkPlayer->m_bDynamicTurnsSimultaneousMode.get();
    pkData->m_bIsSimultaneousTurns = pkPlayer->IsSimultaneousTurns();
    pkData->m_bIsHuman = pkPlayer->IsHuman();
    pkData->m_eEndTurnBlockingType = pkPlayer->m_eEndTurnBlockingType;
    pkData->m_aeAgendas = pkPlayer->GetAgendas();
    pkData->m_aeAgendaVisibilities.assign(pkData->m_aeAgendas.size(), static_cast<DiplomaticVisibilityTypes>(-1));
    for (uint i = 0; i < pkData->m_aeAgendas.size(); ++i)
        pkData->m_aeAgendaVisibilities[i] = pkPlayer->GetVisibilityForAgenda(pkData->m_aeAgendas[i]);
}

// Linux XP2 RVA 0x27e2b50
void Instance::Update(const GameCore::Player::Instance* pkPlayer, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::Player::Reflection::Variants1 kVariants;
        Fill(pkPlayer, &kVariants, C6_CACHE_FULL);
    }
    Fill(pkPlayer, &m_kVariant, C6_CACHE_FULL);
    if (!bUpdateChildObjects) return;

    m_kProperties.Copy(pkPlayer->GetDynamicProperties(), nullptr, false);
    EditCities().Update(&pkPlayer->GetCities(), true, bSyncCheck);
    EditDistricts().Update(&pkPlayer->GetDistricts(), true, bSyncCheck);
    EditUnits().Update(&pkPlayer->GetUnits(), true, bSyncCheck);
    EditTechs().Update(&pkPlayer->GetTechs(), true, bSyncCheck);
    EditCulture().Update(&pkPlayer->GetCulture(), true, bSyncCheck);
    EditDiplomacy().Update(&pkPlayer->GetDiplomacy(), true, bSyncCheck);
    EditDiplomaticAI().Update(&pkPlayer->GetDiplomaticAI(), true);
    auto&& r_ = EditGrandStrategicAI();
    r_.Update(&pkPlayer->GetGrandStrategicAI(), true);
    r_.Update(&pkPlayer->GetCultureAI(), true);
    r_.Update(&pkPlayer->GetResearchAI(), true);
    EditReligion().Update(&pkPlayer->GetReligion(), true, bSyncCheck);
    EditResources().Update(&pkPlayer->GetResources(), true, bSyncCheck);
    EditTrade().Update(&pkPlayer->GetTrade(), true, bSyncCheck);
    EditTreasury().Update(&pkPlayer->GetTreasury(), true, bSyncCheck);
    EditWMDs().Update(&pkPlayer->GetWMDs(), true, bSyncCheck);
    EditImprovements().Update(&pkPlayer->GetImprovements(), true, bSyncCheck);
    EditStats().Update(&pkPlayer->GetStats(), true, bSyncCheck);
    EditGreatPeoplePoints().Update(&pkPlayer->GetGreatPeoplePoints(), true, bSyncCheck);
    EditInfluence().Update(&pkPlayer->GetInfluence(), true, bSyncCheck);
    EditInfluenceMap().Update(&pkPlayer->GetInfluenceMap(), bSyncCheck);
    EditGovernors().Update(&GameCore::Player::Governors::Get(pkPlayer), true, bSyncCheck);
}

} // namespace GameCore::Cache::Player

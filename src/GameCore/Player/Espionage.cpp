#include "GameCore/Unit/IInstanceComponentID.inl"
#include "c6elems.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/Player/Espionage.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af47c0
const GameCore::Player::Instance & Espionage::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2af4be0
GameCore::Player::Instance & Espionage::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "AutoVariable/Functions.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/Player/OffMapSpyList.hpp"
#include "GameCore/Player/OffMapSpy.inl"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"

#include <algorithm>

namespace GameCore::Player {

// Linux XP2 RVA 0x21d63a0
int Espionage::GetNumSpiesOffMap() const {
    return m_OffMapSpies.get().size();
}

// Linux XP2 RVA 0x2421980
void Espionage::ChangeGlobalOffenseBonus(int iDelta) {
    m_iGlobalOffenseBonus = m_iGlobalOffenseBonus.get() + iDelta;
}

// Linux XP2 RVA 0x24219a0
void Espionage::ChangeGlobalDefenseBonus(int iDelta) {
    m_iGlobalDefenseBonus = m_iGlobalDefenseBonus.get() + iDelta;
}

// Linux XP2 RVA 0x24219d0
void Espionage::ChangeExtraStealTechBoosts(int iDelta) {
    m_iExtraStealTechBoosts = m_iExtraStealTechBoosts.get() + iDelta;
}

// Linux XP2 RVA 0x27cf250
const GameCore::Player::MissionHistoryList & Espionage::GetMissionHistories() const {
    return m_MissionHistories.get();
}

// Linux XP2 RVA 0x2bea380
int Espionage::GetGlobalOffenseBonus() const {
    return m_iGlobalOffenseBonus.get();
}

// Linux XP2 RVA 0x2bea3c0
int Espionage::GetGlobalDefenseBonus() const {
    return m_iGlobalDefenseBonus.get();
}

// Linux XP2 RVA 0x2db58c0
int Espionage::GetExtraStealTechBoosts() const {
    return m_iExtraStealTechBoosts.get();
}

// Linux XP2 RVA 0x2704950
const GameCore::Player::OffMapSpy * Espionage::GetNthOffMapSpy(int iIndex) const {
    return &m_OffMapSpies.get()[iIndex];
}

// Linux XP2 RVA 0x21d6390
int Espionage::GetSpyCapacity() const {
    return m_iSpyCapacity.get();
}

// Linux XP2 RVA 0x2af1f30
void Espionage::ChangeSpyCapacity(int iDelta) {
    if (m_pPlayer->IsMajor()) {
        m_iSpyCapacity = m_iSpyCapacity.get() + iDelta;
    } else {
        m_iSpyCapacity = 0;
    }
}

// Linux XP2 RVA 0x2af3060
void Espionage::AddCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount,
                                                 int iPerXAmount) {
    const CounterSpyYieldAward entry{eYield, iAmount, iPerXAmount};
    m_aCounterSpyYieldAward.edit().push_back(entry);
}

// Linux XP2 RVA 0x2af0700
Espionage::Espionage()
    : m_syncArchive(*this, AutoVariableString("PlayerEspionage"), AutoVariable::GetSyncManager()),
      m_pPlayer(),
      m_iGlobalOffenseBonus(AutoVariableString("m_iGlobalOffenseBonus"), m_syncArchive),
      m_iGlobalDefenseBonus(AutoVariableString("m_iGlobalDefenseBonus"), m_syncArchive),
      m_iExtraStealTechBoosts(AutoVariableString("m_iExtraStealTechBoosts"), m_syncArchive),
      m_iSpyCapacity(AutoVariableString("m_iSpyCapacity"), m_syncArchive),
      m_CapturedSpies(AutoVariableString("m_CapturedSpies"), m_syncArchive),
      m_OffMapSpies(AutoVariableString("m_OffMapSpies"), m_syncArchive),
      m_CitiesWithSources(AutoVariableString("m_CitiesWithSources"), m_syncArchive),
      m_MissionHistories(AutoVariableString("m_MissionHistories"), m_syncArchive),
      m_aCounterSpyYieldAward(AutoVariableString("m_aCounterSpyYieldAward"), m_syncArchive),
      m_aTargetCitySpyYieldPercent(AutoVariableString("m_aTargetCitySpyYieldPercent"), m_syncArchive) {
    Reset();
}

// Linux XP2 RVA 0x2af0df0
Espionage::~Espionage() = default;

// Linux XP2 RVA 0x2af0d00
void Espionage::Reset() {
    m_iSpyCapacity = 0;
    m_iGlobalOffenseBonus = 0;
    m_iGlobalDefenseBonus = 0;
    m_iExtraStealTechBoosts = 0;
    m_CapturedSpies.edit().clear();
    m_OffMapSpies.edit().clear();
    m_CitiesWithSources.edit().clear();
    m_MissionHistories.edit().clear();
    m_aCounterSpyYieldAward.edit().clear();
    m_aTargetCitySpyYieldPercent.edit().clear();
}

// Linux XP2 RVA 0x2af0f20
GameCore::Player::Espionage & Espionage::operator=(const GameCore::Player::Espionage & rhs) {
    CopyAssignment(m_iSpyCapacity, rhs.m_iSpyCapacity.get());
    CopyAssignment(m_CapturedSpies, rhs.m_CapturedSpies.get());
    CopyAssignment(m_OffMapSpies, rhs.m_OffMapSpies.get());
    CopyAssignment(m_CitiesWithSources, rhs.m_CitiesWithSources.get());
    CopyAssignment(m_MissionHistories, rhs.m_MissionHistories.get());
    CopyAssignment(m_aCounterSpyYieldAward, rhs.m_aCounterSpyYieldAward.get());
    CopyAssignment(m_aTargetCitySpyYieldPercent, rhs.m_aTargetCitySpyYieldPercent.get());
    CopyAssignment(m_iGlobalOffenseBonus, rhs.m_iGlobalOffenseBonus.get());
    CopyAssignment(m_iGlobalDefenseBonus, rhs.m_iGlobalDefenseBonus.get());
    CopyAssignment(m_iExtraStealTechBoosts, rhs.m_iExtraStealTechBoosts.get());
    return *this;
}

// Linux XP2 RVA 0x2af1000
void Espionage::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    m_cityOccupiedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityOccupied.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnCityCaptured));
    m_playerDefeatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnPlayerDestroyed));
    m_spyDisruptRocketryHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyDisruptRocketry.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyGreatWorkHeistHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyGreatWorkHeist.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyRecruitPartisansHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyRecruitPartisans.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spySabotageProductionHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpySabotageProduction.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spySiphonFundsHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpySiphonFunds.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyStealTechBoostHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyStealTechBoost.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyFabricateScandalHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyFabricateScandal.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyFomentUnrestHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyFomentUnrest.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyNeutralizeGovernorHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyNeutralizeGovernor.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    m_spyBreachDamHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnSpyBreachDam.Subscribe(
        GameCore::Message::Slot(this, &Espionage::OnSpySuccessful));
    GameCore::Player::ComponentID id(GetPlayer().GetID(), 0,
                                     GameCore::Player::ComponentID::PLAYER_ESPIONAGE);
    m_syncArchive.SetID(id.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2af19f0
void Espionage::Uninitialize() {
    m_cityOccupiedHandle.Unsubscribe();
    m_playerDefeatedHandle.Unsubscribe();
    m_spyDisruptRocketryHandle.Unsubscribe();
    m_spyGreatWorkHeistHandle.Unsubscribe();
    m_spyRecruitPartisansHandle.Unsubscribe();
    m_spySabotageProductionHandle.Unsubscribe();
    m_spySiphonFundsHandle.Unsubscribe();
    m_spyStealTechBoostHandle.Unsubscribe();
    m_spyFabricateScandalHandle.Unsubscribe();
    m_spyFomentUnrestHandle.Unsubscribe();
    m_spyNeutralizeGovernorHandle.Unsubscribe();
    m_spyBreachDamHandle.Unsubscribe();
    m_syncArchive.SetID(0xffffffff);
    m_pPlayer = nullptr;
}

// Linux XP2 RVA 0x2af16b0
void Espionage::OnCityCaptured(GameCore::PlayerTypes, const GameCore::City::Instance * city) {
    if (!m_pPlayer->IsAlive()) return;
    const GameCore::PlayerTypes cityOwner = city->GetOwner();
    if (cityOwner != m_pPlayer->GetID() &&
        !m_pPlayer->GetDiplomacy().HasAllied(city->GetOwner())) return;
    GameCore::Player::Units & units = m_pPlayer->EditUnits();
    for (GameCore::Unit::Instance & unit : units) {
        if (unit.GetPlot() &&
            unit.GetPlot()->GetCityAttributes().GetOwningCity() == city->GetComponentID() &&
            unit.GetDefinition()->IsSpy()) {
            const GameCore::UnitOperationTypes operation = unit.GetEspionage().GetOperation();
            if (operation != static_cast<GameCore::UnitOperationTypes>(-1)) {
                GameCore::Unit::Operations::Manager::Edit().Clear(&unit);
                GameCore::Rules::Espionage::Get().AbortMission(operation, &unit);
            }
        }
    }
}

// Linux XP2 RVA 0x2af1870
void Espionage::OnPlayerDestroyed(GameCore::Player::Instance * destroyedPlayer) {
    const GameCore::PlayerTypes destroyedID = destroyedPlayer->GetID();
    GameCore::Player::CapturedSpyList::iterator newEnd = std::remove_if(
        m_CapturedSpies.edit().begin(), m_CapturedSpies.edit().end(),
        [destroyedID](const GameCore::Player::CapturedSpy & spy) {
            return spy.m_eOwningPlayer == destroyedID;
        });
    m_CapturedSpies.edit().erase(newEnd, m_CapturedSpies.edit().end());
}

// Linux XP2 RVA 0x2af18f0
void Espionage::OnSpySuccessful(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool) {
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1) || ePlayer != GetPlayer().GetID() || !pkCity) return;
    const auto & yields = m_aTargetCitySpyYieldPercent.get();
    for (const GameCore::Player::TargetCitySpyYieldPercent & entry : yields) {
        const GameCore::FixedPoint base = pkCity->GetYield(entry.m_eYieldType);
        const GameCore::FixedPoint amount =
            base.ScaleByPercentage(GameCore::FixedPoint(entry.m_iPercent), nullptr);
        EditPlayer().GrantYield(entry.m_eYieldType, amount);
    }
}

// Linux XP2 RVA 0x2af1ad0
void Espionage::DoTurn() {
    TurnStartExpireSources();
    TurnStartReturnSpies();
    CheckNotifications();
}

// Linux XP2 RVA 0x2af1af0
void Espionage::TurnStartExpireSources() {
    if (m_CitiesWithSources.get().size()) {
        auto aTemp = m_CitiesWithSources.edit();
        m_CitiesWithSources.edit().clear();
        for (GameCore::Player::CityWithSources & kCity : aTemp) {
            const int expireTurn = kCity.m_iExpireTurn;
            if (expireTurn > GameCore::Context::Globals::GetGame()->GetCurrentGameTurn())
                m_CitiesWithSources.edit().push_back(kCity);
        }
    }
}

// Linux XP2 RVA 0x2af1bc0
void Espionage::TurnStartReturnSpies() {
    if (!m_OffMapSpies.get().size()) return;
    auto aTemp = m_OffMapSpies.edit();
    m_OffMapSpies.edit().clear();
    for (GameCore::Player::OffMapSpy & kSpy : aTemp) {
        const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCityAt(kSpy.m_kReturnLocation);
        if (kSpy.m_iReturnTurn != -1 &&
            (!pkCity ||
             (kSpy.m_eReturnCityOwner != static_cast<GameCore::PlayerTypes>(-1) &&
              (pkCity->GetOwner() != kSpy.m_eReturnCityOwner ||
               GameCore::Context::Globals::GetPlayer(kSpy.m_eReturnCityOwner)
                   .GetDiplomacy().HasAllied(pkCity->GetOwner()))))) {
            GameCore::City::Instance * pkCapital = m_pPlayer->GetCities().GetCapitalCity();
            if (!pkCapital) continue;
            kSpy.m_kReturnLocation = pkCapital->GetLocation();
            AddReturningSpy(&kSpy);
            Localization::String szSummary;
            {
                const Localization::String summary =
                    Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_TO_CAPITAL");
                szSummary = summary;
            }
            szSummary << EditPlayer().GetNameManager().GetCitizenNameFromIndex(kSpy.m_iNameIndex);
            Localization::String szMessage;
            {
                const Localization::String message =
                    Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_MESSAGE");
                szMessage = message;
            }
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0xc50ce99b),
                pkCapital->GetLocation(), szMessage, szSummary);
            continue;
        }
        if (!(kSpy.m_iReturnTurn == -1 ||
              kSpy.m_iReturnTurn > GameCore::Context::Globals::GetGame()->GetCurrentGameTurn())) {
            AddReturningSpy(&kSpy);
            continue;
        }
        m_OffMapSpies.edit().push_back(kSpy);
    }
}

// Linux XP2 RVA 0x2af1ec0
void Espionage::CheckNotifications() {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x23d49db5));
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x652183a2));
}

// Linux XP2 RVA 0x2af1f90
int Espionage::GetSpyingOnLevel(GameCore::PlayerTypes eOpponent) const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (it->GetType() == static_cast<GameCore::UnitTypes>(-1)) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        const GameCore::PlotCoord kLocation = it->GetLocation();
        if (!kLocation.IsValid()) continue;
        if (it->GetPlot()->GetOwner() != eOpponent) continue;
        if (!it->HasPendingOperations()) continue;
        if (it->GetOperationQueue().Front()->eOperation !=
            GameCore::Unit::Operations::SpyListeningPost::GetOperationType()) continue;
        return it->GetExperience().GetLevel();
    }
    return 0;
}

// Linux XP2 RVA 0x2af2160
int Espionage::GetPromotionGlobalOffenseBonus() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    int total = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (!it->GetPlot()) continue;
        if (it->GetPlot()->GetOwner() != GetPlayer().GetID()) continue;
        total += it->GetEspionage().GetBoostAllSpies();
    }
    return total;
}

// Linux XP2 RVA 0x2af22d0
int Espionage::GetPromotionGlobalDefenseBonus() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    int total = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (!it->GetPlot()) continue;
        if (it->GetPlot()->GetOwner() != GetPlayer().GetID()) continue;
        total += it->GetEspionage().GetNerfAllEnemySpies();
    }
    return total;
}

// Linux XP2 RVA 0x2af2440
int Espionage::GetSpyNameIndex(GameCore::PlayerTypes eOpponent) const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (!it->GetPlot()) continue;
        if (it->GetPlot()->GetOwner() != eOpponent) continue;
        if (!it->HasPendingOperations()) continue;
        if (it->GetOperationQueue().Front()->eOperation !=
            GameCore::Unit::Operations::SpyListeningPost::GetOperationType()) continue;
        return GetPlayer().GetNameManager().GetIndexFromCitizenName(it->GetName());
    }
    return -1;
}

// Linux XP2 RVA 0x2af25f0
void Espionage::MoveSpyOffMap(GameCore::Unit::Instance * pkSpy, int iReturnTurn,
                              GameCore::PlotCoord kReturnLocation) {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    GameCore::Player::OffMapSpy spyRecord;
    spyRecord.m_eUnitTypeHash = definitions.At(static_cast<unsigned int>(pkSpy->GetType()))->GetUnitTypeHash();
    spyRecord.m_iNameIndex = GetPlayer().GetNameManager().GetIndexFromCitizenName(pkSpy->GetName());
    spyRecord.m_iLevel = pkSpy->GetExperience().GetLevel();
    spyRecord.m_iExperiencePoints = pkSpy->GetExperience().GetExperiencePoints();
    if (pkSpy->GetExperience().GetPromotions().size())
        spyRecord.m_ePromotions = pkSpy->GetExperience().GetPromotions();
    spyRecord.m_iReturnTurn = iReturnTurn;
    spyRecord.m_kReturnLocation = kReturnLocation;
    if (const GameCore::City::Instance * city = GameCore::City::CManager::GetCityAt(kReturnLocation))
        spyRecord.m_eReturnCityOwner = city->GetOwner();
    spyRecord.m_aiController = pkSpy->GetAiController();
    spyRecord.m_iOldUnitID = pkSpy->GetID();
    m_OffMapSpies.edit().push_back(spyRecord);
    GameCore::Unit::Manager::Edit().Kill(pkSpy, true, static_cast<GameCore::PlayerTypes>(-1));
}

// Linux XP2 RVA 0x2af27b0
GameCore::Unit::Instance * Espionage::AddReturningSpy(GameCore::Player::OffMapSpy * pkSpy) {
    GameCore::Unit::InitializationParameters kParams;
    kParams.m_bDoNotName = true;
    kParams.m_eUnitTypeHash = pkSpy->m_eUnitTypeHash;
    GameCore::Unit::Instance * pkReturningUnit = GameCore::Unit::Manager::Edit().InitUnit(
        &EditPlayer(), pkSpy->m_kReturnLocation, kParams);
    if (!pkReturningUnit) return pkReturningUnit;
    pkReturningUnit->EditExperience().SetVeteranName(
        EditPlayer().GetNameManager().GetCitizenNameFromIndex(pkSpy->m_iNameIndex));
    const GameCore::IDType iOldUnitID = pkSpy->m_iOldUnitID;
    if (iOldUnitID != static_cast<GameCore::IDType>(-1))
        m_pPlayer->EditUnits().SwapProposedPromotionUnitID(iOldUnitID, pkReturningUnit->GetID());
    pkReturningUnit->EditExperience().SetLevelAndExperience(pkSpy->m_iLevel, pkSpy->m_iExperiencePoints);
    for (auto itr = pkSpy->m_ePromotions.begin(); itr != pkSpy->m_ePromotions.end(); ++itr)
        pkReturningUnit->EditExperience().GrantPromotion(*itr, true);
    GameCore::AI::Control::Manager & controls = m_pPlayer->GetAiControlManager();
    if (controls.Find(pkSpy->m_aiController)) pkReturningUnit->SetAiController(pkSpy->m_aiController);
    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkReturningUnit, nullptr);
    GameCore::Reporting::Event::Type type(0xb653d624, 0x79f8c073);
    const GameCore::Player::ComponentID & componentID = pkReturningUnit->GetComponentID();
    GameCore::Reporting::Event::Send(type, componentID);
    return pkReturningUnit;
}

// Linux XP2 RVA 0x2af29b0
void Espionage::RemoveOffMapSpy(GameCore::Player::OffMapSpy * pkSpy) {
    auto newEnd = std::remove_if(
        m_OffMapSpies.edit().begin(), m_OffMapSpies.edit().end(),
        [pkSpy](const GameCore::Player::OffMapSpy & spy) {
            return spy.m_iNameIndex == pkSpy->m_iNameIndex;
        });
    m_OffMapSpies.edit().erase(newEnd, m_OffMapSpies.edit().end());
}

// Linux XP2 RVA 0x2af2ac0
void Espionage::AddCapturedSpy(GameCore::Unit::Instance * pkSpy) {
    const GameCore::Definition::UnitCollection & units = GameCore::Definitions::GetUnitDefinitions();
    GameCore::Player::CapturedSpy spyRecord;
    spyRecord.m_eOwningPlayer = pkSpy->GetOwner();
    spyRecord.m_eUnitTypeHash = units.At(static_cast<unsigned int>(pkSpy->GetType()))->GetUnitTypeHash();
    spyRecord.m_iNameIndex = GameCore::Context::Globals::GetPlayer(pkSpy->GetOwner())
                                 .GetNameManager().GetIndexFromCitizenName(pkSpy->GetName());
    spyRecord.m_iLevel = pkSpy->GetExperience().GetLevel();
    if (pkSpy->GetExperience().GetPromotions().size())
        spyRecord.m_ePromotions = pkSpy->GetExperience().GetPromotions();
    m_CapturedSpies.edit().push_back(spyRecord);
}

// Linux XP2 RVA 0x2af2c00
void Espionage::RemoveCapturedSpy(GameCore::PlayerTypes eOwner, int iNameIndex) {
    auto aTemp = m_CapturedSpies.edit();
    m_CapturedSpies.edit().clear();
    for (const GameCore::Player::CapturedSpy & spy : aTemp) {
        if (spy.m_eOwningPlayer == eOwner && spy.m_iNameIndex == iNameIndex) continue;
        m_CapturedSpies.edit().push_back(spy);
    }
}

// Linux XP2 RVA 0x2c6e4a0
const GameCore::Player::CapturedSpyList & Espionage::GetCapturedSpies() const {
    return m_CapturedSpies.get();
}

// Linux XP2 RVA 0x27cf200
int Espionage::GetNumSpiesCaptured() const {
    return m_CapturedSpies.get().size();
}

// Linux XP2 RVA 0x27cf210
const GameCore::Player::CapturedSpy * Espionage::GetNthCapturedSpy(int iIndex) const {
    if (iIndex < 0 || iIndex >= GetNumSpiesCaptured()) return nullptr;
    return &m_CapturedSpies.get()[iIndex];
}

// Linux XP2 RVA 0x2af2cc0
const GameCore::Player::CapturedSpy * Espionage::GetCapturedSpy(GameCore::PlayerTypes eOwner,
                                                                 int iNameIndex) const {
    for (const GameCore::Player::CapturedSpy & spy : m_CapturedSpies.get())
        if (spy.m_eOwningPlayer == eOwner && spy.m_iNameIndex == iNameIndex) return &spy;
    return nullptr;
}

// Linux XP2 RVA 0x2af2d20
void Espionage::ReturnAllCapturedSpies() {
    auto aTemp = m_CapturedSpies.edit();
    m_CapturedSpies.edit().clear();
    for (const GameCore::Player::CapturedSpy & kSpy : aTemp) {
        if (!GameCore::Player::Manager::GetInstance().IsAlive(kSpy.m_eOwningPlayer)) continue;
        GameCore::Player::Instance & kReceivingPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(kSpy.m_eOwningPlayer);
        if (!kReceivingPlayer.GetCities().GetCapitalCity()) continue;
        GameCore::Player::OffMapSpy kOffMapSpy;
        kOffMapSpy.m_eUnitTypeHash = kSpy.m_eUnitTypeHash;
        kOffMapSpy.m_ePromotions = kSpy.m_ePromotions;
        kOffMapSpy.m_iLevel = kSpy.m_iLevel;
        kOffMapSpy.m_iNameIndex = kSpy.m_iNameIndex;
        kOffMapSpy.m_kReturnLocation = kReceivingPlayer.GetCities().GetCapitalCity()->GetLocation();
        kOffMapSpy.m_aiController = static_cast<uint>(-1);
        kReceivingPlayer.EditEspionage().AddReturningSpy(&kOffMapSpy);
    }
}

// Linux XP2 RVA 0x2af2ea0
void Espionage::AddCityWithSources(GameCore::Player::CityID kID) {
    const auto & definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    GameCore::Player::CityWithSources source;
    source.m_ePlayer = kID.GetPlayer();
    source.m_uiID = kID.GetID();
    const uint hash = GameCore::Utilities::MakeHash("UNITOPERATION_SPY_GAIN_SOURCES");
    const int turns = definitions.Find(hash)->GetTurns();
    const int multiplier = GameCore::Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
    const int duration = turns * multiplier;
    const int adjusted = GameCore::Rules::Economic::Get().AdjustForGameSpeed(duration);
    source.m_iExpireTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() + adjusted;
    m_CitiesWithSources.edit().push_back(source);
}

// Linux XP2 RVA 0x2af2f60
bool Espionage::IsCityWithSources(GameCore::Player::CityID kID) const {
    for (const GameCore::Player::CityWithSources & source : m_CitiesWithSources.get())
        if (source.m_ePlayer == kID.GetPlayer() && source.m_uiID == kID.GetID()) return true;
    return false;
}

// Linux XP2 RVA 0x2af2fd0
int Espionage::GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) const {
    if (!pkCity) return 0;
    for (const GameCore::Player::CityWithSources & source : m_CitiesWithSources.get()) {
        if (source.m_ePlayer != pkCity->GetOwner() || source.m_uiID != pkCity->GetID()) continue;
        return source.m_iExpireTurn - GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    }
    return 0;
}

// Linux XP2 RVA 0x2af3090
void Espionage::RemoveCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount,
                                                    int iPerXAmount) {
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator> aTemp;
    aTemp = m_aCounterSpyYieldAward.get();
    m_aCounterSpyYieldAward.edit().clear();
    bool removed = false;
    for (auto it = aTemp.begin(); it != aTemp.end(); ++it) {
        if (!removed && (it->m_eYieldType == yield || it->m_iAmount == iAmount ||
                         it->m_iPerXLevel == iPerXAmount)) {
            removed = true;
        } else {
            m_aCounterSpyYieldAward.edit().push_back(*it);
        }
    }
}

// Linux XP2 RVA 0x2af3190
GameCore::FixedPoint Espionage::GetCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield) const {
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    GameCore::FixedPoint result(0);
    for (auto it = m_aCounterSpyYieldAward.get().begin();
         it != m_aCounterSpyYieldAward.get().end(); ++it) {
        if (it->m_eYieldType != yield || it->m_iPerXLevel <= 0) continue;
        result += GameCore::FixedPoint(it->m_iAmount) / GameCore::FixedPoint(it->m_iPerXLevel);
    }
    return result;
}

// Linux XP2 RVA 0x2af3260
void Espionage::ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes eYield, int iPercent) {
    if (eYield == static_cast<GameCore::YieldTypes>(-1)) return;
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    GameCore::Player::TargetCitySpyYieldPercent * found = eastl::find_if(
        m_aTargetCitySpyYieldPercent.edit().begin(), m_aTargetCitySpyYieldPercent.edit().end(),
        [yield](const GameCore::Player::TargetCitySpyYieldPercent & row) {
            return row.m_eYieldType == yield;
        });
    if (found) {
        if (found != m_aTargetCitySpyYieldPercent.get().end()) {
            found->m_iPercent += iPercent;
            return;
        }
    }
    GameCore::Player::TargetCitySpyYieldPercent k;
    k.m_eYieldType = yield;
    k.m_iPercent = iPercent;
    m_aTargetCitySpyYieldPercent.edit().push_back(k);
}

// Linux XP2 RVA 0x2af3360
int Espionage::GetTargetCitySpyYieldPercent(GameCore::YieldTypes eYield) const {
    if (eYield == static_cast<GameCore::YieldTypes>(-1)) return 0;
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    const auto & entries = m_aTargetCitySpyYieldPercent.get();
    auto it = eastl::find_if(
        entries.begin(), entries.end(), [yield](const GameCore::Player::TargetCitySpyYieldPercent & row) {
            return row.m_eYieldType == yield;
        });
    if (!it) return 0;
    if (it == entries.end()) return 0;
    return it->m_iPercent;
}

// Linux XP2 RVA 0x2af3420
bool Espionage::HasEscapingSpy() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (it->GetEspionage().IsEscapingSpy()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2af3540
bool Espionage::IsTrackingSpy() const {
    const GameCore::Definition::UnitCollection & units = GameCore::Definitions::GetUnitDefinitions();
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        GameCore::Player::Units & kPlayerUnits = majorCiv->EditUnits();
        for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
            if (it->GetOwner() == GetPlayer().GetID()) continue;
            if (it->IsDelayedDeath()) continue;
            if (!units.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
            GameCore::PlotCoord kLocation = it->GetLocation();
            if (kLocation.IsValid() && it->GetPlot()->GetOwner() == GetPlayer().GetID() &&
                it->GetEspionage().IsEscapingSpy()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2af3700
const GameCore::Unit::Instance * Espionage::GetNextEscapingSpy() const {
    const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Player::Units & units = GetPlayer().GetUnits();
    for (auto it = units.Begin(); it != units.End(); ++it) {
        if (it->IsDelayedDeath()) continue;
        if (!definitions.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
        if (it->GetEspionage().IsEscapingSpy()) return &*it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af3810
const GameCore::Unit::Instance * Espionage::GetNextPursuedSpy() const {
    const GameCore::Definition::UnitCollection & units = GameCore::Definitions::GetUnitDefinitions();
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        GameCore::Player::Units & kPlayerUnits = majorCiv->EditUnits();
        for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
            if (it->GetOwner() == GetPlayer().GetID()) continue;
            if (it->IsDelayedDeath()) continue;
            if (!units.At(static_cast<unsigned int>(it->GetType()))->IsSpy()) continue;
            GameCore::PlotCoord kLocation = it->GetLocation();
            if (kLocation.IsValid() && it->GetPlot()->GetOwner() == GetPlayer().GetID() &&
                it->GetEspionage().IsEscapingSpy()) return &*it;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af39e0
void Espionage::AddSpyMission(int iNameIndex, GameCore::UnitOperationTypes eOperation,
                              GameCore::PlayerTypes eTarget, int iPlotIndex, uint cityID,
                              GameCore::Rules::EspionageResultTypes eInitialResult,
                              int iNewLevel, int iLootInfo) {
    GameCore::Player::MissionHistoryRecord kRec;
    kRec.m_iNameIndex = iNameIndex;
    kRec.m_eOperation = GameCore::Types::GetIndex(eOperation);
    kRec.m_eTargetPlayer = eTarget;
    kRec.m_iTargetPlotIndex = iPlotIndex;
    kRec.m_uiTargetCityID = cityID;
    kRec.m_eInitialResult = eInitialResult;
    kRec.m_iLevelAfterMission = iNewLevel;
    kRec.m_iLootInfo = iLootInfo;
    kRec.m_iCompletionTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    m_MissionHistories.edit().push_back(kRec);
    if (eInitialResult != static_cast<GameCore::Rules::EspionageResultTypes>(2) &&
        eInitialResult != static_cast<GameCore::Rules::EspionageResultTypes>(4)) {
        GameCore::Reporting::Event::Type type(0x19087a58, 0x81c5bd7e);
        const int playerID = static_cast<int>(GetPlayer().GetID());
        const int index = static_cast<int>(m_MissionHistories.edit().size()) - 1;
        GameCore::Reporting::Event::Send(type, playerID, index);
    }
}

// Linux XP2 RVA 0x2af3ae0
void Espionage::UpdateWithEscapeResult(int iNameIndex, GameCore::UnitOperationTypes eOperation,
                                       GameCore::PlayerTypes eTarget, uint cityID,
                                       GameCore::Rules::EspionageResultTypes eEscapeResult,
                                       int iNewLevel) {
    int iIndex = static_cast<int>(m_MissionHistories.edit().size()) - 1;
    for (GameCore::Player::MissionHistoryList::reverse_iterator itr = m_MissionHistories.edit().rbegin();
         itr != m_MissionHistories.edit().rend(); ++itr, --iIndex) {
        if (itr->m_iNameIndex != iNameIndex || itr->m_eOperation != eOperation ||
            itr->m_eTargetPlayer != eTarget || itr->m_uiTargetCityID != cityID) continue;
        itr->m_eEscapeResult = eEscapeResult;
        if (itr->m_iLevelAfterMission < iNewLevel) itr->m_iLevelAfterMission = iNewLevel;
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x19087a58, 0x81c5bd7e),
                                         static_cast<int>(GetPlayer().GetID()), iIndex);
        return;
    }
}

} // namespace GameCore::Player

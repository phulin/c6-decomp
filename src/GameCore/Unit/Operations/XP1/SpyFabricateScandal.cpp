#include "GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceEditEspionage.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/EspionageEscaping.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Governor/Instance.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Random.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "String/BasicT.inl"
#include "FixedPointT.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyFabricateScandal.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbae70
void SpyFabricateScandal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbaea0
SpyFabricateScandal * SpyFabricateScandal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFabricateScandal.cpp",
        40, 51, 0) SpyFabricateScandal();
}

// Linux XP2 RVA 0x2dbaf10
UnitOperationTypes SpyFabricateScandal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbaf40
SpyFabricateScandal::SpyFabricateScandal() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbb0e0
void SpyFabricateScandal::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dbb1d0
bool SpyFabricateScandal::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dbb1f0
bool SpyFabricateScandal::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dbb2b0
int SpyFabricateScandal::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dbaf70
bool SpyFabricateScandal::CanStart(const Unit::Instance *pkUnit, const Operation &, const Map::Plot::Instance *pkPlot, bool, ResultsType *) const {
    if (!pkUnit) return false;

    const auto *unitDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
    if (unitDefinition && !unitDefinition->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (!pkPlot->IsCity()) return false;
    if (pkUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() != CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    const auto *city = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (!HasEnvoysToRemove(pkUnit, city)) return false;
    return !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(pkUnit->GetOwner(), GetOperationType(), pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2dbb200
bool SpyFabricateScandal::TurnStartCheck(Unit::Instance *pkUnit) {
    const auto *pkCity = City::CManager::GetCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!HasEnvoysToRemove(pkUnit, pkCity)) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
        return true;
    }
    if (pkUnit->GetEspionage().GetOperationEndTurn() > Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2dbbe70
bool SpyFabricateScandal::HasEnvoysToRemove(const Unit::Instance *pkUnit, const City::Instance *pkCity) const {
    if (!pkCity) return false;
    return Context::Globals::EditPlayer(pkCity->GetOwner()).GetInfluence().GetEnemyNonVirtualTokensReceived(pkUnit->GetOwner()) > 0;
}

// Linux XP2 RVA 0x2dbbec0
SpyFabricateScandal::AffectedPlayerList SpyFabricateScandal::RemoveGovernors(Unit::Instance *pkUnit, City::Instance *pkCity) {
    AffectedPlayerList aList;
    for (const auto playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (playerID == pkUnit->GetOwner()) continue;
        Player::Governors &kGovernors = Player::Governors::Edit(playerID);
        const Governor::Instance *pkCityGovernor = kGovernors.GetAssignedGovernor(pkCity);
        if (pkCityGovernor) {
            GovernorTypes eGovernor = pkCityGovernor->GetType();
            if (eGovernor != GovernorTypes::NO_GOVERNOR) {
                Governor::Instance *pkGovernor = kGovernors.EditGovernor(eGovernor);
                if (pkGovernor) {
                    kGovernors.UnassignGovernor(pkGovernor, false, true);
                    aList.push_back(playerID);
                }
            }
        }
    }
    return aList;
}

// Linux XP2 RVA 0x2dbbfc0
SpyFabricateScandal::AffectedPlayerList SpyFabricateScandal::RemoveEnvoys(Unit::Instance *pkUnit, City::Instance *pkCity) {
    AffectedPlayerList aList;
    int iNumToRemove = Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() +
        pkUnit->GetExperience().GetLevel() * Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED();
    Player::Instance &kCSPlayer = Context::Globals::EditPlayer(pkCity->GetOwner());
    int iTotal = kCSPlayer.GetInfluence().GetTotalTokensReceived();
    int iTotalAvailableForRemoval = iTotal - kCSPlayer.GetInfluence().GetTokensReceived(pkUnit->GetOwner());
    if (iTotalAvailableForRemoval <= iNumToRemove) {
        for (const auto playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (playerID != pkUnit->GetOwner()) {
                int iTokensPresent = kCSPlayer.GetInfluence().GetTokensReceived(playerID);
                if (iTokensPresent > 0) {
                    kCSPlayer.EditInfluence().ChangeTokensReceived(playerID, -iTokensPresent);
                    aList.push_back(playerID);
                }
            }
        }
    } else {
        aList = DistributeEnvoyRemoval(pkCity->GetOwner(), pkUnit->GetOwner(), iNumToRemove);
    }
    return aList;
}

// Linux XP2 RVA 0x2dbc1b0
SpyFabricateScandal::AffectedPlayerList SpyFabricateScandal::DistributeEnvoyRemoval(PlayerTypes eCSPlayer, PlayerTypes eSpyPlayer, int iNumToRemove) {
    struct PlayerEnvoyRecord {
        int iReceived;
        int iRemoved;
        PlayerTypes ePlayer;

        int GetEnvoys() {
            return iReceived - iRemoved;
        }
    };

    AffectedPlayerList aList;
    Player::Instance &kCSPlayer = Context::Globals::EditPlayer(eCSPlayer);
    eastl::vector<PlayerEnvoyRecord, eastl::allocator> aEnvoyInfo;
    for (const auto playerID : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (playerID == eSpyPlayer) continue;
        PlayerEnvoyRecord kRecord;
        kRecord.iReceived = kCSPlayer.GetInfluence().GetTokensReceived(playerID);
        kRecord.iRemoved = 0;
        kRecord.ePlayer = playerID;
        aEnvoyInfo.push_back(kRecord);
    }

    int iNumRemoved = 0;
    while (iNumRemoved < iNumToRemove) {
        int iMostEnvoysSeen = 0;
        PlayerTypes eMostEnvoyPlayer = static_cast<PlayerTypes>(-1);
        eastl::vector<PlayerTypes, eastl::allocator> aTiedPlayers;
        aTiedPlayers.clear();
        for (PlayerEnvoyRecord kRecord : aEnvoyInfo) {
            const int iEnvoys = kRecord.GetEnvoys();
            if (iEnvoys > iMostEnvoysSeen) {
                eMostEnvoyPlayer = kRecord.ePlayer;
                aTiedPlayers.clear();
                iMostEnvoysSeen = iEnvoys;
            } else if (iEnvoys == iMostEnvoysSeen) {
                aTiedPlayers.push_back(kRecord.ePlayer);
            }
        }

        if (aTiedPlayers.size() > 0) {
            aTiedPlayers.push_back(eMostEnvoyPlayer);
            const int iRemaining = iNumToRemove - iNumRemoved;
            if (iRemaining >= static_cast<int>(aTiedPlayers.size())) {
                for (auto eTiedPlayer : aTiedPlayers) {
                    auto it = eastl::find_if(aEnvoyInfo.begin(), aEnvoyInfo.end(),
                        // Linux XP2 RVA 0x2dbcc40
                        [&eTiedPlayer](const PlayerEnvoyRecord &kRecord) {
                            return kRecord.ePlayer == eTiedPlayer;
                        });
                    if (it != aEnvoyInfo.end()) {
                        ++it->iRemoved;
                        ++iNumRemoved;
                    }
                }
            } else {
                AffectedPlayerList aPlayersLosingOne;
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                for (int iI = 0; iI < iRemaining; ++iI) {
                    const int iChoice = fcn(static_cast<unsigned short>(aTiedPlayers.size()), "FabricateScandal Tied Envoy Choice");
                    aPlayersLosingOne.push_back(aTiedPlayers[iChoice]);
                    aTiedPlayers.erase(&aTiedPlayers[iChoice]);
                }
                for (auto eLosingPlayer : aPlayersLosingOne) {
                    auto it = eastl::find_if(aEnvoyInfo.begin(), aEnvoyInfo.end(),
                        // Linux XP2 RVA 0x2dbcc50
                        [&eLosingPlayer](const PlayerEnvoyRecord &kRecord) {
                            return kRecord.ePlayer == eLosingPlayer;
                        });
                    if (it != aEnvoyInfo.end()) {
                        ++it->iRemoved;
                        ++iNumRemoved;
                    }
                }
            }
        } else {
            int iSecondMost = 0;
            for (PlayerEnvoyRecord kRecord : aEnvoyInfo) {
                if (kRecord.ePlayer != eMostEnvoyPlayer) {
                    const int iEnvoys = kRecord.GetEnvoys();
                    if (iEnvoys >= iSecondMost) iSecondMost = iEnvoys;
                }
            }
            int iNumToRemoveFromMost = iMostEnvoysSeen - iSecondMost;
            if (iNumToRemoveFromMost > iNumToRemove) iNumToRemoveFromMost = iNumToRemove;
            auto it = eastl::find_if(aEnvoyInfo.begin(), aEnvoyInfo.end(),
                // Linux XP2 RVA 0x2dbcc60
                [&eMostEnvoyPlayer](const PlayerEnvoyRecord &kRecord) {
                    return kRecord.ePlayer == eMostEnvoyPlayer;
                });
            if (it != aEnvoyInfo.end() && iNumToRemoveFromMost > 0) {
                it->iRemoved += iNumToRemoveFromMost;
                iNumRemoved += iNumToRemoveFromMost;
            }
        }
    }

    for (const PlayerEnvoyRecord kRecord : aEnvoyInfo) {
        if (kRecord.iRemoved <= 0) continue;
        kCSPlayer.EditInfluence().ChangeTokensReceived(kRecord.ePlayer, -kRecord.iRemoved);
        aList.push_back(kRecord.ePlayer);
    }
    return aList;
}

// Linux XP2 RVA 0x2dbb420
void SpyFabricateScandal::ResolveOperation(Unit::Instance *pkUnit) {
    UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    Unit::Instance *pkCounterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    City::Instance *pkCity = City::CManager::EditCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    int iPlotIndex = pkUnit->GetPlot()->GetIndex();

    if (!pkCity) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    auto eResult = Rules::Espionage::Get().GetEspionageResult(eOperation, pkUnit, pkCounterSpy);
    if (pkUnit->GetPlot()->IsCity()) {
        if (Context::Globals::GetPlayer(pkUnit->GetPlot()->GetOwner()).IsMinor()) {
            if (eResult == Rules::EspionageResultTypes::ESPIONAGE_CAPTURED)
                eResult = Rules::EspionageResultTypes::ESPIONAGE_KILLED;
        }
    }

    switch (eResult) {
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED: {
        AffectedPlayerList govList = RemoveGovernors(pkUnit, pkCity);
        AffectedPlayerList envoyList = RemoveEnvoys(pkUnit, pkCity);
        Context::Globals::GetGame()->GetSignals().OnSpyFabricateScandal.Dispatch(pkUnit->GetOwner(), pkCity, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String szSummary;
        szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_SUMMARY");
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_MESSAGE");
        Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0xb8d11e4bu), pkUnit->GetComponentID(), szMessage, szSummary);

        for (auto ePlayer : envoyList) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_SUMMARY");
            szSummary << pkCity->GetName();
            szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_MESSAGE");
            Reporting::Notification::Send(ePlayer, Reporting::Notification::Type(0x26235ad5u), pkUnit->GetLocation(), szMessage, szSummary);
        }
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        AffectedPlayerList govList = RemoveGovernors(pkUnit, pkCity);
        AffectedPlayerList envoyList = RemoveEnvoys(pkUnit, pkCity);
        Context::Globals::GetGame()->GetSignals().OnSpyFabricateScandal.Dispatch(pkUnit->GetOwner(), pkCity, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String szSummary;
        szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_SUMMARY");
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_FABRICATE_SCANDAL_MESSAGE");
        Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0xb8d11e4bu), pkUnit->GetComponentID(), szMessage, szSummary);

        for (auto ePlayer : envoyList) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_SUMMARY");
            szSummary << pkCity->GetName();
            szMessage = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FABRICATE_SCANDAL_MESSAGE");
            Reporting::Notification::Send(ePlayer, Reporting::Notification::Type(0x26235ad5u), pkUnit->GetLocation(), szMessage, szSummary);
        }

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED:
        Rules::Espionage::Get().ResetFailedSpy(eOperation, pkUnit);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE:
        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().CaptureSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy) Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().KillSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy) Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy())
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    pkUnit->EditEspionage().SetOperationEndTurn(0);

    int iNameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner())
                         .GetNameManager().GetIndexFromCitizenName(pkUnit->GetName());
    int iLevel = pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote();
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
        iNameIndex, eOperation, pkCity->GetOwner(), iPlotIndex, pkCity->GetID(), eResult, iLevel, -1);
}

// Linux XP2 RVA 0x2dbc800
bool SpyFabricateScandal::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dbb2e0
Localization::String SpyFabricateScandal::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_FABRICATE_SCANDAL_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2dbb3a0
Localization::String SpyFabricateScandal::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    const int iBase = Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED();
    const int iEnvoys = iBase + pkUnit->GetExperience().GetLevel() *
        Context::Globals::GetParameters()->ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED();
    Localization::String text = Localization::Lookup("LOC_ESPIONAGE_FABRICATE_SCANDAL_ESTIMATE");
    text << iEnvoys;
    return text;
}

} // namespace GameCore::Unit::Operations::XP1

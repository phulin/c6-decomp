#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Game/DiplomaticRelationship.inl"
#include "GameCore/Game/Signals.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include <cstdlib>

// Linux XP2 RVA 0x2982690
void GameCore::Game::DiplomaticRelations::Reset() {
}

namespace GameCore::Game {

uint DiplomaticRelations::ms_uiComponentIndex = ~0u;
uint DiplomaticRelations::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2981040
DiplomaticRelations::DiplomaticRelations()
    : m_syncArchive(*this, "GameDiplomacy", AutoVariable::GetSyncManager()),
      m_maxNumPlayers("m_maxNumPlayers", m_syncArchive, 0, false),
      m_hasMet("m_hasMet", m_syncArchive),
      m_hasDeclaredFriendship("m_hasDeclaredFriendship", m_syncArchive),
      m_isPermanentlyAllied("m_isPermanentlyAllied", m_syncArchive),
      m_isInDefensivePact("m_isInDefensivePact", m_syncArchive),
      m_researchAgreementTech("m_researchAgreementTech", m_syncArchive),
      m_atWar("m_atWar", m_syncArchive),
      m_warInitiator("m_warInitiator", m_syncArchive),
      m_jointWarTarget("m_jointWarTarget", m_syncArchive),
      m_TypeofAlliance("m_TypeofAlliance", m_syncArchive),
      m_SharesSuzerain("m_SharesSuzerain", m_syncArchive),
      m_AmountOfAlliance("m_AmountOfAlliance", m_syncArchive),
      m_numGrievances("m_numGrievances", m_syncArchive),
      m_grievanceHolder("m_grievanceHolder", m_syncArchive),
      m_TensionScore("m_TensionScore", m_syncArchive),
      m_GrievanceLog("m_GrievanceLog", m_syncArchive),
      m_alliesShareVis("m_alliesShareVis", m_syncArchive) {}

// Linux XP2 RVA 0x2981860
// Linux XP2 RVA 0x29819b0
DiplomaticRelations::~DiplomaticRelations() = default;

// Linux XP2 RVA 0x29819d0
void DiplomaticRelations::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    const GameCore::Player::ComponentID componentID(
        static_cast<GameCore::PlayerTypes>(-1), 0,
        GameCore::Player::ComponentID::GAME_DIPLOMACY);
    m_syncArchive.SetID(componentID.GetBits());
    m_maxNumPlayers = 64;
    m_alliesShareVis = true;
    const int maxNumPlayers = m_maxNumPlayers.get();
    const unsigned int relationshipCount =
        static_cast<unsigned int>((maxNumPlayers - 1) * maxNumPlayers / 2);

    GameCore::Game::DiplomaticRelationship<bool> noRelationship;
    noRelationship.Value = false;
    noRelationship.GameTurn = -1;
    m_hasMet.edit().assign(relationshipCount, noRelationship);
    m_hasDeclaredFriendship.edit().assign(relationshipCount, noRelationship);
    m_isPermanentlyAllied.edit().assign(relationshipCount, noRelationship);
    m_isInDefensivePact.edit().assign(relationshipCount, noRelationship);

    GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> noResearchAgreement;
    noResearchAgreement.Value = static_cast<GameCore::TechTypes>(-1);
    noResearchAgreement.GameTurn = -1;
    m_researchAgreementTech.edit().assign(relationshipCount, noResearchAgreement);

    GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> noWar;
    noWar.Value = static_cast<GameCore::WarTypes>(-1);
    noWar.GameTurn = -1;
    m_atWar.edit().assign(relationshipCount, noWar);

    GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> noPlayer;
    noPlayer.Value = static_cast<GameCore::PlayerTypes>(-1);
    noPlayer.GameTurn = -1;
    m_warInitiator.edit().assign(relationshipCount, noPlayer);
    m_jointWarTarget.edit().assign(relationshipCount, noPlayer);

    GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> noAlliance;
    noAlliance.Value = static_cast<GameCore::AllianceTypes>(-1);
    noAlliance.GameTurn = -1;
    m_TypeofAlliance.edit().assign(relationshipCount, noAlliance);

    GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> noAmountofAlliance;
    noAmountofAlliance.Value = static_cast<GameCore::AllianceTypes>(-1);
    noAmountofAlliance.GameTurn = -1;
    m_AmountOfAlliance.edit().assign(relationshipCount, noAmountofAlliance);

    GameCore::Game::DiplomaticRelationship<int> noCount;
    noCount.Value = 0;
    noCount.GameTurn = -1;
    m_numGrievances.edit().assign(relationshipCount, noCount);
    m_grievanceHolder.edit().assign(relationshipCount, noPlayer);
    m_TensionScore.edit().assign(relationshipCount, noCount);
    m_SharesSuzerain.edit().assign(relationshipCount, noRelationship);
    m_GrievanceLog.edit().clear();

    ::String::Basic header(
        "Game Turn, Initiator, Recipient, Action, Details, Mayhem, Visibility");
    auto * logging = GameCore::Context::Globals::GetLogging();
    logging->SetLogFileName(0xb9fc3e2e, L"DiplomacySummary.csv", 0, header.c_str());
    logging->SetTypeEnabled(0xb9fc3e2e, true);

    if (m_pkParent) {
        auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
        m_allianceStartsHandle = signals.OnAllianceDeclared.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2,
                   GameCore::AllianceTypes alliance) {
                LogAllianceMade(player1, player2, static_cast<uint>(alliance));
            });
        m_allianceEndsHandle = signals.OnAllianceEnded.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2,
                   GameCore::AllianceTypes alliance) {
                LogAllianceEnded(player1, player2, static_cast<uint>(alliance));
            });
        m_gaveInfluenceHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
            [this](GameCore::Player::Instance * player1,
                   GameCore::Player::Instance * player2, int numTokens,
                   GameCore::PlayerTypes, bool) {
                LogGaveInfluence(player1, player2, numTokens);
            });
        m_dealOfferedHandle = signals.OnDealOffered.Subscribe(
            GameCore::Message::Slot(this, &DiplomaticRelations::LogDeal));
        m_denouncedHandle = signals.OnPlayerDenounced.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2) {
                LogDenouncement(player1, player2);
            });
        m_cityConqueredHandle = signals.OnCityConquered.Subscribe(
            [this](GameCore::PlayerTypes previousOwner,
                   const GameCore::City::Instance * city) {
                LogCityConquered(previousOwner, city);
            });
        m_delegationHandle = signals.OnDelegationEstablished.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2) {
                LogDelegation(player1, player2);
            });
        m_embassyHandle = signals.OnEmbassyEstablished.Subscribe(
            [this](const GameCore::Player::Instance * player1,
                   const GameCore::Player::Instance * player2) {
                LogEmbassy(player1, player2);
            });
    }
}

// Linux XP2 RVA 0x2982610
void DiplomaticRelations::Uninitialize() {
    m_allianceStartsHandle.Unsubscribe();
    m_allianceEndsHandle.Unsubscribe();
    m_gaveInfluenceHandle.Unsubscribe();
    m_dealOfferedHandle.Unsubscribe();
    m_denouncedHandle.Unsubscribe();
    m_cityConqueredHandle.Unsubscribe();
    m_delegationHandle.Unsubscribe();
    m_embassyHandle.Unsubscribe();
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2980fd0
DiplomaticRelations * DiplomaticRelations::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.cpp",
                0x102, 0x33, 0) DiplomaticRelations();
}

// Linux XP2 RVA 0x2980ec0
void DiplomaticRelations::SetJointWarTarget(GameCore::PlayerTypes initiator,
                                            GameCore::PlayerTypes partner,
                                            GameCore::PlayerTypes target) {
    auto & relationship = GetSymmetricDeal(initiator, partner, m_jointWarTarget.edit());
    relationship.Value = target;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2983170
bool DiplomaticRelations::IsAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a != b && GetSymmetricDealValue(a, b, m_TypeofAlliance.get()) != static_cast<GameCore::AllianceTypes>(-1);
}

// Linux XP2 RVA 0x2983880
bool DiplomaticRelations::IsPermanentlyAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a != b && GetSymmetricDealValue(a, b, m_isPermanentlyAllied.get());
}

// Linux XP2 RVA 0x2983190
int DiplomaticRelations::GetAlliancePointsPerTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                  ::String::Basic * TooltipString) const {
    const GameCore::Game::GlobalParameters * const & globals =
        GameCore::Context::Globals::GetParameters();
    const GameCore::Player::Instance & player1 = GameCore::Player::Manager::GetInstance().GetPlayer(a);
    const GameCore::Player::Diplomacy & pDiplomacy1 = player1.GetDiplomacy();
    const GameCore::Player::Instance & player2 = GameCore::Player::Manager::GetInstance().GetPlayer(b);
    const GameCore::Player::Diplomacy & pDiplomacy2 = player2.GetDiplomacy();
    int multiplier = globals->ALLIANCE_POINTS_MULTIPLIER();
    int points = globals->ALLIANCE_POINTS_MULTIPLIER();
    if (TooltipString) {
        Localization::String tempLocString =
            Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_DEFAULT");
        tempLocString << (static_cast<float>(points) / multiplier);
        TooltipString->Append(tempLocString.toUTF8());
    }

    int tradePoints = 0;
    if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(a, b)) {
        tradePoints = globals->ALLIANCE_POINTS_FOR_TRADE() +
                      pDiplomacy1.GetAlliancePointsForTradeModifier() +
                      pDiplomacy2.GetAlliancePointsForTradeModifier();
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_TRADE_ROUTES_TO_THEM");
            tempLocString << (static_cast<float>(tradePoints) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }
    points += tradePoints;

    tradePoints = 0;
    if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(b, a)) {
        tradePoints = globals->ALLIANCE_POINTS_FOR_TRADE() +
                      pDiplomacy1.GetAlliancePointsForTradeModifier() +
                      pDiplomacy2.GetAlliancePointsForTradeModifier();
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_TRADE_ROUTES_FROM_THEM");
            tempLocString << (static_cast<float>(tradePoints) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }
    points += tradePoints;

    int warPoints = pDiplomacy1.GetAlliancePointsForCommonEnemyModifier() +
                    pDiplomacy2.GetAlliancePointsForCommonEnemyModifier();
    int pointsFromWar = 0;
    if (warPoints) {
        for (GameCore::PlayerTypes otherPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (player1.IsAtWarWith(otherPlayer) && player2.IsAtWarWith(otherPlayer)) {
                pointsFromWar = warPoints;
                break;
            }
        }
        points += pointsFromWar;
    }
    if (TooltipString && pointsFromWar) {
        Localization::String tempLocString =
            Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_COMMON_ENEMY");
        tempLocString << (static_cast<float>(pointsFromWar) / multiplier);
        TooltipString->Append(tempLocString.toUTF8());
    }

    const auto society =
        GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(a, b);
    if (society != static_cast<decltype(society)>(-1)) {
        const int societyPoints = globals->ALLIANCE_POINTS_FOR_SOCIETY();
        points += societyPoints;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_SOCIETIES");
            tempLocString << (static_cast<float>(societyPoints) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }

    int iModifier = pDiplomacy1.GetAlliancePointsModifier();
    if (iModifier) {
        points += iModifier;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_YOUR_MODIFIER");
            tempLocString << (static_cast<float>(iModifier) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }
    iModifier = pDiplomacy2.GetAlliancePointsModifier();
    if (iModifier) {
        points += iModifier;
        if (TooltipString) {
            Localization::String tempLocString =
                Localization::Lookup("LOC_ALLIANCE_POINTS_FROM_THEIR_MODIFIER");
            tempLocString << (static_cast<float>(iModifier) / multiplier);
            TooltipString->Append(tempLocString.toUTF8());
        }
    }

    const GameCore::Player::Governors & kPlayerGovernorsA =
        GameCore::Player::Governors::Get(a);
    for (const GameCore::Governor::Instance & gov : kPlayerGovernorsA) {
        if (gov.GetAssignedCity()) {
            if (const GameCore::Governor::Instance * pkGovernor =
                    kPlayerGovernorsA.GetAssignedGovernor(gov.GetAssignedCity())) {
                if (pkGovernor->IsEstablished()) {
                    const int iPointsFromGovernors = pkGovernor->GetAlliancePoints();
                    if (iPointsFromGovernors > 0) {
                        points += iPointsFromGovernors;
                        if (TooltipString) {
                            Localization::String tempLocString = Localization::Lookup(
                                "LOC_ALLIANCE_POINTS_FROM_YOUR_GOVERNOR");
                            tempLocString << (static_cast<float>(iPointsFromGovernors) / multiplier);
                            TooltipString->Append(tempLocString.toUTF8());
                        }
                    }
                }
            }
        }
    }

    const GameCore::Player::Governors & kPlayerGovernorsB =
        GameCore::Player::Governors::Get(b);
    for (const GameCore::Governor::Instance & gov : kPlayerGovernorsB) {
        if (gov.GetAssignedCity()) {
            if (const GameCore::Governor::Instance * pkGovernor =
                    kPlayerGovernorsB.GetAssignedGovernor(gov.GetAssignedCity())) {
                if (pkGovernor->IsEstablished()) {
                    const int iPointsFromGovernors = pkGovernor->GetAlliancePoints();
                    if (iPointsFromGovernors > 0) {
                        points += iPointsFromGovernors;
                        if (TooltipString) {
                            Localization::String tempLocString = Localization::Lookup(
                                "LOC_ALLIANCE_POINTS_FROM_THEIR_GOVERNOR");
                            tempLocString << (static_cast<float>(iPointsFromGovernors) / multiplier);
                            TooltipString->Append(tempLocString.toUTF8());
                        }
                    }
                }
            }
        }
    }
    return points;
}

// Linux XP2 RVA 0x29838e0
void DiplomaticRelations::SetHasDeclaredFriendship(GameCore::PlayerTypes a,
                                                    GameCore::PlayerTypes b,
                                                    bool friendship) {
    auto & relationship = GetSymmetricDeal(a, b, m_hasDeclaredFriendship.edit());
    relationship.Value = friendship;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
    if (friendship) {
        signals.OnFriendshipDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Declared Friends", "");
    } else {
        signals.OnFriendshipEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Friendship Ends", "");
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xeaa9d373, 0x8654469f),
        GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(a)),
        GameCore::Reporting::Value(0xa1fbc372, static_cast<int>(b)),
        GameCore::Reporting::Value(0x15808e44, relationship.Value));
}

// Linux XP2 RVA 0x2983ba0
bool DiplomaticRelations::IsAtWar(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    if (a == b) return false;
    return GetSymmetricDealValue(a, b, m_atWar.get()) != static_cast<GameCore::WarTypes>(-1);
}

// Linux XP2 RVA 0x2983be0
void DiplomaticRelations::DecayGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    auto & grievance = GetSymmetricDeal(a, b, m_numGrievances.edit());
    auto & holder = GetSymmetricDeal(a, b, m_grievanceHolder.edit());
    const int iDelta = ComputeGrievanceChangePerTurn(a, b, nullptr);
    const int newValue = grievance.Value + iDelta;
    grievance.Value = newValue < 0 ? 0 : newValue;
    if (newValue <= 0) holder.Value = static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2983c70
void DiplomaticRelations::SetHasMet(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    auto & relationship = GetSymmetricDeal(a, b, m_hasMet.edit());
    relationship.Value = true;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    LogDiplomaticEvent(a, b, "Met", "");
}

// Linux XP2 RVA 0x2983e90
void DiplomaticRelations::SetIsAllied(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                      GameCore::AllianceTypes allied) {
    auto & relationship = GetSymmetricDeal(a, b, m_TypeofAlliance.edit());
    if (relationship.Value == allied &&
        relationship.GameTurn == GameCore::Context::Globals::GetGame()->GetCurrentGameTurn())
        return;
    const GameCore::AllianceTypes oldValue = relationship.Value;
    relationship.Value = allied;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
    if (allied != static_cast<GameCore::AllianceTypes>(-1)) {
        signals.OnAllianceDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b), allied);
        SetIsInDefensivePact(a, b, true);
        LogDiplomaticEvent(a, b, "Allied", "");
    } else {
        signals.OnAllianceEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b), oldValue);
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x068c17ef),
                                         static_cast<int>(a), static_cast<int>(b),
                                         static_cast<int>(oldValue));
        SetIsInDefensivePact(a, b, false);
        LogDiplomaticEvent(a, b, "Alliance Ends", "");
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xeaa9d373, 0x450c5dde),
        GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(a)),
        GameCore::Reporting::Value(0xa1fbc372, static_cast<int>(b)),
    GameCore::Reporting::Value(0x15808e44,
                               relationship.Value != static_cast<GameCore::AllianceTypes>(0)));

    if ((GameCore::Player::Manager::GetInstance().GetPlayer(a).GetDiplomacy().IsAlliancesProvideSharedVis() ||
         GameCore::Player::Manager::GetInstance().GetPlayer(b).GetDiplomacy().IsAlliancesProvideSharedVis()) &&
        ((allied == static_cast<GameCore::AllianceTypes>(-1)) !=
         (oldValue == static_cast<GameCore::AllianceTypes>(-1)))) {
        if (allied == static_cast<GameCore::AllianceTypes>(-1)) {
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(a, b);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(b, a);
        } else {
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(a, b);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(b, a);
        }
    }
}

// Linux XP2 RVA 0x2984270
void DiplomaticRelations::SetIsInDefensivePact(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                bool pact) {
    auto & relationship = GetSymmetricDeal(a, b, m_isInDefensivePact.edit());
    relationship.Value = pact;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
    if (pact) {
        signals.OnDefensivePactDeclared.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Defensive Pact", "");
    } else {
        signals.OnDefensivePactEnded.Dispatch(
            &GameCore::Player::Manager::GetInstance().GetPlayer(a),
            &GameCore::Player::Manager::GetInstance().GetPlayer(b));
        LogDiplomaticEvent(a, b, "Defensive Pact Ends", "");
    }
}

// Linux XP2 RVA 0x2984420
void DiplomaticRelations::ResetAllianceDuration(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    auto & relationship = GetSymmetricDeal(a, b, m_TypeofAlliance.edit());
    if (relationship.Value != static_cast<GameCore::AllianceTypes>(-1))
        relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2984470
void DiplomaticRelations::SetPermanentAlliance(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    SetHasDeclaredFriendship(a, b, true);
    auto & relationship = GetSymmetricDeal(a, b, m_isPermanentlyAllied.edit());
    relationship.Value = true;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
    auto & playerA = GameCore::Player::Manager::GetInstance().GetPlayer(a);
    auto & playerB = GameCore::Player::Manager::GetInstance().GetPlayer(b);
    signals.OnAllianceDeclared.Dispatch(&playerA, &playerB,
                                        static_cast<GameCore::AllianceTypes>(-1));
    LogDiplomaticEvent(a, b, "Permanently Allied", "");
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xeaa9d373, 0x450c5dde),
                                     GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(a)),
                                     GameCore::Reporting::Value(0xa1fbc372, static_cast<int>(b)),
                                     GameCore::Reporting::Value(0x15808e44, true));
    if (GameCore::Rules::Diplomacy::Get().AlliesShareVisibility()) {
        GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(a, b);
        GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(b, a);
    }
}

// Linux XP2 RVA 0x2984690
void DiplomaticRelations::SetResearchAgreementTech(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                   GameCore::TechTypes tech) {
    auto & relationship = GetSymmetricDeal(a, b, m_researchAgreementTech.edit());
    relationship.Value = tech;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & signals = GameCore::Context::Globals::GetGame()->GetSignals();
    auto & playerA = GameCore::Player::Manager::GetInstance().GetPlayer(a);
    auto & playerB = GameCore::Player::Manager::GetInstance().GetPlayer(b);
    if (tech != static_cast<GameCore::TechTypes>(-1)) {
        signals.OnResearchAgreementDeclared.Dispatch(&playerA, &playerB);
        LogDiplomaticEvent(a, b, "Research Agreement", "");
    } else {
        signals.OnResearchAgreementEnded.Dispatch(&playerA, &playerB);
        LogDiplomaticEvent(a, b, "Research Agreement Ends", "");
    }
}

// Linux XP2 RVA 0x2983d30
void DiplomaticRelations::LogDiplomaticEvent(PlayerTypes eInitiator, PlayerTypes eRecipient,
                                             ::String::Basic szEvent, ::String::Basic szDetails) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xb9fc3e2e);
    if (log && log->IsEnabled()) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        const float fMayhem = Context::Globals::GetGame()->GetGlobalAi().GetMayhemTracker().GetMayhem();
        const int iVisibility = static_cast<int>(
            Context::Globals::GetPlayer(eInitiator).GetDiplomacy().GetVisibilityOn(eRecipient));
        ::String::Basic event("");
        event.Format("%d, %d, %d, %s, %s, %6.1f, %d", turn, static_cast<int>(eInitiator),
                     static_cast<int>(eRecipient), szEvent.c_str(), szDetails.c_str(), fMayhem, iVisibility);
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2984c20
::String::Basic DiplomaticRelations::GetWarTypeString(WarTypes war) const {
    ::String::Basic warString("");
    switch (war) {
    case WarTypes::FORMAL_WAR: warString = "Formal"; break;
    case WarTypes::HOLY_WAR: warString = "Holy"; break;
    case WarTypes::LIBERATION_WAR: warString = "Liberation"; break;
    case WarTypes::RECONQUEST_WAR: warString = "Reconquest"; break;
    case WarTypes::PROTECTORATE_WAR: warString = "Protectorate"; break;
    case WarTypes::COLONIAL_WAR: warString = "Colonial"; break;
    case WarTypes::TERRITORIAL_WAR: warString = "Territorial"; break;
    case WarTypes::SURPRISE_WAR: warString = "Surprise"; break;
    case WarTypes::DEFENSIVE_PACT: warString = "Defensive Pact"; break;
    case WarTypes::JOINT_WAR: warString = "Joint War"; break;
    case WarTypes::SUZERAIN_WAR: warString = "Suzerain War"; break;
    case WarTypes::GOLDEN_AGE_WAR: warString = "Golden Age War"; break;
    case WarTypes::EMERGENCY_WAR: warString = "Emergency War"; break;
    case WarTypes::WAR_OF_RETRIBUTION: warString = "War of Retribution"; break;
    case WarTypes::IDEOLOGICAL_WAR: warString = "Ideological War"; break;
    default: break;
    }
    return warString;
}

// Linux XP2 RVA 0x2984860
void DiplomaticRelations::SetAtWar(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                   GameCore::WarTypes war) {
    if (!HasMet(a, b) && war != static_cast<GameCore::WarTypes>(-1))
        GameCore::Player::Manager::GetInstance().Meet(
            a, b, nullptr, GameCore::Player::ComponentID());

    auto & relationship = GetSymmetricDeal(a, b, m_atWar.edit());
    relationship.Value = war;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & initiator = GetSymmetricDeal(a, b, m_warInitiator.edit());
    initiator.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();

    if (war != static_cast<GameCore::WarTypes>(-1)) {
        initiator.Value = a;
        ::String::Basic warString = GetWarTypeString(war);
        LogDiplomaticEvent(a, b, "At War", warString);
        GameCore::Player::Manager::Edit().EditPlayer(a).EditDiplomacy().ResetDenouncement(b);
        GameCore::Player::Manager::Edit().EditPlayer(b).EditDiplomacy().ResetDenouncement(a);
        if (GameCore::Player::Manager::GetInstance().GetPlayer(a).IsAlive() &&
            GameCore::Player::Manager::GetInstance().GetPlayer(b).IsAlive()) {
            GameCore::Player::Manager::Edit().EditPlayer(a).EditDiplomacy().ExpelFromTerritory(
                b, GameCore::Player::Diplomacy::ExpelReason::WAR_DECLARED, nullptr);
            GameCore::Player::Manager::Edit().EditPlayer(b).EditDiplomacy().ExpelFromTerritory(
                a, GameCore::Player::Diplomacy::ExpelReason::WAR_DECLARED, nullptr);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibilityBlocker(a, b);
        }
    } else {
        initiator.Value = static_cast<GameCore::PlayerTypes>(-1);
        LogDiplomaticEvent(a, b, "Peace", "");
        if (GameCore::Player::Manager::GetInstance().GetPlayer(a).IsAlive() &&
            GameCore::Player::Manager::GetInstance().GetPlayer(b).IsAlive()) {
            GameCore::Player::Manager::Edit().EditPlayer(a).EditDiplomacy().ExpelFromTerritory(
                b, GameCore::Player::Diplomacy::ExpelReason::PEACE_DECLARED, nullptr);
            GameCore::Player::Manager::Edit().EditPlayer(b).EditDiplomacy().ExpelFromTerritory(
                a, GameCore::Player::Diplomacy::ExpelReason::PEACE_DECLARED, nullptr);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibilityBlocker(b, a);
            GameCore::Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibilityBlocker(a, b);
        }
    }
}

// Linux XP2 RVA 0x2984ee0
void DiplomaticRelations::SetSharesSuzerain(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                            bool shares) {
    auto & relationship = GetSymmetricDeal(a, b, m_SharesSuzerain.edit());
    relationship.Value = shares;
    relationship.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (shares)
        LogDiplomaticEvent(a, b, "Shares Suzerain", "");
    else
        LogDiplomaticEvent(a, b, "No longer shares Suzerain", "");
}

// Linux XP2 RVA 0x2985050
void DiplomaticRelations::SetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                     GameCore::AllianceTypes alliance, int amount) {
    auto & relationship = GetSymmetricDeal(a, b, m_AmountOfAlliance.edit());
    relationship.Value = alliance;
    relationship.GameTurn = amount;
}

// Linux XP2 RVA 0x29850e0
void DiplomaticRelations::ChangeGrievanceAndTension(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                    int amount) {
    ChangeGrievanceScore(a, b, amount);
    ChangeTensionScore(a, b, amount < 0 ? -amount : amount);
}

// Linux XP2 RVA 0x2985120
void DiplomaticRelations::ChangeGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                               int amount) {
    auto & grievance = GetSymmetricDeal(a, b, m_numGrievances.edit());
    auto & holder = GetSymmetricDeal(a, b, m_grievanceHolder.edit());
    grievance.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    GameCore::PlayerTypes otherPlayer;
    if (holder.Value == a || holder.Value == GameCore::PlayerTypes::NO_PLAYER) {
        if (holder.Value == GameCore::PlayerTypes::NO_PLAYER) holder.Value = a;
        otherPlayer = b;
        grievance.Value += amount;
    } else {
        otherPlayer = a;
        grievance.Value -= amount;
    }
    if (grievance.Value < 0) {
        holder.Value = otherPlayer;
        grievance.Value = std::abs(grievance.Value);
    }
}

// Linux XP2 RVA 0x29851e0
void DiplomaticRelations::ChangeTensionScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                             int amount) {
    auto & tension = GetSymmetricDeal(a, b, m_TensionScore.edit());
    if (amount > 0) tension.GameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    tension.Value += amount;
    if (tension.Value < 0) tension.Value = 0;
}

// Linux XP2 RVA 0x2985b00
int DiplomaticRelations::GetGrievanceScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    int result = 0;
    if (a != b) {
        const GameCore::PlayerTypes holder =
            GetSymmetricDealValue(a, b, m_grievanceHolder.get());
        if (holder != static_cast<GameCore::PlayerTypes>(-1)) {
            const int score = GetSymmetricDealValue(a, b, m_numGrievances.get());
            result = (holder == a ? 1 : -1) * score;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2985240
int DiplomaticRelations::ComputeGrievanceChangePerTurn(GameCore::PlayerTypes eTarget,
                                                       GameCore::PlayerTypes eInitiator,
                                                       ::String::Basic * szString) {
    int iReturnValue = 0;
    ::String::Basic szLineItems;
    GameCore::Player::Instance & kInitiator =
        GameCore::Context::Globals::GetPlayer(eInitiator);
    GameCore::Player::Instance & kTarget = GameCore::Context::Globals::GetPlayer(eTarget);
    if (IsAtWar(eTarget, eInitiator)) {
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_AT_WAR");
            *szString = szLocString.toUTF8();
        }
        return 0;
    }

    auto & grievanceValue = GetSymmetricDeal(eTarget, eInitiator, m_numGrievances.edit());
    auto & grievanceHolder = GetSymmetricDeal(eTarget, eInitiator, m_grievanceHolder.edit());
    GameCore::Player::Instance * pkGrievanceCauser =
        grievanceHolder.Value == eTarget ? &kInitiator : &kTarget;
    if (pkGrievanceCauser->GetDiplomacy().IsGrievanceDecayDisabled()) {
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_DISABLED");
            *szString = szLocString.toUTF8();
        }
        return 0;
    }

    int iDecayAmount = 0;
    if (grievanceValue.Value != 0) {
        const GameCore::EraTypes currentEra = GameCore::Game::Eras::Get().GetCurrentEra();
        const uint32 eraHash = GameCore::Definitions::GetEraDefinitions()
                                   .At(static_cast<uint>(currentEra))->GetEraTypeHash();
        const GameCore::Definition::Era_XP2 * pEraDef =
            GameCore::Definitions::GetEra_XP2Definitions().Find(eraHash);
        if (pEraDef) {
            iDecayAmount = -pEraDef->GetGrievanceDecayRate();
            iReturnValue += iDecayAmount;
            if (szString) {
                Localization::String szLocString =
                    Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_DECAY");
                szLocString << iDecayAmount;
                szLocString << GameCore::Definitions::GetEraDefinitions()
                                   .At(static_cast<uint>(currentEra))->GetName();
                szLineItems += szLocString.toUTF8();
            }
        }
    }

    if (grievanceHolder.Value == eTarget) {
        const GameCore::Player::Governors & kPlayerGovernorsA =
            GameCore::Player::Governors::Get(eInitiator);
        auto govIt = kPlayerGovernorsA.begin();
        auto govEnd = kPlayerGovernorsA.end();
        if (govIt != govEnd) {
            do {
                const GameCore::Governor::Instance & gov = *govIt;
                if (gov.GetAssignedCity() && gov.GetAssignedCity()->GetOwner() == eTarget &&
                    gov.GetAssignedCity()->IsCapital()) {
                    if (const GameCore::Governor::Instance * pkGovernor =
                            kPlayerGovernorsA.GetAssignedGovernor(gov.GetAssignedCity())) {
                        if (pkGovernor->IsEstablished()) {
                            const int iGovernorDelta =
                                pkGovernor->GetModifiedGrievancePointsCalculated();
                            iReturnValue -= iGovernorDelta;
                            if (szString) {
                                Localization::String szLocString = Localization::Lookup(
                                    "LOC_DIPLO_GRIEVANCE_TOOLTIP_GOVERNOR");
                                szLocString << -iGovernorDelta;
                                szLineItems += szLocString.toUTF8();
                            }
                        }
                    }
                }
                ++govIt;
            } while (govIt != govEnd);
        }
    }
    if (grievanceHolder.Value == eInitiator) {
        const GameCore::Player::Governors & kPlayerGovernorsB =
            GameCore::Player::Governors::Get(eTarget);
        auto govIt = kPlayerGovernorsB.begin();
        auto govEnd = kPlayerGovernorsB.end();
        if (govIt != govEnd) {
            do {
                const GameCore::Governor::Instance & gov = *govIt;
                if (gov.GetAssignedCity() && gov.GetAssignedCity()->GetOwner() == eInitiator &&
                    gov.GetAssignedCity()->IsCapital()) {
                    if (const GameCore::Governor::Instance * pkGovernor =
                            kPlayerGovernorsB.GetAssignedGovernor(gov.GetAssignedCity())) {
                        if (pkGovernor->IsEstablished()) {
                            const int iGovernorDelta =
                                pkGovernor->GetModifiedGrievancePointsCalculated();
                            iReturnValue -= iGovernorDelta;
                            if (szString) {
                                Localization::String szLocString = Localization::Lookup(
                                    "LOC_DIPLO_GRIEVANCE_TOOLTIP_GOVERNOR");
                                szLocString << -iGovernorDelta;
                                szLineItems += szLocString.toUTF8();
                            }
                        }
                    }
                }
                ++govIt;
            } while (govIt != govEnd);
        }
    }

    int iMultiplier = grievanceHolder.Value == eInitiator ? 1 : -1;
    if (kTarget.GetDiplomacy().IsOccupyingOriginalCapital(eInitiator)) {
        const int iDelta = iMultiplier *
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_CAPITAL_PER_TURN();
        iReturnValue += iDelta;
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    } else if (kTarget.GetDiplomacy().IsOccupyingOriginalCity(eInitiator)) {
        const int iDelta = iMultiplier *
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN();
        iReturnValue += iDelta;
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_NON_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    }
    if (kInitiator.GetDiplomacy().IsOccupyingOriginalCapital(eTarget)) {
        const int iDelta = -iMultiplier *
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_CAPITAL_PER_TURN();
        iReturnValue += iDelta;
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    } else if (kInitiator.GetDiplomacy().IsOccupyingOriginalCity(eTarget)) {
        const int iDelta = -iMultiplier *
            GameCore::Context::Globals::GetParameters()->GRIEVANCES_POSSESS_NON_CAPITAL_PER_TURN();
        iReturnValue += iDelta;
        if (szString) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_POSSESS_NON_CAPITAL");
            szLocString << iDelta;
            szLineItems += szLocString.toUTF8();
        }
    }

    if (grievanceHolder.Value != static_cast<GameCore::PlayerTypes>(-1)) {
        const int iModifier = GameCore::Context::Globals::GetPlayer(grievanceHolder.Value)
                                  .GetDiplomacy().GetGrievanceDecayModifier();
        if (iModifier > 0) {
            iReturnValue = static_cast<int>((static_cast<long long>(100 + iModifier) *
                                             iReturnValue) / 100);
            if (szString) {
                Localization::String szLocString = Localization::Lookup(
                    "LOC_DIPLO_GRIEVANCE_TOOLTIP_DECAY_MODIFIER");
                szLocString << iModifier;
                szLineItems += szLocString.toUTF8();
            }
        }
    }

    if (szString) {
        ::String::Basic szOutputString;
        if (iReturnValue < 0) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_LOSING");
            szOutputString = szLocString.toUTF8();
        } else if (iReturnValue > 0) {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_GAINING");
            szOutputString = szLocString.toUTF8();
        } else {
            Localization::String szLocString =
                Localization::Lookup("LOC_DIPLO_GRIEVANCE_TOOLTIP_UNCHANGED");
            szOutputString = szLocString.toUTF8();
        }
        szOutputString += szLineItems;
        *szString = szOutputString;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2985bb0
void DiplomaticRelations::AddGrievanceLogEntry(GameCore::Game::GrievanceLogItem & item, bool) {
    m_GrievanceLog.edit().push_back(item);
}

// Linux XP2 RVA 0x2985c10
int DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes target,
                                                   GameCore::PlayerTypes initiator) {
    return ComputeGrievanceChangePerTurn(target, initiator, nullptr);
}

// Linux XP2 RVA 0x2986760
int DiplomaticRelations::GetLastTurnPlayerWasOfferedDeal(GameCore::PlayerTypes player) const {
    for (GameCore::Player::Instance *const other : GameCore::Player::Manager::Get().GetAliveMajors()) {
        if (other->GetID() != player)
            (void)other->GetDiplomacy().GetLastTurnOfferedDeal(player);
    }
    return 0;
}

// Linux XP2 RVA 0x29826a0
void DiplomaticRelations::DoTurn() {
    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (const GameCore::PlayerTypes & a : kPlayerManager.GetAliveMajorIDs()) {
        for (const GameCore::PlayerTypes & b : kPlayerManager.GetAliveMajorIDs()) {
            if (a >= b || !IsAllied(a, b))
                continue;
            GameCore::Player::Instance & aPlayer =
                GameCore::Player::Manager::GetInstance().GetPlayer(a);
            GameCore::Player::Instance & bPlayer =
                GameCore::Player::Manager::GetInstance().GetPlayer(b);
            const int points = GetAlliancePointsPerTurn(a, b, nullptr);
            const int iIntialLevelA = aPlayer.GetDiplomacy().GetAllianceLevelWithPlayer(b);
            aPlayer.EditDiplomacy().ChangeAlliancePointsWithPlayer(b, points);
            bPlayer.EditDiplomacy().ChangeAlliancePointsWithPlayer(a, points);
            const int iNewLevelA = aPlayer.GetDiplomacy().GetAllianceLevelWithPlayer(b);
            if (iNewLevelA != iIntialLevelA) {
                GameCore::Context::Globals::GetGame()->GetSignals().OnAllianceLeveled.Dispatch(
                    aPlayer, bPlayer, iNewLevelA);
                Localization::String szSummary;
                {
                    const Localization::String & lookup =
                        Localization::Lookup("LOC_NOTIFICATION_ALLIANCE_LEVELED_SUMMARY");
                    szSummary = lookup;
                }
                szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(a).GetName();
                Localization::String szMessage;
                {
                    const Localization::String & lookup =
                        Localization::Lookup("LOC_NOTIFICATION_ALLIANCE_LEVELED_MESSAGE");
                    szMessage = lookup;
                }

                const GameCore::PlotCoord locationA = GameCore::City::CManager::GetLocation(
                    kPlayerManager.GetPlayer(a).GetCities().GetCapitalCity());
                GameCore::Reporting::Notification::Send(
                    b, GameCore::Reporting::Notification::Type(0x26f5feec), locationA,
                    szMessage, szSummary);

                {
                    const Localization::String & lookup =
                        Localization::Lookup("LOC_NOTIFICATION_ALLIANCE_LEVELED_SUMMARY");
                    szSummary = lookup;
                }
                szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(b).GetName();
                const GameCore::PlotCoord locationB = GameCore::City::CManager::GetLocation(
                    kPlayerManager.GetPlayer(b).GetCities().GetCapitalCity());
                GameCore::Reporting::Notification::Send(
                    a, GameCore::Reporting::Notification::Type(0x26f5feec), locationB,
                    szMessage, szSummary);
            }
        }
    }

    const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int friendshipsExpireTurn = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
        GameCore::Context::Globals::GetParameters()->DIPLOMACY_DECLARED_FRIENDSHIP_TIME_LIMIT(),
        static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
    const int allianceCurrentTurn =
        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int allianceExpireTurn = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
        GameCore::Context::Globals::GetParameters()->DIPLOMACY_ALLIANCE_TIME_LIMIT(),
        static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
    const int friendshipCutoff = currentTurn - friendshipsExpireTurn;

    if (friendshipCutoff > 0) {
        for (const GameCore::PlayerTypes & a : kPlayerManager.GetAliveMajorIDs()) {
            for (const GameCore::PlayerTypes & b : kPlayerManager.GetAliveMajorIDs()) {
                if (!IsAllied(a, b) && !IsPermanentlyAllied(a, b) &&
                    HasDeclaredFriendship(a, b) &&
                    GetDeclaredFriendshipTurn(a, b) < friendshipCutoff) {
                    SetHasDeclaredFriendship(a, b, false);
                    Localization::String szSummary;
                    {
                        const Localization::String & lookup = Localization::Lookup(
                            "LOC_NOTIFICATION_DIPLO_FRIENDSHIP_EXPIRED_SUMMARY");
                        szSummary = lookup;
                    }
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(a).GetName();
                    Localization::String szMessage;
                    {
                        const Localization::String & lookup = Localization::Lookup(
                            "LOC_NOTIFICATION_DIPLO_FRIENDSHIP_EXPIRED_MESSAGE");
                        szMessage = lookup;
                    }
                    const GameCore::PlotCoord locationA = GameCore::City::CManager::GetLocation(
                        kPlayerManager.GetPlayer(a).GetCities().GetCapitalCity());
                    GameCore::Reporting::Notification::Send(
                        b, GameCore::Reporting::Notification::Type(0x8090125a), locationA,
                        szMessage, szSummary);
                    {
                        const Localization::String & lookup = Localization::Lookup(
                            "LOC_NOTIFICATION_DIPLO_FRIENDSHIP_EXPIRED_SUMMARY");
                        szSummary = lookup;
                    }
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(b).GetName();
                    const GameCore::PlotCoord locationB = GameCore::City::CManager::GetLocation(
                        kPlayerManager.GetPlayer(b).GetCities().GetCapitalCity());
                    GameCore::Reporting::Notification::Send(
                        a, GameCore::Reporting::Notification::Type(0x8090125a), locationB,
                        szMessage, szSummary);
                }

                if (IsAllied(a, b) &&
                    GetDeclaredAllianceTurn(a, b) < allianceCurrentTurn - allianceExpireTurn) {
                    kPlayerManager.EditValidPlayer(a)->EditDiplomacy().SetHasAllied(
                        b, static_cast<GameCore::AllianceTypes>(-1));
                    if (!IsPermanentlyAllied(a, b))
                        SetHasDeclaredFriendship(a, b, false);
                    Localization::String szSummary;
                    {
                        const Localization::String & lookup = Localization::Lookup(
                            "LOC_NOTIFICATION_DIPLO_ALLIANCE_EXPIRED_SUMMARY");
                        szSummary = lookup;
                    }
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(a).GetName();
                    Localization::String szMessage;
                    {
                        const Localization::String & lookup = Localization::Lookup(
                            "LOC_NOTIFICATION_DIPLO_ALLIANCE_EXPIRED_MESSAGE");
                        szMessage = lookup;
                    }
                    const GameCore::PlotCoord locationA = GameCore::City::CManager::GetLocation(
                        kPlayerManager.GetPlayer(a).GetCities().GetCapitalCity());
                    GameCore::Reporting::Notification::Send(
                        b, GameCore::Reporting::Notification::Type(0xff0932c7), locationA,
                        szMessage, szSummary);
                    {
                        const Localization::String & lookup = Localization::Lookup(
                            "LOC_NOTIFICATION_DIPLO_ALLIANCE_EXPIRED_SUMMARY");
                        szSummary = lookup;
                    }
                    szSummary << GameCore::Player::Manager::GetInstance().GetPlayer(b).GetName();
                    const GameCore::PlotCoord locationB = GameCore::City::CManager::GetLocation(
                        kPlayerManager.GetPlayer(b).GetCities().GetCapitalCity());
                    GameCore::Reporting::Notification::Send(
                        a, GameCore::Reporting::Notification::Type(0xff0932c7), locationB,
                        szMessage, szSummary);
                }

                const GameCore::Definition::Alliance * allianceRef =
                    GameCore::Definitions::GetAllianceDefinitions().Find(0xd22c5d65);
                if (!allianceRef || GetAllianceType(a, b) !=
                        static_cast<GameCore::AllianceTypes>(allianceRef->GetCollectionIndex()) || a >= b)
                    continue;
                GameCore::Player::Instance & kFromPlayer = kPlayerManager.GetPlayer(a);
                GameCore::Player::Instance & kToPlayer = kPlayerManager.GetPlayer(b);
                const int numturns = kFromPlayer.GetDiplomacy().GetAllianceResearchTurns();
                if (numturns == 0)
                    continue;
                const int turnssinceenact =
                    GameCore::Game::GetInstance().GetCurrentGameTurn() -
                    GetDeclaredAllianceTurn(a, b);
                if (turnssinceenact <= 0 || turnssinceenact % numturns != 0)
                    continue;
                const GameCore::TechTypes eTech = kFromPlayer.GetTechs().FindBestTechtoStealFromPlayer(b);
                if (eTech != static_cast<GameCore::TechTypes>(-1))
                    kFromPlayer.EditTechs().TriggerBoost(eTech, static_cast<GameCore::BoostSource>(5));
                const GameCore::TechTypes eOtherTech = kToPlayer.GetTechs().FindBestTechtoStealFromPlayer(a);
                if (eOtherTech != static_cast<GameCore::TechTypes>(-1))
                    kToPlayer.EditTechs().TriggerBoost(eOtherTech, static_cast<GameCore::BoostSource>(5));
            }
        }
    }

    for (const GameCore::PlayerTypes & a : kPlayerManager.GetWasEverAliveMajorIDs()) {
        for (const GameCore::PlayerTypes & b : kPlayerManager.GetWasEverAliveMajorIDs()) {
            if (a < b && !IsAtWar(a, b) && HasMet(a, b))
                DecayGrievanceScore(a, b);
        }
    }
}

// Linux XP2 RVA 0x2cb7a20
void DiplomaticRelations::SetAlliesShareVisFlag(bool flag) {
    m_alliesShareVis = flag;
}

// Linux XP2 RVA 0x2980f10
const GameCore::Game::DiplomaticRelations & DiplomaticRelations::Get() {
    return *static_cast<const DiplomaticRelations*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2980f30
GameCore::Game::DiplomaticRelations & DiplomaticRelations::Edit() {
    return *static_cast<DiplomaticRelations*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2980f50
void DiplomaticRelations::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2983bc0
bool DiplomaticRelations::HasMet(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b || GetSymmetricDealValue(a, b, m_hasMet.get());
}

// Linux XP2 RVA 0x2983e70
int DiplomaticRelations::GetMetTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_hasMet.get());
}

// Linux XP2 RVA 0x29838a0
bool DiplomaticRelations::HasDeclaredFriendship(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a != b && GetSymmetricDealValue(a, b, m_hasDeclaredFriendship.get());
}

// Linux XP2 RVA 0x29838c0
int DiplomaticRelations::GetDeclaredFriendshipTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_hasDeclaredFriendship.get());
}

// Linux XP2 RVA 0x2983b60
int DiplomaticRelations::GetDeclaredAllianceTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_TypeofAlliance.get());
}

// Linux XP2 RVA 0x2983b80
GameCore::AllianceTypes DiplomaticRelations::GetAllianceType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::AllianceTypes>(-1) : GetSymmetricDealValue(a, b, m_TypeofAlliance.get());
}

// Linux XP2 RVA 0x29850a0
int DiplomaticRelations::GetAllianceModifierAmount(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? 0 : GetSymmetricDealGameTurn(a, b, m_AmountOfAlliance.get());
}

// Linux XP2 RVA 0x29850c0
GameCore::AllianceTypes DiplomaticRelations::GetAllianceModifierType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::AllianceTypes>(-1) : GetSymmetricDealValue(a, b, m_AmountOfAlliance.get());
}

// Linux XP2 RVA 0x2984670
bool DiplomaticRelations::IsInDefensivePact(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a != b && GetSymmetricDealValue(a, b, m_isInDefensivePact.get());
}

// Linux XP2 RVA 0x2984840
GameCore::TechTypes DiplomaticRelations::GetResearchAgreementTech(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::TechTypes>(-1) : GetSymmetricDealValue(a, b, m_researchAgreementTech.get());
}

// Linux XP2 RVA 0x2984e60
bool DiplomaticRelations::StartedWarWith(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a != b && GetSymmetricDealValue(a, b, m_warInitiator.get()) == a;
}

// Linux XP2 RVA 0x2980ea0
GameCore::WarTypes DiplomaticRelations::GetWarType(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? static_cast<GameCore::WarTypes>(-1) : GetSymmetricDealValue(a, b, m_atWar.get());
}

// Linux XP2 RVA 0x2984e80
int DiplomaticRelations::GetWarChangedTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_atWar.get());
}

// Linux XP2 RVA 0x2984ea0
int & DiplomaticRelations::EditWarChangedTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) {
    return EditSymmetricDealGameTurn(a, b, m_atWar.edit());
}

// Linux XP2 RVA 0x2984ed0
GameCore::PlayerTypes DiplomaticRelations::GetJointWarTarget(GameCore::PlayerTypes initiator, GameCore::PlayerTypes partner) const {
    return GetSymmetricDealValue(initiator, partner, m_jointWarTarget.get());
}

// Linux XP2 RVA 0x24290f0
bool DiplomaticRelations::GetAlliesShareVisFlag() const {
    return m_alliesShareVis.get();
}

// Linux XP2 RVA 0x2985010
bool DiplomaticRelations::SharesSuzerain(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b || GetSymmetricDealValue(a, b, m_SharesSuzerain.get());
}

// Linux XP2 RVA 0x2985030
int DiplomaticRelations::GetSharesSuzerainTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_SharesSuzerain.get());
}

// Linux XP2 RVA 0x2985b70
int DiplomaticRelations::GetTensionScore(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? 0 : GetSymmetricDealValue(a, b, m_TensionScore.get());
}

// Linux XP2 RVA 0x2985b90
int DiplomaticRelations::GetLastTensionIncreaseTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b) const {
    return a == b ? -1 : GetSymmetricDealGameTurn(a, b, m_TensionScore.get());
}

} // namespace GameCore::Game

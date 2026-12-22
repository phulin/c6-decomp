#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291c220
GameCore::PromiseTypes Warning::GetPromiseType(Types::Type eStatementType) {
    switch (eStatementType) {
    case Types::Type::WARNING_DONT_SETTLE_NEAR_ME:
        return GameCore::PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME;
    case Types::Type::WARNING_TOO_MANY_TROOPS_NEAR_ME:
        return GameCore::PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME;
    case Types::Type::WARNING_STOP_SPYING_ON_ME:
        return GameCore::PromiseTypes::PROMISE_DONT_SPY_ON_ME;
    case Types::Type::WARNING_STOP_DIGGING_UP_ARTIFACTS:
        return GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS;
    case Types::Type::WARNING_STOP_CONVERTING_MY_CITIES:
        return GameCore::PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES;
    default:
        return GameCore::PromiseTypes::NO_PROMISE;
    }
}

// Linux XP2 RVA 0x291c280
void Warning::Process(GameCore::Diplomacy::Session::Instance * pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        auto * toPlayer = &GameCore::Player::Manager::GetInstance().GetPlayer(GetToPlayer());
        const auto & definitions = GameCore::Definitions::GetDiplomaticAction_XP2Definitions();
        auto definition = definitions.begin();
        const auto definitionsEnd = definitions.end();
        for (; definition != definitionsEnd; ++definition) {
            if ((*definition)->GetPromiseTypeHash() == static_cast<uint32>(GetPromiseType(GetType()))) {
                GameCore::Player::Congress::Edit(GetFromPlayer()).ChangeDiplomaticFavor(
                    -(*definition)->GetFavorCost(), GameCore::FavorChangeReason::REQUEST);
                break;
            }
        }

        if (toPlayer->IsAI()) {
            GameCore::Diplomacy::Action::SetPromise * action =
                GameCore::Diplomacy::Action::SetPromise::Create(
                    GetFromPlayer(), GetToPlayer(), GetPromiseType(GetType()),
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), false);
            const auto result = toPlayer->GetDiplomaticAI().ProcessAction(*action, GetFromPlayer());
            delete action;

            if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED) {
                const auto session = GetSessionID();
                Manager::AddStatement(session,
                    MakeResponse(ResponseTypes::Type::POSITIVE, SubTypes::Type::POSITIVE));
                const GameCore::PlayerTypes from = GetFromPlayer();
                const GameCore::PlayerTypes to = GetToPlayer();
                const GameCore::PromiseTypes promise = GetPromiseType(GetType());
                Manager::SendActionFrom(from, GameCore::Diplomacy::Action::SetPromise::Create(
                    from, to, promise, GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), false), 1);
            } else {
                const auto session = GetSessionID();
                Manager::AddStatement(session,
                    MakeResponse(ResponseTypes::Type::NEGATIVE, SubTypes::Type::NEGATIVE));
                Manager::SendAction(GameCore::Diplomacy::Action::SetPromise::Create(
                    GetFromPlayer(), GetToPlayer(), GetPromiseType(GetType()),
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), true), 1);
            }
        }
    } else {
        const GameCore::PlayerTypes from = GetFromPlayer();
        const GameCore::PlayerTypes initiator = GetInitiator();
        const bool fromIsHuman = GameCore::Player::Manager::GetInstance().GetPlayer(GetFromPlayer()).IsHuman();
        if (from == initiator) {
            if (fromIsHuman) {
                Manager::CloseSession(GetSessionID());
                return;
            }
            Instance::Process(pkSession);
            return;
        }
        if (!fromIsHuman) {
            Instance::Process(pkSession);
            return;
        }

        if (GetResponseType() == ResponseTypes::Type::POSITIVE) {
            const auto initiatorType = GetInitiatorType();
            const auto session = GetSessionID();
            if (initiatorType == InitiatorTypes::Type::AI) {
                Manager::AddStatement(session,
                    MakeResponse(ResponseTypes::Type::POSITIVE, SubTypes::Type::POSITIVE));
                const GameCore::PlayerTypes sender = GetFromPlayer();
                Manager::SendActionFrom(sender, GameCore::Diplomacy::Action::SetPromise::Create(
                    GetToPlayer(), GetFromPlayer(), GetPromiseType(GetType()),
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), false), 1);
            } else {
                Manager::CloseSession(session);
            }
            return;
        }

        if (GetResponseType() == ResponseTypes::Type::NEGATIVE) {
            if (GetInitiatorType() != InitiatorTypes::Type::AI) {
                Manager::CloseSession(GetSessionID());
                return;
            }

            if (GetType() == Types::Type::WARNING_TOO_MANY_TROOPS_NEAR_ME) {
                auto * statement = DeclareWar::Create(
                    Types::Type::DECLARE_SURPRISE_WAR, GetFromPlayer(), GetToPlayer());
                statement->SetResponseType(ResponseTypes::Type::INITIAL);
                statement->SetInitiator(GetFromPlayer());
                Manager::AddStatement(GetSessionID(), statement);
                return;
            }

            GameCore::Context::Globals::EditPlayer(GetToPlayer())
                .EditDiplomacy().EditBlackboard().ChangeNoPromisesOn(GetFromPlayer(), 1);
            Manager::SendActionFrom(GetFromPlayer(), GameCore::Diplomacy::Action::SetPromise::Create(
                GetToPlayer(), GetFromPlayer(), GetPromiseType(GetType()),
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), true), 1);
            Manager::AddStatement(GetSessionID(),
                MakeResponse(ResponseTypes::Type::NEGATIVE, SubTypes::Type::NEGATIVE));
            return;
        }

        if (GetResponseType() == ResponseTypes::Type::RESPONSE_IGNORE) {
            if (GetInitiatorType() != InitiatorTypes::Type::AI) {
                Manager::CloseSession(GetSessionID());
                return;
            }

            Manager::SendActionFrom(GetFromPlayer(), GameCore::Diplomacy::Action::SetPromise::Create(
                GetToPlayer(), GetFromPlayer(), GetPromiseType(GetType()),
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), true), 1);
            Manager::CloseSession(GetSessionID());
            return;
        }
    }
}

// Linux XP2 RVA 0x291c930
Instance * Warning::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.cpp",
        240, 51, 0) Warning(eStatementTypeID);
}

// Linux XP2 RVA 0x291c9a0
Warning * Warning::Create(Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer,
                          GameCore::PlayerTypes eToPlayer,
                          const GameCore::Diplomacy::AI::AiStateInformation * pkAiState) {
    auto * statement = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.cpp",
        248, 51, 0) Warning(eStatementTypeID);
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    if (pkAiState) statement->SetAiInformation(*pkAiState);
    return statement;
}

// Linux XP2 RVA 0x291c910
bool Warning::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291c920
bool Warning::IsValid() const { return true; }

// Linux XP2 RVA 0x291ca50
void Warning::Register() {
    Manager::Register(Types::Type::WARNING_DONT_SETTLE_NEAR_ME, &Warning::Create);
    Manager::Register(Types::Type::WARNING_TOO_MANY_TROOPS_NEAR_ME, &Warning::Create);
    Manager::Register(Types::Type::WARNING_STOP_SPYING_ON_ME, &Warning::Create);
    Manager::Register(Types::Type::WARNING_STOP_DIGGING_UP_ARTIFACTS, &Warning::Create);
    Manager::Register(Types::Type::WARNING_STOP_CONVERTING_MY_CITIES, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_KUDO, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_WARNING, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_HIDDEN_AGENDA_KUDO, &Warning::Create);
    Manager::Register(Types::Type::DIPLOMATIC_HIDDEN_AGENDA_WARNING, &Warning::Create);
}

// Linux XP2 RVA 0x291c200
Warning::Warning(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291c8b0
Action::Types::Type Warning::GetActionType() const {
    if (GetType() == Types::Type::WARNING_DONT_SETTLE_NEAR_ME ||
        GetType() == Types::Type::WARNING_TOO_MANY_TROOPS_NEAR_ME ||
        GetType() == Types::Type::WARNING_STOP_SPYING_ON_ME ||
        GetType() == Types::Type::WARNING_STOP_DIGGING_UP_ARTIFACTS ||
        GetType() == Types::Type::WARNING_STOP_CONVERTING_MY_CITIES) {
        return Action::Types::Type::MAKE_PROMISE;
    }
    return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE;
}

} // namespace GameCore::Diplomacy::Statement

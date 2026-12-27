#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/Greeting.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a3e0
void Greeting::Process(Session::Instance* pkSession) {
    const auto toPlayer = GetToPlayer();
    if (toPlayer == Context::Globals::GetLocalPlayer()) {
        Instance::Process(pkSession);
        return;
    }

    const auto fromPlayer = GetFromPlayer();
    if (fromPlayer != Context::Globals::GetLocalPlayer()) return;

    const auto responseType = GetResponseType();
    if (responseType == ResponseTypes::Type::INITIAL) {
        const auto idSession = GetSessionID();
        Manager::AddStatement(idSession, Instance::MakeResponse(ResponseTypes::Type::NONE));
        return;
    }

    if (static_cast<uint>(responseType) == Utilities::MakeHash("CHOICE_DECLARE_FRIENDSHIP")) {
        const auto idSession = GetSessionID();
        const auto player = GetFromPlayer();
        Manager::AddStatement(idSession, player, Types::Type::DECLARE_FRIEND, nullptr);
    } else if (static_cast<uint>(responseType) == Utilities::MakeHash("CHOICE_DIPLOMATIC_DELEGATION")) {
        const auto idSession = GetSessionID();
        const auto player = GetFromPlayer();
        Manager::AddStatement(idSession, player, Types::Type::DIPLOMATIC_DELEGATION, nullptr);
    } else if (static_cast<uint>(responseType) == Utilities::MakeHash("CHOICE_RESIDENT_EMBASSY")) {
        const auto idSession = GetSessionID();
        const auto player = GetFromPlayer();
        Manager::AddStatement(idSession, player, Types::Type::RESIDENT_EMBASSY, nullptr);
    } else if (static_cast<uint>(responseType) == Utilities::MakeHash("CHOICE_OPEN_BORDERS")) {
        const auto idSession = GetSessionID();
        const auto player = GetFromPlayer();
        Manager::AddStatement(idSession, player, Types::Type::OPEN_BORDERS, nullptr);
    } else if (static_cast<uint>(responseType) == Utilities::MakeHash("CHOICE_DENOUNCE")) {
        const auto idSession = GetSessionID();
        const auto player = GetFromPlayer();
        Manager::AddStatement(idSession, player, Types::Type::DENOUNCE, nullptr);
    } else if (static_cast<uint>(responseType) == Utilities::MakeHash("CHOICE_RENEW_ALLIANCE")) {
        const auto idSession = GetSessionID();
        const auto player = GetFromPlayer();
        Manager::AddStatement(idSession, player, Types::Type::RENEW_ALLIANCE, nullptr);
    }
}

// Linux XP2 RVA 0x291a5d0
Instance* Greeting::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.cpp",
        127, 51, 0) Greeting(eStatementTypeID);
}

// Linux XP2 RVA 0x291a590
Action::Types::Type Greeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291a5a0
bool Greeting::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x291a5b0
bool Greeting::IsValid() const { return true; }

// Linux XP2 RVA 0x291a680
Greeting* Greeting::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291a640
Greeting* Greeting::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<Greeting*>(Create(Types::Type::GREETING));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x291a6b0
void Greeting::Register() { Manager::Register(Types::Type::GREETING, &Greeting::Create); }

// Linux XP2 RVA 0x291a3c0
Greeting::Greeting(Types::Type eType)
    : Instance(eType) {}

// Linux XP2 RVA 0x291a560
void Greeting::ToVariants(ParameterMap& kMap, const Session::Instance* pkSession) const { Instance::ToVariants(kMap, pkSession); }

// Linux XP2 RVA 0x291a570
void Greeting::FromVariants(const ParameterMap& kMap) { Instance::FromVariants(kMap); }

// Linux XP2 RVA 0x291a580
Instance* Greeting::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType, Instance* pkDestination) const { return Instance::MakeResponse(eResponseType, eSubType, pkDestination); }

// Linux XP2 RVA 0x291a5c0
bool Greeting::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return false;
}

} // namespace GameCore::Diplomacy::Statement

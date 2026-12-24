#include "GameCore/Diplomacy/Session/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2722f70
SessionID Instance::GetID() const { return m_id; }

// Linux XP2 RVA 0x27814b0
PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x2915120
void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }

// Linux XP2 RVA 0x27814c0
PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2915130
void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }

// Linux XP2 RVA 0x2917ab0
void Instance::Process(CommandTypes::Type eCommand, PlayerTypes eFromPlayer, const Statement::ParameterMap& kValues) {}

// Linux XP2 RVA 0x2915110
void Instance::SetID(SessionID id) { m_id = id; }

// Linux XP2 RVA 0x2916d10
Instance::Instance() = default;

// Linux XP2 RVA 0x2916d70
Instance::~Instance() {
    for (auto itr = m_kHistoricalStatements.begin(); itr != m_kHistoricalStatements.end(); ++itr)
        delete *itr;
    for (auto itr = m_kPendingStatements.begin(); itr != m_kPendingStatements.end(); ++itr)
        delete *itr;
    for (auto itr = m_kQueuedStatements.begin(); itr != m_kQueuedStatements.end(); ++itr)
        delete *itr;
}

// Linux XP2 RVA 0x2917470
bool Instance::HasQueuedStatements() const { return m_kQueuedStatements.size() != 0; }

// Linux XP2 RVA 0x2917b10
void Instance::AddToQueue(Statement::Instance* pkStatement) { if (pkStatement) m_kQueuedStatements.push_back(pkStatement); }

// Linux XP2 RVA 0x2917970
void Instance::Process(Statement::Instance* pkStatement) {
    if (!pkStatement) return;
    m_kHistoricalStatements.push_back(pkStatement);
    RemoveMatchingPendingStatement(pkStatement);
    pkStatement->Process(this);
}

// Linux XP2 RVA 0x29179c0
void Instance::RemoveMatchingPendingStatement(Statement::Instance* pkStatement) {
    for (auto it = m_kPendingStatements.begin(); it != m_kPendingStatements.end(); ++it) {
        if ((*it)->GetFromPlayer() == pkStatement->GetFromPlayer()) {
            delete *it;
            m_kPendingStatements.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x2917860
const Statement::Instance* Instance::GetResponseStatement(PlayerTypes eForPlayer) const {
    for (auto it = m_kHistoricalStatements.rbegin(); it != m_kHistoricalStatements.rend(); ++it) {
        if ((*it)->GetToPlayer() == eForPlayer) return *it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2917360
void Instance::Validate() {
    if (!Player::Manager::GetInstance().GetValidPlayer(GetFromPlayer())) return;
    for (auto it = m_kPendingStatements.begin(); it != m_kPendingStatements.end();) {
        auto* statement = *it;
        if (statement->IsValid()) {
            ++it;
        } else {
            it = m_kPendingStatements.erase(it);
            delete statement;
        }
    }
}

// Linux XP2 RVA 0x2917270
Statement::Instance* Instance::RemoveNextPendingStatement(PlayerTypes ePlayer, PlayerTypes eOtherPlayer, DiplomacyDirection eDirection) {
    if (eDirection == OUTGOING) {
        auto it = m_kPendingStatements.begin();
        if (it != m_kPendingStatements.end()) {
            do {
                auto* statement = *it;
                if (statement->GetFromPlayer() == ePlayer &&
                    (eOtherPlayer == PlayerTypes::NO_PLAYER || statement->GetToPlayer() == eOtherPlayer)) {
                    m_kPendingStatements.erase(it);
                    return statement;
                }
                ++it;
            } while (it != m_kPendingStatements.end());
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2916f00
uint Instance::GetStatementCount(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kHistoricalStatements.size();
    uint count = 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kHistoricalStatements) {
            if (statement->GetFromPlayer() == ePlayer) ++count;
        }
    } else {
        for (const auto* statement : m_kHistoricalStatements) {
            if (statement->GetToPlayer() == ePlayer) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2917140
uint Instance::GetPendingStatementCount(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kPendingStatements.size();
    uint count = 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kPendingStatements) {
            if (statement->GetFromPlayer() == ePlayer) ++count;
        }
    } else {
        for (const auto* statement : m_kPendingStatements) {
            if (statement->GetToPlayer() == ePlayer) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x29175a0
uint Instance::GetQueuedStatementCount(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kQueuedStatements.size();
    uint count = 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetFromPlayer() == ePlayer) ++count;
        }
    } else {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetToPlayer() == ePlayer) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2917030
bool Instance::HasPendingStatement(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kPendingStatements.size() != 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kPendingStatements) {
            if (statement->GetFromPlayer() == ePlayer) return true;
        }
    } else {
        for (const auto* statement : m_kPendingStatements) {
            if (statement->GetToPlayer() == ePlayer) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2917490
bool Instance::HasQueuedStatement(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) return m_kQueuedStatements.size() != 0;
    if (eDirection == OUTGOING) {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetFromPlayer() == ePlayer) return true;
        }
    } else {
        for (const auto* statement : m_kQueuedStatements) {
            if (statement->GetToPlayer() == ePlayer) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x29176d0
bool Instance::Add(Statement::Instance* pkStatement) {
    pkStatement->SetSessionID(m_id);
    if (pkStatement->GetInitiator() == PlayerTypes::NO_PLAYER)
        pkStatement->SetInitiator(GetFromPlayer());

    Manager::Log(pkStatement, "Adding to pending");
    m_kPendingStatements.push_back(pkStatement);

    if (pkStatement->GetFromPlayer() == Game::GetInstance().GetLocalPlayer()) {
        Manager::Log(pkStatement, "Broadcasting");
        Messages::DiplomacyStatement message;
        message.Init(*pkStatement);
        Messages::Manager::BroadcastMessage(message);
    }
    return true;
}

// Linux XP2 RVA 0x29177b0
bool Instance::AddStatement(PlayerTypes eFromPlayer, Statement::Types::Type eType,
                            const Statement::ParameterMap* pkValue) {
    const PlayerTypes eToPlayer = eFromPlayer == m_eFromPlayer ? m_eToPlayer : m_eFromPlayer;
    Statement::Instance* pkStatement = Manager::Create(eType, eFromPlayer, eToPlayer, nullptr);
    if (pkValue) pkStatement->FromVariants(*pkValue);
    return Add(pkStatement);
}

// Linux XP2 RVA 0x2917800
bool Instance::AddResponse(PlayerTypes eFromPlayer, uint uiResponseKey,
                           const Statement::ParameterMap*) {
    const auto eResponseType = static_cast<Statement::ResponseTypes::Type>(uiResponseKey);
    Statement::Instance* pkStatement;
    if (const Statement::Instance* pkResponseStatement = GetResponseStatement(eFromPlayer)) {
        pkStatement = pkResponseStatement->MakeResponse(eResponseType);
    } else {
        const PlayerTypes eToPlayer = eFromPlayer == m_eFromPlayer ? m_eToPlayer : m_eFromPlayer;
        pkStatement = Manager::Create(Statement::Types::Type::RESPONSE, eFromPlayer, eToPlayer, nullptr);
        pkStatement->SetResponseType(eResponseType);
    }
    return Add(pkStatement);
}

// Linux XP2 RVA 0x2917910
bool Instance::AddCommand(CommandTypes::Type eCommand, PlayerTypes eFromPlayer,
                          const Statement::ParameterMap*) {
    Messages::DiplomacySession message(m_id, eCommand, eFromPlayer);
    Messages::Manager::BroadcastMessage(message);
    return true;
}

// Linux XP2 RVA 0x2917ac0
bool Instance::ProcessQueue() {
    if (m_kQueuedStatements.size() != 0) {
        Statement::Instance* pkStatement = m_kQueuedStatements.front();
        Manager::Log(pkStatement, "Processing Queued Statement");
        m_kQueuedStatements.pop_front();
        Process(pkStatement);
    }
    return false;
}

// Linux XP2 RVA 0x2917b30
void Instance::Close(PlayerTypes eFromPlayer) {
    AddCommand(CommandTypes::Type::CLOSE, eFromPlayer, nullptr);
}

} // namespace GameCore::Diplomacy::Session

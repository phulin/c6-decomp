#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Diplomacy/Session/Functions.hpp"

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917ab0
void Instance::Process(CommandTypes::Type eCommand, PlayerTypes eFromPlayer, const Statement::ParameterMap& kValues) {}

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

// Linux XP2 RVA 0x2917030
bool Instance::HasPendingStatement(PlayerTypes ePlayer, DiplomacyDirection eDirection) const {
    if (eDirection == ANY_DIRECTION) { return m_kPendingStatements.size() != 0 ? true : false; }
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

Instance::Instance() = default;
}

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917b40
SessionID MakeID(PlayerTypes ePlayer1, PlayerTypes ePlayer2) {
    const auto first = static_cast<SessionID>(ePlayer1);
    const auto second = static_cast<SessionID>(ePlayer2);
    return ePlayer1 < ePlayer2 ? (first << 16) | (second & 0xffffu)
                               : (second << 16) | (first & 0xffffu);
}

// Linux XP2 RVA 0x2917b60
PlayerTypes GetPlayer1FromID(SessionID id) { return static_cast<PlayerTypes>(id & 0xffffu); }

// Linux XP2 RVA 0x2917b70
PlayerTypes GetPlayer2FromID(SessionID id) { return static_cast<PlayerTypes>(id >> 16); }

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

} // namespace GameCore::Diplomacy::Session

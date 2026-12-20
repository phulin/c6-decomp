#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cf40
DiplomaticActionContract::DiplomaticActionContract()
    : m_enemy("m_enemy", m_syncArchive, PlayerTypes{-1}),
      m_action("m_action", m_syncArchive, DiplomaticActions{-1}) {}

// Linux XP2 RVA 0x200d030
GameCore::AI::Control::Handle DiplomaticActionContract::Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority) {
    m_enemy.edit() = enemy;
    m_action.edit() = action;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200d0a0
bool DiplomaticActionContract::Execute(GameCore::AI::Diplomatic & controller) {
    // Native 0x200d0d1 calls Diplomatic::ChangeDealValue(m_action, m_enemy, GetPresentValue()),
    // which edits m_diploActionEvaluator[m_enemy] and calls ChangeDesirability when action != -1.
    if (m_action.m_value != DiplomaticActions{-1}) {
        controller.EditDiploActionEvaluators()[static_cast<int>(m_enemy.m_value)].ChangeDesirability(
            m_action.m_value, GetPresentValue());
    }
    return true;
}

// Linux XP2 RVA 0x200d0f0
bool DiplomaticActionContract::Update(const GameCore::AI::Diplomatic & controller) {
    if (m_enemy.m_value == PlayerTypes{-1}) return false;
    const auto& player = Context::Globals::GetPlayer(controller.GetPlayerId());
    const auto* diplomacy = player.GetDiplomacy();
    const auto enemy = m_enemy.m_value;
    const int enemyId = static_cast<int>(enemy);
    const auto isAtWar = [&] {
        if (!player.game || !player.game->GetPlayer(enemyId) || !player.game->turn_state(enemyId).IsAlive())
            return false;
        const auto* relations = DiplomaticRelationsFor(player);
        if (!relations && diplomacy && diplomacy->state) relations = &diplomacy->state->contacts.relations;
        if (!relations && diplomacy && diplomacy->manager && diplomacy->manager->wars)
            relations = &diplomacy->manager->wars->treaties().relations;
        if (relations) return relations->valid(enemyId) && relations->IsAtWar(player.GetID(), enemyId);
        return diplomacy && static_cast<unsigned>(enemyId) < diplomacy->at_war.size() && diplomacy->at_war[enemyId];
    };
    const auto& indices = GlobalAi::Get().indices;
    if (m_action.m_value == indices.diplomacy.DIPLOACTION_DENOUNCE) {
        if ((diplomacy && diplomacy->HasDenounced(enemyId)) || isAtWar()) {
            CompleteContract();
            return true;
        }
        if (controller.WantsToBefriend(enemy)) FailContract();
        return true;
    }
    if (m_action.m_value == indices.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR) {
        if (isAtWar()) {
            CompleteContract();
            return true;
        }
        const Simulation::Diplomacy::WarContext* warContext = nullptr;
        if (diplomacy) {
            if (diplomacy->state) warContext = &diplomacy->state->proposals.world;
            else if (diplomacy->manager) warContext = diplomacy->manager->wars;
        }
        const bool canDeclareWar = diplomacy && warContext &&
            diplomacy->CanDeclareWarOn(enemyId, Simulation::Diplomacy::War::surprise, false, false, -1, *warContext);
        if (!canDeclareWar || controller.WantsToBefriend(enemy)) FailContract();
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x200d250
bool DiplomaticActionContract::Validate(const GameCore::AI::Diplomatic &) const {
    return m_enemy.m_value != GetPlayer() && m_enemy.m_value != PlayerTypes{-1};
}

// Linux XP2 RVA 0x200d2a0
void DiplomaticActionContract::Read(Serialization::IStream & stream) {
    Contract::Read(stream);
    auto& in = stream.bytes;
    unsigned version;
    Simulation::MessageStream::Read(in, version);
    if (version != 2) throw std::invalid_argument("unsupported XP2 DiplomaticActionContract version");
    readPayload(in);
}

void DiplomaticActionContract::loadArchiveFields(Serialization::IStream& stream) {
    Contract::loadArchiveFields(stream);
    readPayload(stream.bytes);
}

void DiplomaticActionContract::readPayload(std::istream& in) {
    Simulation::MessageStream::Read(in, m_enemy.m_value);
    m_action.edit() = DiplomaticActions(Serialization::ReadHashToIndex(in, Definitions::GetDiplomaticActionDefinitions()));
}

// Linux XP2 RVA 0x200d330
void DiplomaticActionContract::Write(Serialization::OStream & stream) const {
    Contract::Write(stream);
    auto& out = stream.bytes;
    Simulation::MessageStream::Write(out, 2u);
    Simulation::MessageStream::Write(out, m_enemy.m_value);
    Serialization::WriteIndexToHash(out, unsigned(m_action.m_value), Definitions::GetDiplomaticActionDefinitions());
}

// Linux XP2 RVA 0x200e810
// Linux XP2 RVA 0x200e850
DiplomaticActionContract::~DiplomaticActionContract() = default;

} // namespace GameCore::AI::Control

#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "au/GameCore/AI/Control/DiplomaticActionContract.cpp.h"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200cf40
DiplomaticActionContract::DiplomaticActionContract()
    : m_enemy("m_enemy", m_syncArchive, static_cast<PlayerTypes>(-1), false),
      m_action("m_action", m_syncArchive, static_cast<DiplomaticActions>(-1), false) {}

// Linux XP2 RVA 0x200d030
GameCore::AI::Control::Handle DiplomaticActionContract::Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority) {
    m_enemy = enemy;
    m_action = action;
    return InitializeBase(player, owner, priority);
}

// Linux XP2 RVA 0x200d0a0
bool DiplomaticActionContract::Execute(GameCore::AI::Diplomatic& controller) {
    controller.ChangeDealValue(m_action.get(), m_enemy.get(), GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200d0f0
bool DiplomaticActionContract::Update(const GameCore::AI::Diplomatic& controller) {
    if (m_enemy == static_cast<GameCore::PlayerTypes>(-1)) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(controller.GetPlayerId());
    if (m_action == GameCore::AI::INDEX_DIPLOACTION_DENOUNCE) {
        if (player.GetDiplomacy().HasDenounced(m_enemy.get()) ||
            player.GetDiplomacy().IsAtWarWith(m_enemy.get())) {
            CompleteContract();
            return true;
        }
        if (controller.WantsToBefriend(m_enemy.get())) FailContract();
        return true;
    }

    if (m_action == GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) {
        if (player.GetDiplomacy().IsAtWarWith(m_enemy.get())) {
            CompleteContract();
            return true;
        }
        if (!player.GetDiplomacy().CanDeclareWarOn(
                m_enemy.get(), GameCore::WarTypes::SURPRISE_WAR, false, false, -1, nullptr) ||
            controller.WantsToBefriend(m_enemy.get())) {
            FailContract();
        }
    }
    return true;
}

// Linux XP2 RVA 0x200d250
bool DiplomaticActionContract::Validate(const GameCore::AI::Diplomatic&) const {
    if (m_enemy == GetPlayer() || m_enemy == static_cast<GameCore::PlayerTypes>(-1)) return false;
    return true;
}

// Linux XP2 RVA 0x200d2a0
void DiplomaticActionContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    stream >> m_enemy;
    m_action = DiplomaticActions(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetDiplomaticActionDefinitions(), version, 2, -1));
    if (version <= 1) stream >> m_action;
}

// Linux XP2 RVA 0x200d330
void DiplomaticActionContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 2u;
    stream << m_enemy;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_action.get()), Definitions::GetDiplomaticActionDefinitions());
}

} // namespace GameCore::AI::Control

#include "AutoVariableBodies.hpp"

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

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

} // namespace GameCore::AI::Control

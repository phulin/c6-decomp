#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_TeamPlayers.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342b90
// Linux XP2 RVA 0x2342c30
TeamPlayers::~TeamPlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342c50
const char* TeamPlayers::GetTypeName() { return "COLLECTION_TEAM_PLAYERS"; }

// Linux XP2 RVA 0x2342c60
void TeamPlayers::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342c70
bool TeamPlayers::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (owner) {
        const auto team = owner->GetTeam();
        items.reserve(players.size());
        for (const auto* player : players) {
            if (!player->IsAlive()) continue;
            if (player->GetTeam() != team) continue;
            items.emplace_back(MakeObject(player));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2342d90
bool TeamPlayers::OnInitialize(const CollectionParameters& parameters) {
    // Linux XP2 RVA 0x23fc720
    auto changed = [this](const GameCore::Player::Instance*) {
        OnPlayerRemovedFromOrAddedToGame();
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2342f30
void TeamPlayers::OnPlayerRemovedFromOrAddedToGame() { Invalidate(); }

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>> autoregTeamPlayers;

} // namespace

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AlliancePlayers.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399eb0
// Linux XP2 RVA 0x2399f20
AlliancePlayers::~AlliancePlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2399f40
const char* AlliancePlayers::GetTypeName() { return "COLLECTION_ALLIANCE_PLAYERS"; }

// Linux XP2 RVA 0x2399f50
void AlliancePlayers::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2399f60
bool AlliancePlayers::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (owner) {
        const auto alliance = owner->GetAlliance();
        auto* first = players.EditValidPlayer(std::get<0>(alliance));
        auto* second = players.EditValidPlayer(std::get<1>(alliance));
        items.reserve(2);
        if (first && first->IsAlive()) items.emplace_back(MakeObject(first));
        if (second && second->IsAlive()) items.emplace_back(MakeObject(second));
    }
    return true;
}

// Linux XP2 RVA 0x239a0a0
bool AlliancePlayers::OnInitialize(const CollectionParameters& parameters) {
    // Linux XP2 RVA 0x240b4c0
    auto changed = [this](GameCore::Player::Instance* player) {
        OnPlayerRemovedFromOrAddedToGame(player);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x239a1b0
void AlliancePlayers::OnPlayerRemovedFromOrAddedToGame(GameCore::Player::Instance* player) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) {
        Invalidate();
        return;
    }
    const auto alliance = owner->GetAlliance();
    if (player->GetID() == std::get<0>(alliance) || player->GetID() == std::get<1>(alliance))
        Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>> autoregAlliancePlayers;

} // namespace

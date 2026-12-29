#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_MajorPlayers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/MajorPlayers.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340590
void MajorPlayers::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2340580
const char* MajorPlayers::GetTypeName() { return "COLLECTION_MAJOR_PLAYERS"; }

// Linux XP2 RVA 0x23404c0
// Linux XP2 RVA 0x2340560
MajorPlayers::~MajorPlayers() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23405a0
bool MajorPlayers::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    items.reserve(players.size());
    for (const auto* player : players) {
        if (!player->IsAlive()) continue;
        items.emplace_back(MakeObject(player));
    }
    return true;
}

// Linux XP2 RVA 0x2340690
bool MajorPlayers::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fb210
        [this](const GameCore::Player::Instance* player) {
            if (player->IsMajor()) SimpleCollection::RemoveItem(MakeObject(player));
        });
    // Linux XP2 RVA 0x23fb340
    auto added = [this](const GameCore::Player::Instance* player) {
        if (player->IsMajor()) SimpleCollection::AddItem(MakeObject(player));
    };
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(added);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(added);
    return true;
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>> autoregMajorPlayers;
}

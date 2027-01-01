#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllTeams.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233ed60
// Linux XP2 RVA 0x233ee00
AllTeams::~AllTeams() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233ee20
const char* AllTeams::GetTypeName() { return "COLLECTION_ALL_TEAMS"; }

// Linux XP2 RVA 0x233ee30
void AllTeams::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233ee40
bool AllTeams::GetItems(ModifierObjectReferenceList& items) {
    const auto& playerManager = GameCore::Player::Manager::GetInstance();
    const auto& alivePlayers = playerManager.GetAlive();
    items.reserve(alivePlayers.size());
    for (auto* pkPlayer : alivePlayers) {
        if (pkPlayer->IsAlive()) {
            items.emplace_back(MakeObject(pkPlayer->GetTeam()));
        }
    }
    auto it = std::unique(items.begin(), items.end());
    items.erase(it, items.end());
    return true;
}

// Linux XP2 RVA 0x233ef60
bool AllTeams::OnInitialize(const CollectionParameters& parameters) {
    // Linux XP2 RVA 0x23fa580
    auto changed = [this](const GameCore::Player::Instance*) {
        OnPlayerRemovedFromOrAddedToGame();
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x233f100
void AllTeams::OnPlayerRemovedFromOrAddedToGame() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>> autoregAllTeams;

} // namespace

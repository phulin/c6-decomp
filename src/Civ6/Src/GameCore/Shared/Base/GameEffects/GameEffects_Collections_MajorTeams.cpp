#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_MajorTeams.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/MajorTeams.cpp.h"
#include <algorithm>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340920
void MajorTeams::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2340910
const char* MajorTeams::GetTypeName() { return "COLLECTION_MAJOR_TEAMS"; }

// Linux XP2 RVA 0x2340850
// Linux XP2 RVA 0x23408f0
MajorTeams::~MajorTeams() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2340930
bool MajorTeams::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    items.reserve(players.size());
    for (const auto* player : players) {
        const auto team = player->GetTeam();
        if (!player->IsAlive()) continue;
        items.emplace_back(MakeObject(team));
    }
    ASL::StdLib::Sort::sort(items.begin(), items.end());
    items.erase(std::unique(items.begin(), items.end()), items.end());
    return true;
}

// Linux XP2 RVA 0x2340a40
bool MajorTeams::OnInitialize(const CollectionParameters& parameters) {
    // Linux XP2 RVA 0x23fb540
    auto changed = [this](const GameCore::Player::Instance* player) {
        OnPlayerRemovedFromOrAddedToGame(player);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2340be0
void MajorTeams::OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance* player) {
    if (player->IsMajor()) Invalidate();
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>> autoregMajorTeams;
}

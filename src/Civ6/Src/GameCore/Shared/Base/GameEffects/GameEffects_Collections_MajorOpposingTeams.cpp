#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_MajorOpposingTeams.h"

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

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340060
// Linux XP2 RVA 0x2340100
MajorOpposingTeams::~MajorOpposingTeams() {
    m_OnPlayerRemovedFromGameEventHandle.Unsubscribe();
    m_OnPlayerAddedToGameEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2340120
const char* MajorOpposingTeams::GetTypeName() { return "COLLECTION_MAJOR_OPPOSING_TEAMS"; }

// Linux XP2 RVA 0x2340130
void MajorOpposingTeams::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("A collection of all teams containing major players EXCEPT the owner team.");
    info.ContextInterface<GameEffects::ITeamInterface>();
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

// Linux XP2 RVA 0x2340160
bool MajorOpposingTeams::GetItems(ModifierObjectReferenceList& items) {
    const auto& playerManager = GameCore::Player::Manager::GetInstance();
    const auto& majorPlayers = playerManager.GetAliveMajors();

    items.reserve(majorPlayers.size());
    for (auto* pkPlayer : majorPlayers) {
        const auto eTeam = pkPlayer->GetTeam();
        if (pkPlayer->IsAlive() && eTeam != m_eTeam) {
            items.emplace_back(MakeObject(eTeam));
        }
    }

    ASL::StdLib::Sort::sort(items.begin(), items.end());
    auto it = std::unique(items.begin(), items.end());
    items.erase(it, items.end());
    return true;
}

// Linux XP2 RVA 0x2340280
bool MajorOpposingTeams::OnInitialize(const CollectionParameters& parameters) {
    const auto owner = GetOwner();
    if (!owner) return false;
    auto* team = owner->QueryInterface<ITeamInterface>();
    if (!team) return false;
    m_eTeam = team->GetTeam();
    // Linux XP2 RVA 0x23fb060
    auto changed = [this](const GameCore::Player::Instance* player) {
        OnPlayerRemovedFromOrAddedToGame(player);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerAddedToGameEventHandle = signals.OnPlayerInitialized.Subscribe(changed);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2340480
void MajorOpposingTeams::OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance* player) {
    if (player->IsMajor() && player->GetTeam() != m_eTeam) Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>> autoregMajorOpposingTeams;

} // namespace

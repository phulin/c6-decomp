#include "GameEffects/Collections/TeamCapitalCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/TeamCapitalCities.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342630
const char* TeamCapitalCities::GetTypeName() { return "COLLECTION_TEAM_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x2342640
void TeamCapitalCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342970
void TeamCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x2342980
void TeamCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

// Linux XP2 RVA 0x23425a0
// Linux XP2 RVA 0x2342610
TeamCapitalCities::~TeamCapitalCities() {
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
    m_PlayerRemovedFromGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2342650
bool TeamCapitalCities::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (!owner) return true;
    const auto team = owner->GetTeam();
    items.reserve(players.size());
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        const auto& roster = player->GetCities();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& city = *it;
            if (city.IsCapital() && !city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2342830
bool TeamCapitalCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_PlayerCapitalCityChangedEventHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x23fc560
        [this](const GameCore::City::Instance*) {
            OnPlayerCapitalCityChanged();
        });
    m_PlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fc640
        [this](GameCore::Player::Instance*) {
            OnPlayerRemovedFromGame();
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/TeamCapitalCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>> autoregTeamCapitalCities;
}

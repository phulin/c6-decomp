#include "GameEffects/Collections/TeamCities.hpp"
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
#include "au/GameEffects/Collections/TeamCities.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fec0
const char* TeamCities::GetTypeName() { return "COLLECTION_TEAM_CITIES"; }

// Linux XP2 RVA 0x239fed0
void TeamCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23a0220
void TeamCities::OnCityBuiltOrDestroyed() {
    Invalidate();
}

// Linux XP2 RVA 0x239fe30
// Linux XP2 RVA 0x239fea0
TeamCities::~TeamCities() {
    m_OnCityBuilt.Unsubscribe();
    m_OnCityDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x239fee0
bool TeamCities::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (!owner) return true;
    const auto team = owner->GetTeam();
    std::size_t count = 0;
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        count += player->GetCities().GetCount();
    }
    items.reserve(count);
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        const auto& roster = player->GetCities();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& city = *it;
            if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a00e0
bool TeamCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuilt = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240e800
        [this](GameCore::City::Instance* city, bool) {
            if (!city->IsTransferring()) OnCityBuiltOrDestroyed();
        });
    m_OnCityDestroyed = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240e8f0
        [this](GameCore::City::Instance* city) {
            if (!city->IsTransferring()) OnCityBuiltOrDestroyed();
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/TeamCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>> autoregTeamCities;
}

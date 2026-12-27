#include "GameEffects/Collections/TeamDistricts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/TeamDistricts.cpp.h"

#include <cstddef>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23a02c0
const char* TeamDistricts::GetTypeName() { return "COLLECTION_TEAM_DISTRICTS"; }

// Linux XP2 RVA 0x23a02d0
void TeamDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23a0630
void TeamDistricts::OnDistrictConstructedOrDestroyed() {
    Invalidate();
}

// Linux XP2 RVA 0x23a0230
// Linux XP2 RVA 0x23a02a0
TeamDistricts::~TeamDistricts() {
    m_OnDistrictConstructed.Unsubscribe();
    m_OnDistrictDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x23a02e0
bool TeamDistricts::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (!owner) return true;
    const auto team = owner->GetTeam();
    std::size_t count = 0;
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        count += player->GetDistricts().GetCount();
    }
    items.reserve(count);
    for (const auto* player : players) {
        if (!player->IsAlive() || player->GetTeam() != team) continue;
        player->GetUnits();
        const auto& roster = player->GetDistricts();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& district = *it;
            if (district.IsComplete() && !district.IsMarkedForDelete()) items.push_back(MakeObject(&district));
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a04f0
bool TeamDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructed = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240e9e0
        [this](GameCore::District::Instance* district, bool) {
            OnDistrictConstructedOrDestroyed();
        });
    m_OnDistrictDestroyed = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240eac0
        [this](GameCore::District::Instance* district) {
            OnDistrictConstructedOrDestroyed();
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/TeamDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>> autoregTeamDistricts;
}

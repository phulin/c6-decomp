#include "GameEffects/Collections/AllianceCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllianceCities.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23992a0
void AllianceCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2399290
const char* AllianceCities::GetTypeName() { return "COLLECTION_ALLIANCE_CITIES"; }

// Linux XP2 RVA 0x2399200
// Linux XP2 RVA 0x2399270
AllianceCities::~AllianceCities() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23992b0
bool AllianceCities::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return true;
    const auto alliance = owner->GetAlliance();
    auto* first = players.EditValidPlayer(std::get<0>(alliance));
    auto* second = players.EditValidPlayer(std::get<1>(alliance));
    unsigned count = 0;
    if (first && first->IsAlive()) count += first->GetCities().GetCount();
    if (second && second->IsAlive()) count += second->GetCities().GetCount();
    items.reserve(count);
    if (first && first->IsAlive()) {
        for (auto city = first->GetCities().begin(); city != first->GetCities().end(); ++city) {
            const auto& item = *city;
            if (!item.IsDelayedDeath()) items.emplace_back(MakeObject(&item));
        }
    }
    if (second && second->IsAlive()) {
        for (auto city = second->GetCities().begin(); city != second->GetCities().end(); ++city) {
            const auto& item = *city;
            if (!item.IsDelayedDeath()) items.emplace_back(MakeObject(&item));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2399570
bool AllianceCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240b020
        [this](GameCore::City::Instance* city, bool) {
            if (!city->IsTransferring()) OnCityBuildOrDestroyed(city);
        });
    m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240b120
        [this](GameCore::City::Instance* city) {
            if (!city->IsTransferring()) OnCityBuildOrDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x23996b0
void AllianceCities::OnCityBuildOrDestroyed(GameCore::City::Instance* city) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (city->GetOwner() == std::get<0>(alliance) || city->GetOwner() == std::get<1>(alliance))
        Invalidate();
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllianceCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>> autoregAllianceCities;
}

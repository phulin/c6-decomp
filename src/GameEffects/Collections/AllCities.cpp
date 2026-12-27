#include "GameEffects/Collections/AllCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllCities.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2398c00
void AllCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2398bf0
const char* AllCities::GetTypeName() { return "COLLECTION_ALL_CITIES"; }

// Linux XP2 RVA 0x2398b60
// Linux XP2 RVA 0x2398bd0
AllCities::~AllCities() {
    m_OnCityBuilt.Unsubscribe();
    m_OnCityDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x2398c10
bool AllCities::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* player : players) {
        const auto& roster = player->GetCities();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& city = *it;
            if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2398d60
bool AllCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuilt = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240ab80
        [this](GameCore::City::Instance* city, bool) {
            SimpleCollection::AddItem(MakeObject(city));
        });
    m_OnCityDestroyed = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240aca0
        [this](GameCore::City::Instance* city) {
            SimpleCollection::RemoveItem(MakeObject(city));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>> autoregAllCities;
}

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllianceCities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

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

// Linux XP2 RVA 0x2399200
// Linux XP2 RVA 0x2399270
AllianceCities::~AllianceCities() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2399290
const char* AllianceCities::GetTypeName() { return "COLLECTION_ALLIANCE_CITIES"; }

// Linux XP2 RVA 0x23992a0
void AllianceCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23992b0
bool AllianceCities::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (owner) {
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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>> autoregAllianceCities;

} // namespace

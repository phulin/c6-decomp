#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerCities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239eaf0
// Linux XP2 RVA 0x239eb60
PlayerCities::~PlayerCities() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239eb80
const char* PlayerCities::GetTypeName() { return "COLLECTION_PLAYER_CITIES"; }

// Linux XP2 RVA 0x239eb90
void PlayerCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239eba0
bool PlayerCities::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (owner) {
        const auto* player = owner->GetPlayer();
        if (player) {
            const auto& roster = player->GetCities();
            for (auto it = roster.Begin(); it != roster.End(); ++it) {
                const auto& city = *it;
                if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x239ece0
bool PlayerCities::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    const auto added =
        // Linux XP2 RVA 0x240d970
        [this, id](GameCore::City::Instance* city, bool) {
            if (city->GetOwner() == id && !city->IsDelayedDeath())
                SimpleCollection::AddItem(MakeObject(city));
        };
    const auto removed =
        // Linux XP2 RVA 0x240dab0
        [this, id](GameCore::City::Instance* city) {
            if (city->GetOwner() == id)
                SimpleCollection::RemoveItem(MakeObject(city));
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(added);
    m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(removed);
    return true;
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>> autoregPlayerCities;

} // namespace

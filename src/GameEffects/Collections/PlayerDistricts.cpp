#include "GameEffects/Collections/PlayerDistricts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerDistricts.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239f4d0
void PlayerDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239f4c0
const char* PlayerDistricts::GetTypeName() { return "COLLECTION_PLAYER_DISTRICTS"; }

// Linux XP2 RVA 0x239f430
// Linux XP2 RVA 0x239f4a0
PlayerDistricts::~PlayerDistricts() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239f4e0
bool PlayerDistricts::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return true;
    const auto* player = owner->GetPlayer();
    if (!player) return true;
    const auto& roster = player->GetDistricts();
    for (auto it = roster.Begin(); it != roster.End(); ++it) {
        const auto& district = *it;
        if (district.IsComplete() && !district.IsMarkedForDelete()) items.push_back(MakeObject(&district));
    }
    return true;
}

// Linux XP2 RVA 0x239f610
bool PlayerDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240e300
        [this, id](GameCore::District::Instance* district, bool) {
            if (district->GetOwner() == id && district->IsComplete() && !district->IsMarkedForDelete())
                SimpleCollection::AddItem(MakeObject(district));
        });
    m_OnDistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240e450
        [this, id](GameCore::District::Instance* district) {
            if (district->GetOwner() == id)
                SimpleCollection::RemoveItem(MakeObject(district));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>> autoregPlayerDistricts;
}

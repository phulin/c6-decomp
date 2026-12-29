#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>> autoregPlayerDistricts;
}

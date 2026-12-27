#include "GameEffects/Collections/PlayerTrainedUnits.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerTrainedUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fae0
bool PlayerTrainedUnits::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239fad0
void PlayerTrainedUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239fac0
const char* PlayerTrainedUnits::GetTypeName() { return "COLLECTION_PLAYER_TRAINED_UNITS"; }

// Linux XP2 RVA 0x239fa40
// Linux XP2 RVA 0x239faa0
PlayerTrainedUnits::~PlayerTrainedUnits() {
    m_OnUnitInitializedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239faf0
bool PlayerTrainedUnits::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239fb00
bool PlayerTrainedUnits::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitInitializedEventHandle = signals.OnUnitInitialized.Subscribe(
        // Linux XP2 RVA 0x240e6c0
        [id, this](const GameCore::Unit::Instance* unit, const GameCore::City::Instance* city) {
            if (city && id == city->GetOwner()) SimpleCollection::AddItem(MakeObject(unit));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerTrainedUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>> autoregPlayerTrainedUnits;
}

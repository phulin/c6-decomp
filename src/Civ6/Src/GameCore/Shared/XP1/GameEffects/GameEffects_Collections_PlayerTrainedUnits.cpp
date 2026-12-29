#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerTrainedUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>> autoregPlayerTrainedUnits;
}

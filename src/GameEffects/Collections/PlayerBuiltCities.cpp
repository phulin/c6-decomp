#include "GameEffects/Collections/PlayerBuiltCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerBuiltCities.cpp.h"
#include <functional>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e570
bool PlayerBuiltCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239e560
void PlayerBuiltCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239e550
const char* PlayerBuiltCities::GetTypeName() { return "COLLECTION_PLAYER_BUILT_CITIES"; }

// Linux XP2 RVA 0x239e4d0
// Linux XP2 RVA 0x239e530
PlayerBuiltCities::~PlayerBuiltCities() {
    m_OnCityCreatedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239e580
bool PlayerBuiltCities::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239e590
bool PlayerBuiltCities::OnInitialize(const CollectionParameters& parameters) {
    if (auto* owner = GetOwner()->QueryInterface<IPlayerInterface>())
        m_OwningPlayer = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityCreatedEventHandle = signals.OnCityBuilt.Subscribe(
        std::bind(&PlayerBuiltCities::OnCityCreated, this, std::placeholders::_1, std::placeholders::_2));
    return true;
}

// Linux XP2 RVA 0x239e670
void PlayerBuiltCities::OnCityCreated(GameCore::City::Instance* builtCity, bool bCopiedCity) {
    if (builtCity->GetOwner() == m_OwningPlayer && !bCopiedCity) SimpleCollection::AddItem(MakeObject(builtCity));
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerBuiltCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>> autoregPlayerBuiltCities;
}

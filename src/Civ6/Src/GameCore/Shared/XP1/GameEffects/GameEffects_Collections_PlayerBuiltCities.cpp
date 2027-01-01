#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerBuiltCities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <functional>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e4d0
// Linux XP2 RVA 0x239e530
PlayerBuiltCities::~PlayerBuiltCities() {
    m_OnCityCreatedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239e550
const char* PlayerBuiltCities::GetTypeName() { return "COLLECTION_PLAYER_BUILT_CITIES"; }

// Linux XP2 RVA 0x239e560
void PlayerBuiltCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239e570
bool PlayerBuiltCities::IsStreamingCollection() const {
    return true;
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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>> autoregPlayerBuiltCities;

} // namespace

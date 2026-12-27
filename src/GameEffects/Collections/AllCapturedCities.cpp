#include "GameEffects/Collections/AllCapturedCities.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllCapturedCities.cpp.h"
#include <functional>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e600
bool AllCapturedCities::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x233e5e0
const char* AllCapturedCities::GetTypeName() { return "COLLECTION_ALL_CAPTURED_CITIES"; }

// Linux XP2 RVA 0x233e5f0
void AllCapturedCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233e560
// Linux XP2 RVA 0x233e5c0
AllCapturedCities::~AllCapturedCities() {
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233e610
bool AllCapturedCities::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x233e620
bool AllCapturedCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConqueredEventHandle = signals.OnCityConquered.Subscribe(
        std::bind(&AllCapturedCities::OnCityConquered, this, std::placeholders::_1, std::placeholders::_2));
    return true;
}

// Linux XP2 RVA 0x233e6e0
void AllCapturedCities::OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance* pCity) {
    SimpleCollection::AddItem(MakeObject(pCity));
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllCapturedCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>> autoregAllCapturedCities;
}

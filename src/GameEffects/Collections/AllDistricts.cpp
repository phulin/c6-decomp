#include "GameEffects/Collections/AllDistricts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllDistricts.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2398f40
void AllDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2398f30
const char* AllDistricts::GetTypeName() { return "COLLECTION_ALL_DISTRICTS"; }

// Linux XP2 RVA 0x2398ea0
// Linux XP2 RVA 0x2398f10
AllDistricts::~AllDistricts() {
    m_OnDistrictConstructed.Unsubscribe();
    m_OnDistrictDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x2398f50
bool AllDistricts::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* player : players) {
        const auto& roster = player->GetDistricts();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& district = *it;
            if (district.IsComplete() && !district.IsMarkedForDelete()) items.push_back(MakeObject(&district));
        }
    }
    return true;
}

// Linux XP2 RVA 0x23990c0
bool AllDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructed = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240adc0
        [this](GameCore::District::Instance* district, bool) {
            if (district->IsComplete() && !district->IsMarkedForDelete())
                SimpleCollection::AddItem(MakeObject(district));
        });
    m_OnDistrictDestroyed = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240af00
        [this](GameCore::District::Instance* district) {
            SimpleCollection::RemoveItem(MakeObject(district));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>> autoregAllDistricts;
}

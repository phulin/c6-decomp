#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>> autoregAllDistricts;
}

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllianceDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/AllianceDistricts.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2399ac0
void AllianceDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2399ab0
const char* AllianceDistricts::GetTypeName() { return "COLLECTION_ALLIANCE_DISTRICTS"; }

// Linux XP2 RVA 0x2399a20
// Linux XP2 RVA 0x2399a90
AllianceDistricts::~AllianceDistricts() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2399ad0
bool AllianceDistricts::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    auto& players = GameCore::Player::Manager::GetInstance();
    if (!owner) return true;
    const auto alliance = owner->GetAlliance();
    auto* first = players.EditValidPlayer(std::get<0>(alliance));
    auto* second = players.EditValidPlayer(std::get<1>(alliance));
    {
        const auto& roster = first->GetDistricts();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& district = *it;
            if (district.IsComplete() && !district.IsMarkedForDelete()) items.push_back(MakeObject(&district));
        }
    }
    {
        const auto& roster = second->GetDistricts();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& district = *it;
            if (district.IsComplete() && !district.IsMarkedForDelete()) items.push_back(MakeObject(&district));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2399d10
bool AllianceDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240b300
        [this](GameCore::District::Instance* district, bool) {
            OnDistrictBuiltOrDestroyed(district);
        });
    m_OnDistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240b3e0
        [this](GameCore::District::Instance* district) {
            OnDistrictBuiltOrDestroyed(district);
        });
    return true;
}

// Linux XP2 RVA 0x2399e50
void AllianceDistricts::OnDistrictBuiltOrDestroyed(GameCore::District::Instance* district) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (district->GetOwner() == std::get<0>(alliance) || district->GetOwner() == std::get<1>(alliance))
        Invalidate();
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>> autoregAllianceDistricts;
}

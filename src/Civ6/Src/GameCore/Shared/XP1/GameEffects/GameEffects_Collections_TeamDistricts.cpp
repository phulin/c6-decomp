#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_TeamDistricts.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <cstddef>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23a0230
// Linux XP2 RVA 0x23a02a0
TeamDistricts::~TeamDistricts() {
    m_OnDistrictConstructed.Unsubscribe();
    m_OnDistrictDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x23a02c0
const char* TeamDistricts::GetTypeName() { return "COLLECTION_TEAM_DISTRICTS"; }

// Linux XP2 RVA 0x23a02d0
void TeamDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23a02e0
bool TeamDistricts::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (owner) {
        const auto team = owner->GetTeam();
        std::size_t count = 0;
        for (const auto* player : players) {
            if (!player->IsAlive() || player->GetTeam() != team) continue;
            count += player->GetDistricts().GetCount();
        }
        items.reserve(count);
        for (const auto* player : players) {
            if (!player->IsAlive() || player->GetTeam() != team) continue;
            player->GetUnits();
            const auto& roster = player->GetDistricts();
            for (auto it = roster.Begin(); it != roster.End(); ++it) {
                const auto& district = *it;
                if (district.IsComplete() && !district.IsMarkedForDelete()) items.push_back(MakeObject(&district));
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a04f0
bool TeamDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructed = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240e9e0
        [this](GameCore::District::Instance* district, bool) {
            OnDistrictConstructedOrDestroyed();
        });
    m_OnDistrictDestroyed = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240eac0
        [this](GameCore::District::Instance* district) {
            OnDistrictConstructedOrDestroyed();
        });
    return true;
}

// Linux XP2 RVA 0x23a0630
void TeamDistricts::OnDistrictConstructedOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>> autoregTeamDistricts;

} // namespace

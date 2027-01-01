#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_TeamCities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fe30
// Linux XP2 RVA 0x239fea0
TeamCities::~TeamCities() {
    m_OnCityBuilt.Unsubscribe();
    m_OnCityDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x239fec0
const char* TeamCities::GetTypeName() { return "COLLECTION_TEAM_CITIES"; }

// Linux XP2 RVA 0x239fed0
void TeamCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239fee0
bool TeamCities::GetItems(ModifierObjectReferenceList& items) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetAlive();
    auto* owner = GetOwner()->QueryInterface<ITeamInterface>();
    if (owner) {
        const auto team = owner->GetTeam();
        std::size_t count = 0;
        for (const auto* player : players) {
            if (!player->IsAlive() || player->GetTeam() != team) continue;
            count += player->GetCities().GetCount();
        }
        items.reserve(count);
        for (const auto* player : players) {
            if (!player->IsAlive() || player->GetTeam() != team) continue;
            const auto& roster = player->GetCities();
            for (auto it = roster.Begin(); it != roster.End(); ++it) {
                const auto& city = *it;
                if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a00e0
bool TeamCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuilt = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240e800
        [this](GameCore::City::Instance* city, bool) {
            if (!city->IsTransferring()) OnCityBuiltOrDestroyed();
        });
    m_OnCityDestroyed = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240e8f0
        [this](GameCore::City::Instance* city) {
            if (!city->IsTransferring()) OnCityBuiltOrDestroyed();
        });
    return true;
}

// Linux XP2 RVA 0x23a0220
void TeamCities::OnCityBuiltOrDestroyed() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>> autoregTeamCities;

} // namespace

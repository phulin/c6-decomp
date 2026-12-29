#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerCityStateUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/PlayerCityStateUnits.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239ef60
void PlayerCityStateUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239ef50
const char* PlayerCityStateUnits::GetTypeName() { return "COLLECTION_PLAYER_CITY_STATE_UNITS"; }

// Linux XP2 RVA 0x239ee40
// Linux XP2 RVA 0x239ef30
PlayerCityStateUnits::~PlayerCityStateUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
    m_OnInfluenceTokenEventHandle.Unsubscribe();
    m_OnPlayerMurderedEventHandle.Unsubscribe();
    m_OnPlayerRevivedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239ef70
bool PlayerCityStateUnits::GetItems(ModifierObjectReferenceList& items) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    const auto& minors = GameCore::Player::Manager::GetInstance().GetAliveMinors();
    if (!owner) return true;
    const auto end = minors.end();
    auto player = minors.begin();
    for (; player != end; ++player) {
        if (owner->GetPlayer()->GetID() != (*player)->GetInfluence().GetSuzerain()) continue;
        const auto& roster = (*player)->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (unit.IsDelayedDeath()) continue;
            items.emplace_back(MakeObject(&unit));
        }
    }
    return true;
}

// Linux XP2 RVA 0x239f120
bool PlayerCityStateUnits::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x240dbe0
        [this, id](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            if (static_cast<const GameCore::Player::Manager&>(GameCore::Player::Manager::GetInstance())
                    .GetPlayer(unit->GetOwner()).GetInfluence().GetSuzerain() == id)
                SimpleCollection::AddItem(MakeObject(unit));
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x240dd40
        [this, id](GameCore::Unit::Instance* unit) {
            if (static_cast<const GameCore::Player::Manager&>(GameCore::Player::Manager::GetInstance())
                    .GetPlayer(unit->GetOwner()).GetInfluence().GetSuzerain() == id)
                SimpleCollection::RemoveItem(MakeObject(unit));
        });
    m_OnInfluenceTokenEventHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x240dea0
        [this, id](const GameCore::Player::Instance*, const GameCore::Player::Instance* minor, int,
                   GameCore::PlayerTypes previous, bool) {
            const auto current = minor->GetInfluence().GetSuzerain();
            if (current == previous) return;
            if (previous == id) {
                const auto& units = minor->GetUnits();
                for (auto it = units.Begin(); it != units.End(); ++it) {
                    const auto& unit = *it;
                    if (!unit.IsDelayedDeath()) SimpleCollection::RemoveItem(MakeObject(&unit));
                }
                return;
            }
            if (current != id) return;
            const auto& units = minor->GetUnits();
            for (auto it = units.Begin(); it != units.End(); ++it) {
                const auto& unit = *it;
                if (!unit.IsDelayedDeath()) SimpleCollection::AddItem(MakeObject(&unit));
            }
        });
    // Linux XP2 RVA 0x240e140
    auto changed = [this](const GameCore::Player::Instance* player) {
        if (player->IsMinor()) Invalidate();
    };
    m_OnPlayerMurderedEventHandle = signals.OnPlayerDestroyed.Subscribe(changed);
    m_OnPlayerRevivedEventHandle = signals.OnPlayerRevived.Subscribe(changed);
    return true;
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>> autoregPlayerCityStateUnits;
}

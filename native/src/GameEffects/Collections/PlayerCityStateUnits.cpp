#include "GameEffects/Collections/PlayerCityStateUnits.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"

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
    const auto& minors = GameCore::Player::Manager::GetInstance().GetAliveMinors();
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return true;
    const auto* suzerain = owner->GetPlayer();
    if (!suzerain) return true;
    for (const auto* player : minors) {
        if (player->GetInfluence().GetSuzerain() != suzerain->GetID()) continue;
        const auto& roster = player->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (!unit.IsDelayedDeath()) items.push_back(MakeObject(&unit));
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
            if (GameCore::Player::Manager::GetInstance().GetPlayer(unit->GetOwner()).GetInfluence().GetSuzerain() == id)
                AddItem(MakeObject(unit));
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x240dd40
        [this, id](GameCore::Unit::Instance* unit) {
            if (GameCore::Player::Manager::GetInstance().GetPlayer(unit->GetOwner()).GetInfluence().GetSuzerain() == id)
                RemoveItem(MakeObject(unit));
        });
    m_OnInfluenceTokenEventHandle = signals.OnPlayerGaveInfluenceToken.Subscribe(
        // Linux XP2 RVA 0x240dea0
        [this, id](const GameCore::Player::Instance*, const GameCore::Player::Instance* minor, int,
                   GameCore::PlayerTypes previous, bool) {
            const auto current = minor->GetInfluence().GetSuzerain();
            if (current == previous || (previous != id && current != id)) return;
            const auto& units = minor->GetUnits();
            for (auto it = units.Begin(); it != units.End(); ++it) {
                const auto& unit = *it;
                if (unit.IsDelayedDeath()) continue;
                if (previous == id) RemoveItem(MakeObject(&unit));
                else AddItem(MakeObject(&unit));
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

#include "GameEffects/Collections/EmergencyUnits.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239dae0
void EmergencyUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239dad0
const char* EmergencyUnits::GetTypeName() { return "COLLECTION_EMERGENCY_UNITS"; }

// Linux XP2 RVA 0x239da40
// Linux XP2 RVA 0x239dab0
EmergencyUnits::~EmergencyUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239daf0
bool EmergencyUnits::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return true;
    auto* emergency = manager.EditEmergency(owner->GetEmergency());
    if (!emergency) return true;
    auto* target = players.EditValidPlayer(emergency->GetTarget());
    unsigned count = 0;
    auto countUnits = [&](const GameCore::Player::Instance* player) {
        if (player && player->IsAlive()) count += player->GetUnits().GetCount();
    };
    countUnits(target);
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        countUnits(players.EditValidPlayer(*it));
    items.reserve(count);
    auto append = [&](const GameCore::Player::Instance* player) {
        if (!player || !player->IsAlive()) return;
        const auto& roster = player->GetUnits();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& unit = *it;
            if (!unit.IsDelayedDeath()) items.push_back(MakeObject(&unit));
        }
    };
    append(target);
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        append(players.EditValidPlayer(*it));
    return true;
}

// Linux XP2 RVA 0x239de50
bool EmergencyUnits::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x240d4c0
        [this](GameCore::Unit::Instance* unit, const GameCore::City::Instance*) {
            OnUnitCreated(unit);
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x240d5a0
        [this](GameCore::Unit::Instance* unit) {
            OnUnitDestroyed(unit);
        });
    return true;
}

// Linux XP2 RVA 0x239df90
void EmergencyUnits::OnUnitCreated(GameCore::Unit::Instance* pUnit) {
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    auto* emergency = GameCore::Emergency::Manager::Edit().EditEmergency(owner->GetEmergency());
    if (emergency->ContainsPlayerID(pUnit->GetOwner())) AddItem(MakeObject(pUnit));
}

// Linux XP2 RVA 0x239e030
void EmergencyUnits::OnUnitDestroyed(GameCore::Unit::Instance* pUnit) {
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    auto* emergency = GameCore::Emergency::Manager::Edit().EditEmergency(owner->GetEmergency());
    if (emergency->ContainsPlayerID(pUnit->GetOwner())) RemoveItem(MakeObject(pUnit));
}

} // namespace GameEffects::Collections

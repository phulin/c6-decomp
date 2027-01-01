#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_EmergencyUnits.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239da40
// Linux XP2 RVA 0x239dab0
EmergencyUnits::~EmergencyUnits() {
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239dad0
const char* EmergencyUnits::GetTypeName() { return "COLLECTION_EMERGENCY_UNITS"; }

// Linux XP2 RVA 0x239dae0
void EmergencyUnits::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239daf0
bool EmergencyUnits::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (owner) {
        const auto emergencyID = owner->GetEmergency();
        auto* emergency = manager.EditEmergency(emergencyID);
        if (emergency) {
            int count = 0;
            auto* target = players.EditValidPlayer(emergency->GetTarget());
            if (target && target->IsAlive()) count = target->GetUnits().GetCount();
            for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
                auto* player = players.EditValidPlayer(*it);
                if (player && player->IsAlive()) count += player->GetUnits().GetCount();
            }
            items.reserve(count);
            if (target && target->IsAlive()) {
                const auto& roster = target->GetUnits();
                for (auto it = roster.Begin(); it != roster.End(); ++it) {
                    const auto* unit = &*it;
                    if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
                }
            }
            for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
                auto* player = players.EditValidPlayer(*it);
                if (!player || !player->IsAlive()) continue;
                const auto& roster = player->GetUnits();
                for (auto unitIt = roster.Begin(); unitIt != roster.End(); ++unitIt) {
                    const auto* unit = &*unitIt;
                    if (unit && !unit->IsDelayedDeath()) items.emplace_back(MakeObject(unit));
                }
            }
        }
    }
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
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto reference = owner->GetEmergency();
    auto* emergency = manager.EditEmergency(reference);
    if (emergency->ContainsPlayerID(pUnit->GetOwner())) SimpleCollection::AddItem(MakeObject(pUnit));
}

// Linux XP2 RVA 0x239e030
void EmergencyUnits::OnUnitDestroyed(GameCore::Unit::Instance* pUnit) {
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto reference = owner->GetEmergency();
    auto* emergency = manager.EditEmergency(reference);
    if (emergency->ContainsPlayerID(pUnit->GetOwner())) SimpleCollection::RemoveItem(MakeObject(pUnit));
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>> autoregEmergencyUnits;

} // namespace

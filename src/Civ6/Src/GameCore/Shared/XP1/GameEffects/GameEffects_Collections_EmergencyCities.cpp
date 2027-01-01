#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_EmergencyCities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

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

// Linux XP2 RVA 0x239bc40
// Linux XP2 RVA 0x239bcb0
EmergencyCities::~EmergencyCities() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239bcd0
const char* EmergencyCities::GetTypeName() { return "COLLECTION_EMERGENCY_CITIES"; }

// Linux XP2 RVA 0x239bce0
void EmergencyCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239bcf0
bool EmergencyCities::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (owner) {
        const auto emergencyID = owner->GetEmergency();
        auto* emergency = manager.EditEmergency(emergencyID);
        if (emergency) {
            if (emergency->GetTarget() != GameCore::PlayerTypes::NO_PLAYER) {
                auto* player = players.EditValidPlayer(emergency->GetTarget());
                if (player) {
                    const auto& roster = player->GetCities();
                    for (auto it = roster.Begin(); it != roster.End(); ++it) {
                        const auto& city = *it;
                        if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
                    }
                }
            }
            for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
                auto* player = players.EditValidPlayer(*it);
                if (!player) continue;
                const auto& roster = player->GetCities();
                for (auto cityIt = roster.Begin(); cityIt != roster.End(); ++cityIt) {
                    const auto& city = *cityIt;
                    if (!city.IsDelayedDeath()) items.emplace_back(MakeObject(&city));
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x239bfb0
bool EmergencyCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityBuiltEventHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x240c670
        [this](GameCore::City::Instance* city, bool) {
            if (!city->IsTransferring()) OnCityBuilt(city);
        });
    m_OnCityDestroyedEventHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x240c770
        [this](GameCore::City::Instance* city) {
            if (!city->IsTransferring()) OnCityDestroyed(city);
        });
    return true;
}

// Linux XP2 RVA 0x239c0f0
void EmergencyCities::OnCityBuilt(GameCore::City::Instance* city) {
    if (city && !city->IsDelayedDeath() && ObjectRelevant(city))
        SimpleCollection::AddItem(MakeObject(city));
}

// Linux XP2 RVA 0x239c1d0
void EmergencyCities::OnCityDestroyed(GameCore::City::Instance* city) {
    if (city && ObjectRelevant(city)) SimpleCollection::RemoveItem(MakeObject(city));
}

// Linux XP2 RVA 0x239c160
bool EmergencyCities::ObjectRelevant(GameCore::City::Instance* city) {
    if (city) {
        const auto& manager = GameCore::Emergency::Manager::Get();
        auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
        if (owner) {
            const auto id = owner->GetEmergency();
            const auto* emergency = manager.GetEmergency(id);
            if (emergency && emergency->ContainsPlayerID(city->GetOwner())) return true;
        }
    }
    return false;
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>> autoregEmergencyCities;

} // namespace

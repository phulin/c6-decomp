#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_EmergencyCapitalCities.h"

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

// Linux XP2 RVA 0x239b890
// Linux XP2 RVA 0x239b900
EmergencyCapitalCities::~EmergencyCapitalCities() {
    m_PlayerCapitalCityChangedEventHandle.Unsubscribe();
    m_PlayerRemovedFromGameEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239b920
const char* EmergencyCapitalCities::GetTypeName() { return "COLLECTION_EMERGENCY_CAPITAL_CITIES"; }

// Linux XP2 RVA 0x239b930
void EmergencyCapitalCities::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239b940
bool EmergencyCapitalCities::GetItems(ModifierObjectReferenceList& items) {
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
                    const auto* city = player->GetCities().GetCapitalCity();
                    if (city) items.emplace_back(MakeObject(city));
                }
            }
            for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
                auto* player = players.EditValidPlayer(*it);
                if (!player) continue;
                const auto* city = player->GetCities().GetCapitalCity();
                if (city) items.emplace_back(MakeObject(city));
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x239bae0
bool EmergencyCapitalCities::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_PlayerCapitalCityChangedEventHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x240c4b0
        [this](const GameCore::City::Instance*) {
            OnPlayerCapitalCityChanged();
        });
    m_PlayerRemovedFromGameEventHandle = signals.OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x240c590
        [this](GameCore::Player::Instance*) {
            OnPlayerRemovedFromGame();
        });
    return true;
}

// Linux XP2 RVA 0x239bc20
void EmergencyCapitalCities::OnPlayerCapitalCityChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x239bc30
void EmergencyCapitalCities::OnPlayerRemovedFromGame() {
    Invalidate();
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>> autoregEmergencyCapitalCities;

} // namespace

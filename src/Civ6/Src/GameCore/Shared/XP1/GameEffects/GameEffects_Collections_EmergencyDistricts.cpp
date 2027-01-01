#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_EmergencyDistricts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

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

// Linux XP2 RVA 0x239c5b0
// Linux XP2 RVA 0x239c620
EmergencyDistricts::~EmergencyDistricts() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239c640
const char* EmergencyDistricts::GetTypeName() { return "COLLECTION_EMERGENCY_DISTRICTS"; }

// Linux XP2 RVA 0x239c650
void EmergencyDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239c660
bool EmergencyDistricts::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (owner) {
        const auto emergencyID = owner->GetEmergency();
        auto* emergency = manager.EditEmergency(emergencyID);
        if (emergency) {
            if (emergency->GetTarget() != GameCore::PlayerTypes::NO_PLAYER) {
                const auto* player = players.EditValidPlayer(emergency->GetTarget());
                if (player) {
                    const auto& districts = player->GetDistricts();
                    for (auto it = districts.Begin(); it != districts.End(); ++it) {
                        const auto& district = *it;
                        if (!district.IsMarkedForDelete() && district.IsComplete())
                            items.emplace_back(MakeObject(&district));
                    }
                }
            }
            for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
                const auto* player = players.EditValidPlayer(*it);
                if (!player) continue;
                const auto& districts = player->GetDistricts();
                for (auto districtIt = districts.Begin(); districtIt != districts.End(); ++districtIt) {
                    const auto& district = *districtIt;
                    if (!district.IsMarkedForDelete() && district.IsComplete())
                        items.emplace_back(MakeObject(&district));
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x239c920
bool EmergencyDistricts::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240c950
        [this](GameCore::District::Instance* district, bool) {
            OnDistrictBuilt(district);
        });
    m_OnDistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240ca30
        [this](GameCore::District::Instance* district) {
            OnDistrictDestroyed(district);
        });
    return true;
}

// Linux XP2 RVA 0x239ca60
void EmergencyDistricts::OnDistrictBuilt(GameCore::District::Instance* city) {
    if (city && !city->IsMarkedForDelete() && city->IsComplete() && ObjectRelevant(city))
        SimpleCollection::AddItem(MakeObject(city));
}

// Linux XP2 RVA 0x239cb50
void EmergencyDistricts::OnDistrictDestroyed(GameCore::District::Instance* city) {
    if (city && ObjectRelevant(city)) SimpleCollection::RemoveItem(MakeObject(city));
}

// Linux XP2 RVA 0x239cae0
bool EmergencyDistricts::ObjectRelevant(GameCore::District::Instance* city) {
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

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>> autoregEmergencyDistricts;

} // namespace

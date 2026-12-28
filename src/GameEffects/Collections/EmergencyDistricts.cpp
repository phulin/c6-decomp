#include "GameEffects/Collections/EmergencyDistricts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/EmergencyDistricts.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239c650
void EmergencyDistricts::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239c640
const char* EmergencyDistricts::GetTypeName() { return "COLLECTION_EMERGENCY_DISTRICTS"; }

// Linux XP2 RVA 0x239c5b0
// Linux XP2 RVA 0x239c620
EmergencyDistricts::~EmergencyDistricts() {
    m_OnDistrictBuiltEventHandle.Unsubscribe();
    m_OnDistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239c660
bool EmergencyDistricts::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return true;
    auto* emergency = manager.EditEmergency(owner->GetEmergency());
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
        return true;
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

// Linux XP2 RVA 0x239cae0
bool EmergencyDistricts::ObjectRelevant(GameCore::District::Instance* city) {
    if (city) {
        const auto& manager = GameCore::Emergency::Manager::Get();
        auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
        if (!owner) return false;
        const auto* emergency = manager.GetEmergency(owner->GetEmergency());
        if (emergency && emergency->ContainsPlayerID(city->GetOwner())) return true;
        return false;
    }
    return false;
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

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/EmergencyDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>> autoregEmergencyDistricts;
}

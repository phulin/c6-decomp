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
    if (!emergency) return true;
    auto append = [&](const GameCore::Player::Instance* player) {
        if (!player) return;
        const auto& roster = player->GetDistricts();
        for (auto it = roster.Begin(); it != roster.End(); ++it) {
            const auto& district = *it;
            if (!district.IsMarkedForDelete() && district.IsComplete()) items.push_back(MakeObject(&district));
        }
    };
    if (emergency->GetTarget() != GameCore::PlayerTypes::NO_PLAYER)
        append(players.EditValidPlayer(emergency->GetTarget()));
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        append(players.EditValidPlayer(*it));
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
    if (!city) return false;
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return false;
    const auto* emergency = manager.GetEmergency(owner->GetEmergency());
    return emergency && emergency->ContainsPlayerID(city->GetOwner());
}

// Linux XP2 RVA 0x239ca60
void EmergencyDistricts::OnDistrictBuilt(GameCore::District::Instance* city) {
    if (city && !city->IsMarkedForDelete() && city->IsComplete() && ObjectRelevant(city))
        AddItem(MakeObject(city));
}

// Linux XP2 RVA 0x239cb50
void EmergencyDistricts::OnDistrictDestroyed(GameCore::District::Instance* city) {
    if (city && ObjectRelevant(city)) RemoveItem(MakeObject(city));
}

} // namespace GameEffects::Collections

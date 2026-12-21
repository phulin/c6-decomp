#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "FAutoArchiveHeader.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Manager.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28bc600
FAutoArchive * Manager::CreateDistrict(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = districts.CreateAt(id.GetID());
    if (!district) return nullptr;
    district->GetAutoArchive().load(archiveData);
    district->RestoreVisualState();
    return &district->GetAutoArchive();
}

// Linux XP2 RVA 0x28bc690
bool Manager::DestroyDistrict(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& districts = Context::Globals::EditPlayer(id.GetPlayer()).EditDistricts();
    auto* district = CManager::EditDistrict(id);
    if (!district) return false;
    districts.Destroy(district);
    return true;
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28ba220
uint Manager::GetNumOriginalAICities(bool neverHuman) {
    const auto& config = Configuration::Game::GetInstance();
    uint count = 0;
    for (const auto* player : Player::Manager::GetInstance().GetAlive()) {
        const auto& cities = player->GetCities().GetList();
        for (auto city = cities.begin(); city != cities.end(); ++city) {
            if (city->IsDelayedDeath()) continue;
            const auto original = city->GetOriginalOwner();
            if (original == PlayerTypes::NO_PLAYER) continue;
            const auto& owner = Context::Globals::GetPlayer(original);
            if (!owner.IsAI() || !owner.IsMajor()) continue;
            if (neverHuman) {
                const auto* name = config.GetPlayerConfiguration(uint(original)).GetNickName();
                if (name && *name) continue;
            }
            ++count;
        }
    }
    return count;
}

} // namespace GameCore::City

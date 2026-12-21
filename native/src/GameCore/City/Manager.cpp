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

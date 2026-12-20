#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Manager.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/DistrictStream.hpp"
#include "Serialization/PlayerCitiesStream.hpp"

namespace GameCore::City {
namespace {
GameCore::Player::ComponentID component(const ::FAutoArchiveHeader& header) {
    const auto bits = header.GetID();
    return {bits};
}
} // namespace

// Linux XP2 RVA 0x28ba220
unsigned int Manager::GetNumOriginalAICities(bool neverHuman) {
    const auto* active = Context::Globals::GetGame();
    const auto* components = active ? active->components : nullptr;
    auto* context = Context::Globals::GetContext();
    const auto* game = components && components->state ? &components->state->game :
                       context ? &context->GetStream().game : nullptr;
    if (!game) throw std::logic_error("city count requires a player context");

    unsigned int total = 0;
    for (const auto owner : game->GetAlive()) {
        const auto* cities = Context::Globals::GetPlayer(PlayerTypes(owner)).GetCities();
        if (!cities) continue;
        for (const auto& [key, city] : cities->GetList()) {
            if (city.IsDelayedDeath()) continue;
            const auto original = Simulation::CityTransfer::GetOriginalOwner(city);
            if (original == -1) continue;
            const auto& player = Context::Globals::GetPlayer(PlayerTypes(original));
            if (!player.IsAI(game->config) || player.GetLevel(game->config) != Simulation::Initialization::major)
                continue;
            if (neverHuman) {
                const auto name = game->config.GetPlayerConfiguration(original).GetNickName();
                if (!name.empty() && name.front()) continue;
            }
            ++total;
        }
    }
    return total;
}

// Linux XP2 RVA 0x28bc470
::FAutoArchive* Manager::CreateCity(const ::Simulation::PlayerCitiesStream& stream, const ::FAutoArchiveHeader& header, std::istream& data) {
    const auto key = component(header);
    if (!key.IsValid() || int(key.GetPlayer()) != stream.overrides.owner) return nullptr;
    auto* city = stream.LoadArchive(key.GetID(), data);
    if (!city) return nullptr;
    city->PostAutoArchiveCreate();
    return &city->GetAutoArchive();
}

// Linux XP2 RVA 0x28bc500
bool Manager::DestroyCity(::Simulation::CityTransfer::World& world, const ::FAutoArchiveHeader& header) {
    const auto key = component(header);
    if (!key.IsValid()) return false;
    const auto player = world.cities.players.find(int(key.GetOwner()));
    if (player == world.cities.players.end()) return false;
    // CManager::EditCity delegates to Cities::Find, which masks the generation.
    auto* city = player->second.cities.Slots().Find(key.GetID());
    if (!city) return false;
    world.Destroy(city, true);
    return true;
}

// Linux XP2 RVA 0x28bc600
::FAutoArchive * Manager::CreateDistrict(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    const auto key = component(archiveHeader);
    if (!key.IsValid()) return nullptr;
    auto* districts = Context::Globals::EditPlayer(PlayerTypes(key.GetPlayer())).EditDistricts();
    if (!districts || !districts->sites) throw std::logic_error("district archive requires placement storage");
    return Simulation::Initialization::DistrictStream::LoadArchive(*districts, key, archiveData);
}

// Linux XP2 RVA 0x28bc690
bool Manager::DestroyDistrict(::FAutoArchiveHeader & destroyArchive) {
    const auto key = component(destroyArchive);
    if (!key.IsValid()) return false;
    auto* districts = Context::Globals::EditPlayer(PlayerTypes(key.GetPlayer())).EditDistricts();
    if (!districts || !districts->sites) throw std::logic_error("district archive requires placement storage");
    auto* work = districts->sites->EditDistrict(key);
    if (!work) return false;
    Simulation::Initialization::DistrictStream::DestroyArchive(*districts, *work);
    return true;
}

} // namespace GameCore::City

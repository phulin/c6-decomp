#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/City.hpp"
#include "GameCore/Exports/CityBuildQueue.hpp"
#include "GameCore/Exports/CityBuildings.hpp"
#include "GameCore/Exports/CityCitizens.hpp"
#include "GameCore/Exports/CityCulture.hpp"
#include "GameCore/Exports/CityDistricts.hpp"
#include "GameCore/Exports/CityGold.hpp"
#include "GameCore/Exports/CityGrowth.hpp"
#include "GameCore/Exports/CityPower.hpp"
#include "GameCore/Exports/CityReligion.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Exports/District.hpp"
#include "GameCore/Exports/FeatureLayout.hpp"
#include "GameCore/Exports/GameAsynch.hpp"
#include "GameCore/Exports/GameCapabilities.hpp"
#include "GameCore/Exports/GameGreatPeople.hpp"
#include "GameCore/Exports/GameNationalParks.hpp"
#include "GameCore/Exports/GameReligion.hpp"
#include "GameCore/Exports/GameSummary.hpp"
#include "GameCore/Exports/Map.hpp"
#include "GameCore/Exports/MapCities.hpp"
#include "GameCore/Exports/MapCityPlots.hpp"
#include "GameCore/Exports/MapFeatureManager.hpp"
#include "GameCore/Exports/MapRiverManager.hpp"
#include "GameCore/Exports/MapTerrainManager.hpp"
#include "GameCore/Exports/MapUnits.hpp"
#include "GameCore/Exports/PlayerCities.hpp"
#include "GameCore/Exports/PlayerCulture.hpp"
#include "GameCore/Exports/PlayerDiplomacy.hpp"
#include "GameCore/Exports/PlayerDistricts.hpp"
#include "GameCore/Exports/PlayerGreatPeoplePoints.hpp"
#include "GameCore/Exports/PlayerInfluence.hpp"
#include "GameCore/Exports/PlayerReligion.hpp"
#include "GameCore/Exports/PlayerTechs.hpp"
#include "GameCore/Exports/PlayerTrade.hpp"
#include "GameCore/Exports/PlayerTreasury.hpp"
#include "GameCore/Exports/PlayerUnits.hpp"
#include "GameCore/Exports/PlayerVisibility.hpp"
#include "GameCore/Exports/PlayerVisibilityManager.hpp"
#include "GameCore/Exports/Plot.hpp"
#include "GameCore/Exports/QuestsManager.hpp"
#include "GameCore/Exports/TradeManager.hpp"
#include "GameCore/Exports/Unit.hpp"
#include "GameCore/Exports/UnitExperience.hpp"
#include "GameCore/Exports/UnitGreatPerson.hpp"
#include "GameCore/Exports/UnitRockBand.hpp"
#include "GameCore/Exports/YieldManager.hpp"
#include "GameCore/Interfaces/IDefinitions1.hpp"
#include "GameCore/Interfaces/IDefinitions2.hpp"

#include <array>
#include <bit>
#include <cstring>
#include <stdexcept>

namespace {
using namespace GameCore::Interfaces;
using namespace GameCore::Exports;

void check(bool ok) {
    if (!ok) throw std::runtime_error("export interface lifetime");
}

template<class I>
void identity(std::uint64_t low, std::uint64_t high) {
    const auto id = I::GetInterfaceId();
    check(std::bit_cast<std::array<std::uint64_t, 2>>(id) == std::array{low, high});
}

// Read only the DWARF fields. Padding bytes have no defined contents.
template<class T>
T field(const void* object, std::size_t offset) {
    T result;
    std::memcpy(&result, static_cast<const char*>(object) + offset, sizeof result);
    return result;
}

template<class I, class T, class Second = void>
void counted(T* object) {
    I* first = object;
    auto count = [&] { return field<unsigned>(object, sizeof(T) - 8); };
    check(count() == 1);
    auto invalid = I::GetInterfaceId();
    invalid.data4[7] ^= 1;
    check(!first->QueryInterface(invalid) && count() == 1);
    check(first->QueryInterface(ICvUnknown::GetInterfaceId()) == first && count() == 2);
    check(first->QueryInterface(I::GetInterfaceId()) == first && count() == 3);
    ICvUnknown::operator delete(first);
    ICvUnknown::operator delete(first);
    check(count() == 1);
    if constexpr (!std::is_void_v<Second>) {
        Second* second = object;
        check(reinterpret_cast<char*>(second) - reinterpret_cast<char*>(first) == 8);
        check(first->QueryInterface(Second::GetInterfaceId()) == second && count() == 2);
        check(second->QueryInterface(ICvUnknown::GetInterfaceId()) == first && count() == 3);
        ICvUnknown::operator delete(first);
        ICvUnknown::operator delete(second);
        check(count() == 1);
        ICvUnknown::operator delete(second);
    } else {
        ICvUnknown::operator delete(first);
    }
}

template<class T, class I, class Pointer, class Second = void>
void borrowed(unsigned selected) {
    // No pointee access is allowed, including on final release.
    alignas(64) std::byte token{};
    auto* object = new T(reinterpret_cast<Pointer>(&token));
    constexpr auto start = std::is_void_v<Second> ? 8u : 16u;
    for (unsigned i = 0; start + i * 8 < sizeof(T) - 8; ++i)
        check(field<const void*>(object, start + i * 8) == (i == selected ? &token : nullptr));
    counted<I, T, Second>(object);
}
} // namespace

int main() {
    ICvUnknown::operator delete(nullptr);
    identity<ICvUnknown>(0x4668d960d70014aeULL, 0x9a6bb3c5a98897bdULL);
    identity<ICalendar1>(0x401c954726f489c6ULL, 0x26a1a92f1a3fc1b4ULL);
    identity<ICity1>(0x46b361d43036f817ULL, 0xfe653fef276bd998ULL);
    identity<ICityBuildQueue1>(0x4d8bab5cbc215aaaULL, 0xe52e55ab1d9a23b6ULL);
    identity<ICityBuildings1>(0x41c4ce000dfedb28ULL, 0x0af478d9f81eb892ULL);
    identity<ICityCitizens1>(0x4262ddd9acb292c2ULL, 0x753386de20d3f499ULL);
    identity<ICityCulture1>(0x4ffb3cee2a86b29fULL, 0xf88d8b391459be99ULL);
    identity<ICityDistricts1>(0x4f991e163f3423baULL, 0x04b79c0ecf0754bcULL);
    identity<ICityGold1>(0x4c5420873656e9f4ULL, 0xd8a262ecc03fa098ULL);
    identity<ICityGrowth1>(0x4ffb3cee2a86b29fULL, 0xf88d8b391459be99ULL);
    identity<ICityPower1>(0x4830691233409f3dULL, 0x020c68aae22e599bULL);
    identity<ICityReligion1>(0x4dedc22c9abbb582ULL, 0x7de1be0a3b5516a4ULL);
    identity<IDefinitions1>(0x413726889157dce6ULL, 0xddffacf524c58488ULL);
    identity<IDefinitions2>(0x4b0d4f8653a1c1f0ULL, 0x22f30abaff9dd6a6ULL);
    identity<IDiplomacyManager1>(0x4088f75b702240e9ULL, 0x9edf2d52ce57ef85ULL);
    identity<IDistrict1>(0x450c124866c9939bULL, 0xd41dc5368ae80d9dULL);
    identity<IFeatureLayout1>(0x43e38261373cbe74ULL, 0x609d6938450ca8a3ULL);
    identity<IGameAsynch1>(0x4ec3da08c20575a9ULL, 0xbd34bce26af1b2afULL);
    identity<IGameCapabilities1>(0x4d15fa4acfd08693ULL, 0xe48c18d55a459fb7ULL);
    identity<IGameGreatPeople1>(0x4a8560fbdc0f46fcULL, 0x2805bd0c81b446b3ULL);
    identity<IGameNationalParks1>(0x483c1925a8d6bda7ULL, 0x97758bbd9d321683ULL);
    identity<IGameReligion1>(0x4ee8aa189b74f92fULL, 0x2ed555a44cbe8ea5ULL);
    identity<IGameSummary1>(0x42524805751fa60fULL, 0x4cded62daa629d9fULL);
    identity<IMap1>(0x492b01580391da0dULL, 0x37407f8232e95dbfULL);
    identity<IMapCities1>(0x4c067d1e97063545ULL, 0x66a9da401566d590ULL);
    identity<IMapCityPlots1>(0x4496aa65075ccd12ULL, 0xfd64cf127fca5da6ULL);
    identity<IMapFeatureManager1>(0x4a3b06bd9ac1e6ddULL, 0x73316631e1208cb8ULL);
    identity<IMapRiverManager1>(0x4421c87e45e2721eULL, 0x38c3631bbf881c88ULL);
    identity<IMapTerrainManager1>(0x4cf994a002ab5a84ULL, 0xe4d2a451c6f0c3afULL);
    identity<IMapUnits1>(0x4ba4e150ee392216ULL, 0xe40d687fbaf571bcULL);
    identity<IPlayerCities1>(0x4a29eac0eb356ec3ULL, 0xf0fa4f0fadcff583ULL);
    identity<IPlayerCulture1>(0x405e13a53ace51f4ULL, 0xc362f094e66fa1b5ULL);
    identity<IPlayerDiplomacy1>(0x4a5d5f6e3cb43b23ULL, 0x028153f36f4f0d80ULL);
    identity<IPlayerDiplomacy2>(0x43ff23c0c11f2e25ULL, 0x6ecbfdc027672e99ULL);
    identity<IPlayerDistricts1>(0x4bbac44db62c440bULL, 0x5984cd58df7c22a7ULL);
    identity<IPlayerGreatPeoplePoints1>(0x483c13c082f77eb0ULL, 0x86d77d55337e73b4ULL);
    identity<IPlayerInfluence1>(0x4c74c6b7b12f69f8ULL, 0xd61f83fa5ea0d798ULL);
    identity<IPlayerReligion1>(0x46701f1a286f6972ULL, 0x268956502d3e9ea3ULL);
    identity<IPlayerTechs1>(0x4c0968c7fb402030ULL, 0x9d4cac56b3fae480ULL);
    identity<IPlayerTrade1>(0x4cc7460738523815ULL, 0x4878d3d6e7b828b1ULL);
    identity<IPlayerTreasury1>(0x4853790c2990eabfULL, 0x3bc06901fa5d9695ULL);
    identity<IPlayerUnits1>(0x407eeeceac276894ULL, 0x7b0b4916b67b059fULL);
    identity<IPlayerVisibility1>(0x460763bd846d67d1ULL, 0xbf3ce9c3cf37f6b9ULL);
    identity<IPlayerVisibilityManager1>(0x4c4c80ea1585d10bULL, 0xcf039dc0ef214691ULL);
    identity<IPlot1>(0x4d901fec06d84d33ULL, 0xf8674bbccade518fULL);
    identity<IQuestsManager1>(0x492a730caa3d4999ULL, 0x909db8374fc72099ULL);
    identity<ITradeManager1>(0x41c5a7ea2fc63efdULL, 0xde653e33faebd8a6ULL);
    identity<IUnit1>(0x48f980c62ae7465dULL, 0x9332908543c5c997ULL);
    identity<IUnit2>(0x406b7d08a6101af7ULL, 0x383b73bcc98130bfULL);
    identity<IUnitExperience1>(0x40e7c96c66f4352dULL, 0x6d26bf7431e325adULL);
    identity<IUnitGreatPerson1>(0x4e1c49ff301d4f08ULL, 0xcf6688baf5fd569bULL);
    identity<IUnitRockBand1>(0x464078035ff62397ULL, 0xb1b88047206a42a0ULL);
    identity<IYieldManager1>(0x4218e342fbdad473ULL, 0x5d8a7f24e49eb7b4ULL);

    counted<ICalendar1>(new Calendar);
    borrowed<City, ICity1, GameCore::City::Instance*>(0);
    borrowed<City, ICity1, const GameCore::Cache::City::Instance*>(1);
    borrowed<CityBuildQueue, ICityBuildQueue1, GameCore::City::BuildQueue*>(0);
    borrowed<CityBuildQueue, ICityBuildQueue1, const GameCore::Cache::City::BuildQueue*>(1);
    borrowed<CityBuildings, ICityBuildings1, GameCore::City::Buildings*>(0);
    borrowed<CityBuildings, ICityBuildings1, const GameCore::Cache::City::Buildings*>(1);
    borrowed<CityCitizens, ICityCitizens1, GameCore::City::Citizens*>(0);
    borrowed<CityCitizens, ICityCitizens1, const GameCore::Cache::City::Citizens*>(1);
    borrowed<CityCulture, ICityCulture1, GameCore::City::Culture*>(0);
    borrowed<CityCulture, ICityCulture1, const GameCore::Cache::City::Culture*>(1);
    borrowed<CityDistricts, ICityDistricts1, GameCore::City::Districts*>(0);
    borrowed<CityDistricts, ICityDistricts1, const GameCore::Cache::City::Districts*>(1);
    borrowed<CityGold, ICityGold1, GameCore::City::Gold*>(0);
    borrowed<CityGold, ICityGold1, const GameCore::Cache::City::Gold*>(1);
    borrowed<CityGrowth, ICityGrowth1, GameCore::City::Growth*>(0);
    borrowed<CityGrowth, ICityGrowth1, const GameCore::Cache::City::Growth*>(1);
    borrowed<CityPower, ICityPower1, GameCore::City::Power*>(0);
    borrowed<CityPower, ICityPower1, const GameCore::Cache::City::Power*>(1);
    borrowed<CityReligion, ICityReligion1, GameCore::City::Religion*>(0);
    borrowed<CityReligion, ICityReligion1, const GameCore::Cache::City::Religion*>(1);
    counted<IDiplomacyManager1>(new DiplomacyManager);
    borrowed<District, IDistrict1, GameCore::District::Instance*>(0);
    borrowed<District, IDistrict1, const GameCore::Cache::District::Instance*>(1);
    borrowed<FeatureLayout, IFeatureLayout1, GameCore::Map::FeatureLayout*>(0);
    borrowed<GameAsynch, IGameAsynch1, GameCore::Game::Instance*>(0);
    borrowed<GameAsynch, IGameAsynch1, const GameCore::Cache::Game::Instance*>(1);
    borrowed<GameCapabilities, IGameCapabilities1, const GameCore::Game::Capabilities::Manager*>(0);
    borrowed<GameGreatPeople, IGameGreatPeople1, GameCore::Game::GreatPeople*>(0);
    borrowed<GameNationalParks, IGameNationalParks1, GameCore::Game::NationalParks*>(0);
    borrowed<GameNationalParks, IGameNationalParks1, GameCore::Cache::Game::NationalParks*>(1);
    borrowed<GameReligion, IGameReligion1, GameCore::Game::Religion*>(0);
    borrowed<GameSummary, IGameSummary1, GameCore::GameSummary::Instance*>(0);
    borrowed<Map, IMap1, GameCore::Map::Instance*>(0);
    borrowed<Map, IMap1, const GameCore::Cache::Map::Instance*>(1);
    borrowed<MapCities, IMapCities1, const GameCore::Map::CityContainer*>(0);
    borrowed<MapCities, IMapCities1, const GameCore::Cache::Map::CityContainer*>(1);
    borrowed<MapCityPlots, IMapCityPlots1, const GameCore::Map::CityPlots*>(0);
    borrowed<MapCityPlots, IMapCityPlots1, const GameCore::Cache::Map::CityPlots*>(1);
    borrowed<MapFeatureManager, IMapFeatureManager1, const GameCore::Map::Feature::Manager*>(0);
    borrowed<MapFeatureManager, IMapFeatureManager1, const GameCore::Cache::Map::Feature::Manager*>(1);
    borrowed<MapRiverManager, IMapRiverManager1, const GameCore::Map::River::Manager*>(0);
    borrowed<MapRiverManager, IMapRiverManager1, const GameCore::Cache::Map::River::Manager*>(1);
    borrowed<MapTerrainManager, IMapTerrainManager1, const GameCore::Map::Terrain::Manager*>(0);
    borrowed<MapTerrainManager, IMapTerrainManager1, const GameCore::Cache::Map::Terrain::Manager*>(1);
    borrowed<MapUnits, IMapUnits1, const GameCore::Map::UnitContainer*>(0);
    borrowed<MapUnits, IMapUnits1, const GameCore::Cache::Map::UnitContainer*>(1);
    borrowed<PlayerCities, IPlayerCities1, GameCore::Player::Cities*>(0);
    borrowed<PlayerCities, IPlayerCities1, const GameCore::Cache::Player::Cities*>(1);
    borrowed<PlayerCulture, IPlayerCulture1, GameCore::Player::Culture*>(0);
    borrowed<PlayerCulture, IPlayerCulture1, const GameCore::Cache::Player::Culture*>(1);
    borrowed<PlayerDiplomacy, IPlayerDiplomacy1, GameCore::Player::Diplomacy*, IPlayerDiplomacy2>(0);
    borrowed<PlayerDiplomacy, IPlayerDiplomacy1, const GameCore::Cache::Player::Diplomacy*, IPlayerDiplomacy2>(1);
    borrowed<PlayerDistricts, IPlayerDistricts1, GameCore::Player::Districts*>(0);
    borrowed<PlayerDistricts, IPlayerDistricts1, const GameCore::Cache::Player::Districts*>(1);
    borrowed<PlayerGreatPeoplePoints, IPlayerGreatPeoplePoints1, GameCore::Player::GreatPeoplePoints*>(0);
    borrowed<PlayerGreatPeoplePoints, IPlayerGreatPeoplePoints1, const GameCore::Cache::Player::GreatPeoplePoints*>(1);
    borrowed<PlayerInfluence, IPlayerInfluence1, GameCore::Player::Influence*>(0);
    borrowed<PlayerInfluence, IPlayerInfluence1, const GameCore::Cache::Player::Influence*>(1);
    borrowed<PlayerReligion, IPlayerReligion1, GameCore::Player::Religion*>(0);
    borrowed<PlayerReligion, IPlayerReligion1, const GameCore::Cache::Player::Religion*>(1);
    borrowed<PlayerTechs, IPlayerTechs1, GameCore::Player::Techs*>(0);
    borrowed<PlayerTechs, IPlayerTechs1, const GameCore::Cache::Player::Techs*>(1);
    borrowed<PlayerTrade, IPlayerTrade1, GameCore::Player::Trade*>(0);
    borrowed<PlayerTrade, IPlayerTrade1, const GameCore::Cache::Player::Trade*>(1);
    borrowed<PlayerTreasury, IPlayerTreasury1, GameCore::Player::Treasury*>(0);
    borrowed<PlayerTreasury, IPlayerTreasury1, const GameCore::Cache::Player::Treasury*>(1);
    borrowed<PlayerUnits, IPlayerUnits1, GameCore::Player::Units*>(0);
    borrowed<PlayerUnits, IPlayerUnits1, const GameCore::Cache::Player::Units*>(1);
    borrowed<PlayerVisibility, IPlayerVisibility1, GameCore::Map::Player::Visibility::Instance*>(0);
    borrowed<PlayerVisibility, IPlayerVisibility1, const GameCore::Cache::Map::Player::Visibility::Instance*>(1);
    borrowed<PlayerVisibilityManager, IPlayerVisibilityManager1, GameCore::Map::Player::Visibility::Manager*>(0);
    borrowed<PlayerVisibilityManager, IPlayerVisibilityManager1, const GameCore::Cache::Map::Player::Visibility::Manager*>(1);
    borrowed<Plot, IPlot1, GameCore::Map::Plot::Instance*>(0);
    borrowed<Plot, IPlot1, const GameCore::Cache::Map::Plot::Instance*>(1);
    borrowed<QuestsManager, IQuestsManager1, GameCore::Quests::Manager*>(0);
    borrowed<TradeManager, ITradeManager1, GameCore::Trade::Manager*>(0);
    borrowed<Unit, IUnit1, GameCore::Unit::Instance*, IUnit2>(0);
    borrowed<Unit, IUnit1, const GameCore::Cache::Unit::Instance*, IUnit2>(1);
    borrowed<UnitExperience, IUnitExperience1, GameCore::Unit::Experience*>(0);
    borrowed<UnitGreatPerson, IUnitGreatPerson1, GameCore::Unit::GreatPerson*>(0);
    borrowed<UnitRockBand, IUnitRockBand1, GameCore::Unit::RockBand*>(0);
    borrowed<YieldManager, IYieldManager1, GameCore::Map::Improvement::Yields*>(0);
    // Exercise the two destructor slots separately from reference release.
    IUnit2* unit = new Unit(static_cast<GameCore::Unit::Instance*>(nullptr));
    delete unit;
}

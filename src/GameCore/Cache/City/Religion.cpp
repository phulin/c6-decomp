#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Player/Religion.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271f670
Religion::Religion(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x271f680
void Religion::Initialize(const GameCore::City::Religion * pkCityReligion, bool,
    const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
    std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) {
    Fill(pkCityReligion, m_kValues, world, game, players, treaties);
}

// Linux XP2 RVA 0x271f690
void Religion::Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues,
    const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
    std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) {
    auto& v = kValues.m_kVariants;
    v.m_eMajorityReligion = ReligionTypes(pkCityReligion->GetMajorityReligion());
    v.m_eActivePantheon = BeliefTypes(pkCityReligion->GetActivePantheon(world));
    v.m_xPressureFromCity.raw = pkCityReligion->GetPressureFromCity(game);
    v.m_eNextReligion = pkCityReligion->GetNextReligion();
    v.m_iTurnsToNextReligion = pkCityReligion->GetTurnsToNextReligion();
    kValues.m_vkReligionsInCity.clear();
    for (const auto& row : pkCityReligion->entries)
        kValues.m_vkReligionsInCity.push_back(
            {ReligionTypes(row.type), row.followers, FixedPointT<8>::FromRaw(row.pressure)});
    kValues.m_vkReligiousPressureSources.clear();
    eastl::vector<GameCore::City::CityReligiousPressure> sources;
    pkCityReligion->GetReligiousPressureBreakdown(sources, game, players, treaties);
    for (const auto& row : sources) {
        kValues.m_vkReligiousPressureSources.push_back({row.kCityID, row.eReligionType,
            row.GetReligiousPressureTotal(), row.xReligiousPressureFromCity, row.xReligiousPressureFromTrade});
    }
}

// Linux XP2 RVA 0x271f860
void Religion::Update(const GameCore::City::Religion * pkCityReligion, bool, bool bSyncCheck,
    const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
    std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) {
    if (bSyncCheck) Check(pkCityReligion, m_kValues, world, game, players, treaties);
    Fill(pkCityReligion, m_kValues, world, game, players, treaties);
}

// Linux XP2 RVA 0x271f890
void Religion::Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values &,
    const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
    std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) {
    Values scratch;
    Fill(pkCityReligion, scratch, world, game, players, treaties);
}

// Linux XP2 RVA 0x271f8e0
void Religion::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kReligion.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kReligion.m_kValues;
}

// Linux XP2 RVA 0x271f900
GameCore::Cache::City::Instance * Religion::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x271f910
GameCore::ReligionTypes Religion::GetMajorityReligion() const {
    return m_kValues.m_kVariants.m_eMajorityReligion;
}

// Linux XP2 RVA 0x271f920
GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return m_kValues.m_kVariants.m_eActivePantheon;
}

// Linux XP2 RVA 0x271f930
void Religion::GetReligionsInCity(Religion::ReligionInCityVector & kReligionsInCity) const {
    kReligionsInCity = m_kValues.m_vkReligionsInCity;
}

// Linux XP2 RVA 0x271f940
FixedPointT<8> Religion::GetPressureFromCity() const {
    return m_kValues.m_kVariants.m_xPressureFromCity;
}

// Linux XP2 RVA 0x271f960
FixedPointT<8> Religion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    unsigned total = 0;
    for (const auto& row : m_kValues.m_vkReligiousPressureSources)
        if (row.eReligionType == eReligion) total += row.xReligiousPressureTotal.raw;
    return FixedPointT<8>::FromRaw(static_cast<int>(total));
}

// Linux XP2 RVA 0x271f9d0
FixedPointT<8> Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    unsigned total = 0;
    for (const auto& row : m_kValues.m_vkReligiousPressureSources)
        if (row.kCityID == kSourceCityID && row.eReligionType == eReligion) total += row.xReligiousPressureTotal.raw;
    return FixedPointT<8>::FromRaw(static_cast<int>(total));
}

// Linux XP2 RVA 0x271fa50
GameCore::ReligionTypes Religion::GetNextReligion() const {
    return m_kValues.m_kVariants.m_eNextReligion;
}

// Linux XP2 RVA 0x271fa60
int Religion::GetTurnsToNextReligion() const {
    return m_kValues.m_kVariants.m_iTurnsToNextReligion;
}

// Linux XP2 RVA 0x271fa70
const Religion::CityReligiousPressureVector & Religion::GetReligiousPressureSources() const {
    return m_kValues.m_vkReligiousPressureSources;
}

} // namespace GameCore::Cache::City

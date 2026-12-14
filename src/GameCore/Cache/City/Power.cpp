#include "GameCore/Cache/City/Power.hpp"

#include "c6/city_turn.hpp"

#include <algorithm>

namespace GameCore::Cache::City {

namespace {
int Add(int a, int b) {
    return static_cast<int>(std::int64_t{a} + b);
}
} // namespace

// Linux XP2 RVA 0x271b230
Power::~Power() = default;

// Linux XP2 RVA 0x271c9d0
Power::Power(Instance* parent) : m_pkParent(parent) {}

// Linux XP2 RVA 0x271c9e0
void Power::Initialize(const GameCore::City::Power* power, bool, const c6::PowerContext& context) {
    Fill(power, m_kValues, context);
}

// Linux XP2 RVA 0x271c9f0
void Power::Fill(const GameCore::City::Power* power, Values& values, const c6::PowerContext& context) {
    auto& variants = values.m_kVariants;
    variants.m_xFreePower.raw = power->GetFreePower();
    variants.m_xTemporaryPower.raw = power->GetTemporaryPower();
    variants.m_xRequiredPower.raw = power->GetRequiredPower();
    variants.m_bFullyPowered = power->IsFullyPowered(context);
    variants.m_bFullyPoweredByActiveProject = power->IsFullyPoweredByActiveProject(context);

    values.m_vFreePowerSources.clear();
    for (const auto& source : power->GetFreePowerSources()) {
        if (source.amount_q8 <= 0) continue;
        CityPower::Reflection::FreePowerSource1 row;
        row.m_xAmount.raw = source.amount_q8;
        row.m_eSource = static_cast<FreePowerSourceTypes>(source.type);
        row.m_iNumUniqueSources = source.count;
        row.m_kLocation = source.plot;
        values.m_vFreePowerSources.push_back(row);
    }

    values.m_vTemporaryPowerSources.clear();
    for (const auto& source : power->GetTemporaryPowerSources()) {
        if (source.amount_q8 <= 0) continue;
        CityPower::Reflection::TemporaryPowerSource1 row;
        row.m_xAmount.raw = source.amount_q8;
        row.m_eSource = static_cast<ResourceTypes>(source.resource);
        const GameCore::Player::CityID from(static_cast<PlayerTypes>(source.generator.owner), source.generator.id);
        row.m_kFromCity = from;
        values.m_vTemporaryPowerSources.push_back(row);
    }

    values.m_vRequiredPowerSources.clear();
    for (const auto& source : power->GetRequiredPowerSources()) {
        if (source.amount_q8 <= 0) continue;
        CityPower::Reflection::RequiredPowerSource1 row;
        row.m_xAmount.raw = source.amount_q8;
        row.m_eBuildingSource = static_cast<BuildingTypes>(source.building);
        row.m_eProjectSource = static_cast<ProjectTypes>(source.project);
        values.m_vRequiredPowerSources.push_back(row);
    }

    values.m_vGeneratedPowerSources.clear();
    for (const auto& source : power->GetGeneratedPowerSources()) {
        if (source.amount_q8 <= 0) continue;
        CityPower::Reflection::GeneratedPowerSource1 row;
        row.m_xAmount.raw = source.amount_q8;
        row.m_eSource = static_cast<ResourceTypes>(source.resource);
        row.m_xSourceConsumed.raw = source.fuel_q8;
        const GameCore::Player::CityID to(static_cast<PlayerTypes>(source.recipient.owner), source.recipient.id);
        row.m_kToCity = to;
        row.m_kLocation = source.plot;
        values.m_vGeneratedPowerSources.push_back(row);
    }
}

// Linux XP2 RVA 0x271cce0
void Power::Update(const GameCore::City::Power* power, bool, bool syncCheck, const c6::PowerContext& context) {
    if (syncCheck) Check(power, m_kValues, context);
    Fill(power, m_kValues, context);
}

// Linux XP2 RVA 0x271cd10
void Power::Check(const GameCore::City::Power* power, const Values&, const c6::PowerContext& context) {
    Values scratch;
    Fill(power, scratch, context);
}

// Linux XP2 RVA 0x271cd60
c6::FixedPointT<8> Power::CountFreePowerBySource(FreePowerSourceTypes source) const {
    if (static_cast<int>(source) == -1) return {};
    c6::FixedPointT<8> total;
    for (const auto& row : m_kValues.m_vFreePowerSources) {
        if (row.m_eSource == source) total.raw = Add(total.raw, row.m_xAmount.raw);
    }
    return total;
}

// Linux XP2 RVA 0x271ce00
unsigned int Power::CountFreePowerByPlots(FreePowerSourceFixedList& plots) const {
    plots.clear();
    for (const auto& row : m_kValues.m_vFreePowerSources) {
        if (!row.m_kLocation.IsValid() || row.m_xAmount.raw <= 0) continue;
        const auto found = std::find_if(plots.begin(), plots.end(), [row](const auto& item) {
            return item.m_kLocation == row.m_kLocation;
        });
        if (found == plots.end()) {
            plots.push_back(row);
        } else {
            found->m_xAmount.raw = Add(found->m_xAmount.raw, row.m_xAmount.raw);
            found->m_iNumUniqueSources = Add(found->m_iNumUniqueSources, row.m_iNumUniqueSources);
        }
    }
    return static_cast<unsigned int>(plots.size());
}

// Linux XP2 RVA 0x271cf60
unsigned int Power::CountGeneratedPowerByPlots(GeneratedPowerSourceFixedList& plots) const {
    plots.clear();
    for (const auto& row : m_kValues.m_vGeneratedPowerSources) {
        if (!row.m_kLocation.IsValid() || row.m_xAmount.raw <= 0) continue;
        const auto found = std::find_if(plots.begin(), plots.end(), [row](const auto& item) {
            return item.m_kLocation == row.m_kLocation && item.m_eSource == row.m_eSource;
        });
        if (found == plots.end()) {
            plots.push_back(row);
        } else {
            found->m_xAmount.raw = Add(found->m_xAmount.raw, row.m_xAmount.raw);
            found->m_xSourceConsumed.raw = Add(found->m_xSourceConsumed.raw, row.m_xSourceConsumed.raw);
        }
    }
    return static_cast<unsigned int>(plots.size());
}

// XP2 pending 0x271d0d0
void Power::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x271d0d0: push   rax
    0x271d0d1: cmp    DWORD PTR [rsi+0x388],0x3
    0x271d0d8: jne    271d0ea
    0x271d0da: add    rsi,0x390
    0x271d0e1: add    rdi,0x8
    0x271d0e5: call   1e8be00 <GameCore::Cache::City::Power::Values::operator=(GameCore::Cache::City::Power::Values const&)@plt>
    0x271d0ea: pop    rax
    0x271d0eb: ret
    */
    xp2::unimplemented(0x271d0d0);
}

// Linux XP2 RVA 0x277e970
bool Power::IsFullyPoweredByActiveProject() const {
    return m_kValues.m_kVariants.m_bFullyPoweredByActiveProject;
}

// Linux XP2 RVA 0x277e980
c6::FixedPointT<8> Power::GetRequiredPower() const {
    return m_kValues.m_kVariants.m_xRequiredPower;
}

// Linux XP2 RVA 0x277e9a0
const Power::TemporaryPowerSourceList& Power::GetTemporaryPowerSources() const {
    return m_kValues.m_vTemporaryPowerSources;
}

// Linux XP2 RVA 0x277e9d0
GameCore::Cache::City::Instance * Power::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x277e9f0
const Power::RequiredPowerSourceList& Power::GetRequiredPowerSources() const {
    return m_kValues.m_vRequiredPowerSources;
}

// Linux XP2 RVA 0x277ea30
const Power::GeneratedPowerSourceList& Power::GetGeneratedPowerSources() const {
    return m_kValues.m_vGeneratedPowerSources;
}

// Linux XP2 RVA 0x277ec50
c6::FixedPointT<8> Power::GetFreePower() const {
    return m_kValues.m_kVariants.m_xFreePower;
}

// Linux XP2 RVA 0x277ec70
c6::FixedPointT<8> Power::GetTemporaryPower() const {
    return m_kValues.m_kVariants.m_xTemporaryPower;
}

// Linux XP2 RVA 0x277ec90
c6::FixedPointT<8> Power::GetMissingPower() const {
    const auto required = GetRequiredPower().raw;
    const auto remaining = std::int64_t{required} - GetFreePower().raw;
    return {static_cast<int>(remaining - GetTemporaryPower().raw)};
}

// Linux XP2 RVA 0x277ed50
bool Power::IsFullyPowered() const {
    return m_kValues.m_kVariants.m_bFullyPowered;
}

// Linux XP2 RVA 0x27181f0
Power::Values::Values() = default;

// Linux XP2 RVA 0x2718470
Power::Values::~Values() = default;

// Linux XP2 RVA 0x271d320
Power::Values& Power::Values::operator=(const Values&) = default;

} // namespace GameCore::Cache::City

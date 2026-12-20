#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/PlayerEconomyStream.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/MapResources.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using MessageStream::Read;
using MessageStream::Write;
using In = std::istream;
using Out = std::ostream;

template<class T = Id>
T take(In& in) {
    T value;
    Read(in, value);
    return value;
}

void count(Out& out, std::size_t n) {
    if (n > UINT32_MAX) throw std::length_error("player economy sequence too large");
    Write(out, Hash(n));
}

// DefinitionCollection::Find accepts direct indices before looking up a hash.
template<class Rows, class Key = std::identity>
Id lookup(const Rows& rows, Hash key, Key project = {}) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key, project);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}
} // namespace

// Linux XP2 RVA 0x2b9ffd0
Out& TreasuryStream::WriteDeal(Out& out, const GoldDealKey& key) {
    Write(out, key.first);
    return Write(out, key.second);
}

// Linux XP2 RVA 0x2b9fe60
In& TreasuryStream::ReadDeal(In& in, GoldDealKey& key) {
    Read(in, key.first);
    return Read(in, key.second);
}

// Linux XP2 RVA 0x2b99260
Out& TreasuryStream::WriteTreasury(Out& out) const {
    const auto& t = treasury;
    Write(out, Id{10});
    Write(out, t.StreamValue(t.m_xGoldBalance).raw);
    Write(out, t.StreamValue(t.m_xGoldRateChange).raw);
    Write(out, t.StreamValue(t.m_xCachedNetIncomeExcludingTrade).raw);
    Write(out, t.StreamValue(t.m_iBankruptcyAmenities));
    Write(out, t.StreamValue(t.m_iMaintDiscountPerUnit));
    Write(out, t.StreamValue(t.m_iUnitUpgradeDiscountPercent));
    Write(out, t.StreamValue(t.m_iMaintDiscountPerWMDModifier));
    Write(out, t.StreamValue(t.m_iLeviedUnitUpgradeDiscountPercent));
    Write(out, t.StreamValue(t.m_xCachedNetIncome).raw);
    Write(out, t.StreamValue(t.m_xGoldInterestPercent).raw);
    count(out, improvements.size());
    for (std::size_t i = 0; i < improvements.size(); ++i) {
        Write(out, improvements[i]);
        Write(out, t.GetGoldDispersalForImprovmenet(Id(i)));
    }
    count(out, t.StreamValue(t.m_aiGoldDiplomaticDeals).size());
    for (const auto& key : t.StreamValue(t.m_aiGoldDiplomaticDeals)) WriteDeal(out, key);
    return out;
}

// Linux XP2 RVA 0x2b99350
In& TreasuryStream::ReadTreasury(In& in) const {
    auto& t = treasury;
    const Id version = take(in);
    Read(in, t.StreamValue(t.m_xGoldBalance).raw);
    Read(in, t.StreamValue(t.m_xGoldRateChange).raw);
    t.StreamValue(t.m_xCachedNetIncomeExcludingTrade).raw = version >= 9 ? take(in) : 0;
    t.StreamValue(t.m_iBankruptcyAmenities) = version >= 2 ? take(in) : 0;
    Read(in, t.StreamValue(t.m_iMaintDiscountPerUnit));
    t.StreamValue(t.m_iUnitUpgradeDiscountPercent) = version >= 3 ? take(in) : 0;
    t.StreamValue(t.m_iMaintDiscountPerWMDModifier) = version >= 7 ? take(in) : 0;
    t.StreamValue(t.m_iLeviedUnitUpgradeDiscountPercent) = version >= 8 ? take(in) : 0;
    t.StreamValue(t.m_xCachedNetIncome).raw = version >= 5 ? take(in) : 0;
    t.StreamValue(t.m_xGoldInterestPercent).raw = version >= 10 ? take(in) : 0;
    if (version < 4) t.StreamValue(t.m_axGoldDispersalChange).clear();
    else {
        for (auto n = take<Hash>(in); n; --n) {
            const Id index = lookup(improvements, take<Hash>(in));
            const Id amount = take(in);
            if (index < 0) continue;
            auto& values = t.StreamValue(t.m_axGoldDispersalChange);
            if (unsigned(index) >= values.size()) values.resize(std::size_t(index) + 1);
            values[index].raw = amount;
        }
    }
    // The version fallback is the existing sequence itself.
    if (version >= 6) {
        t.StreamValue(t.m_aiGoldDiplomaticDeals).clear();
        for (auto n = take<Hash>(in); n; --n) ReadDeal(in, t.StreamValue(t.m_aiGoldDiplomaticDeals).emplace_back());
    }
    return in;
}

// Linux XP2 RVA 0x2b6bca0
Out& ResourcesStream::WriteCityResource(Out& out, const CityResource& row) const {
    Write(out, row.city);
    WriteResource(out, {definitions}, row.resource);
    return out;
}

// Linux XP2 RVA 0x2b6bcd0
In& ResourcesStream::ReadCityResource(In& in, CityResource& row) const {
    Read(in, row.city);
    row.resource = ReadResource(in, {definitions});
    return in;
}

namespace {
using Rules = GameCore::AI::ValueManager;

void check_count(const Rules& rules, std::size_t n) {
    if (rules.resources.size() != n) throw std::invalid_argument("resource definition count mismatch");
}

void write_array(Out& out, const Rules& rules, auto emit) {
    count(out, rules.resources.size());
    for (std::size_t i = 0; i < rules.resources.size(); ++i) {
        Write(out, rules.resources[i].hash);
        emit(i);
    }
}

void read_array(In& in, const Rules& rules, auto consume) {
    for (auto n = take<Hash>(in); n; --n)
        consume(lookup(rules.resources, take<Hash>(in), &GameCore::Definition::Resource::hash));
}

void write_values(Out& out, const Rules& rules, const auto& rows) {
    write_array(out, rules, [&](std::size_t i) {
        if constexpr (requires { rows[i].raw; }) Write(out, rows[i].raw);
        else Write(out, rows[i]);
    });
}

void read_values(In& in, const Rules& rules, auto& rows) {
    read_array(in, rules, [&](Id i) {
        const Id value = take(in);
        if (i < 0) return;
        if constexpr (requires { rows[i].raw; }) rows[i].raw = value;
        else rows[i] = value;
    });
}
} // namespace

// Resource IndexList<FixedPointT<8>> used for the per-turn accumulation rates.
// Linux XP2 RVA 0x2b78e70
Out& ResourcesStream::WriteRates(Out& out) const {
    check_count(definitions, resources.ownership_.size());
    write_values(out, definitions, resources.accumulated_);
    return out;
}

// Linux XP2 RVA 0x2b78e00
In& ResourcesStream::ReadRates(In& in) const {
    check_count(definitions, resources.ownership_.size());
    for (auto& value : resources.accumulated_) value.raw = 0;
    read_values(in, definitions, resources.accumulated_);
    return in;
}

// Linux XP2 RVA 0x2b6b0f0
Out& ResourcesStream::WriteResources(Out& out) const {
    const auto& r = resources;
    check_count(definitions, r.ownership_.size());
    if (r.player_.IsNULL()) throw std::invalid_argument("unbound resource visibility");
    check_count(definitions, r.visibility_->size());

    Write(out, Id{16});
    write_array(out, definitions, [&](std::size_t i) { Write(out, (*r.visibility_)[i]); });
    Write(out, r.extra_per_owned_luxury);
    Write(out, r.extra_per_owned_bonus);
    Write(out, r.full_access_one_strategic_);
    Write(out, r.prevent_harvest_);
    write_array(out, definitions, [&](std::size_t i) {
        const auto& amounts = r.ownership_[i];
        count(out, amounts.size());
        for (Id amount : amounts) Write(out, amount);
    });
    WriteRates(out);
    count(out, r.assignments_.size());
    for (const auto& row : r.assignments_) WriteCityResource(out, row);
    write_values(out, definitions, r.reserved_);
    write_values(out, definitions, r.bans_);
    write_values(out, definitions, r.no_cap_);
    write_values(out, definitions, r.exported_);
    write_values(out, definitions, r.imported_);
    write_values(out, definitions, r.free_);
    write_values(out, definitions, r.extra_);
    write_values(out, definitions, r.cap_modifier_);
    write_values(out, definitions, r.unit_demand_);
    write_values(out, definitions, r.power_demand_);
    return out;
}

// Linux XP2 RVA 0x2b6b310
In& ResourcesStream::ReadResources(In& in) const {
    auto& r = resources;
    check_count(definitions, r.ownership_.size());
    if (r.player_.IsNULL()) throw std::invalid_argument("unbound resource visibility");

    const Id version = take(in);
    r.Reset();
    if (version <= 1) read_array(in, definitions, [&](Id) { take(in); });
    if (version >= 3) read_array(in, definitions, [&](Id i) {
        const bool granted = take<bool>(in);
        if (i >= 0) (*r.visibility_)[i] = granted;
    });
    if (version >= 4) Read(in, r.extra_per_owned_luxury);
    if (version >= 5) Read(in, r.extra_per_owned_bonus);
    if (version >= 8) Read(in, r.full_access_one_strategic_);
    if (version >= 10) Read(in, r.prevent_harvest_);
    if (version >= 6) read_array(in, definitions, [&](Id i) {
        auto size = take<Hash>(in);
        if (i < 0) {
            while (size--) take(in);
            return;
        }
        auto& amounts = r.ownership_[i];
        if (size != amounts.size()) throw std::invalid_argument("expected three ownership amounts");
        for (auto& amount : amounts) Read(in, amount);
    });
    if (version >= 9) ReadRates(in);
    // Reset leaves allocations intact. Earlier readers reuse this vector as the default.
    if (version >= 7) {
        r.assignments_.clear();
        for (auto n = take<Hash>(in); n; --n) ReadCityResource(in, r.assignments_.emplace_back());
    }
    if (version >= 9) read_values(in, definitions, r.reserved_);
    for (auto& amount : r.reserved_) amount = std::max(0, amount);
    if (version >= 11) {
        read_values(in, definitions, r.bans_);
        read_values(in, definitions, r.no_cap_);
    }
    if (version >= 12) {
        read_values(in, definitions, r.exported_);
        read_values(in, definitions, r.imported_);
        read_values(in, definitions, r.free_);
    }
    if (version >= 13) read_values(in, definitions, r.extra_);
    if (version >= 14) read_values(in, definitions, r.cap_modifier_);
    if (version >= 15) {
        read_values(in, definitions, r.unit_demand_);
        read_values(in, definitions, r.power_demand_);
    }
    return in;
}

} // namespace Simulation::Initialization

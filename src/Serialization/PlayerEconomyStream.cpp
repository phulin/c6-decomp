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
    Write(out, t.balance_q8_);
    Write(out, t.rate_q8_);
    Write(out, t.excluding_trade_q8_);
    Write(out, t.bankruptcy_amenities_);
    Write(out, t.maintenance_discount_per_unit);
    Write(out, t.upgrade_discount_);
    Write(out, t.wmd_maintenance_modifier);
    Write(out, t.levied_upgrade_discount_);
    Write(out, t.income_q8_);
    Write(out, t.interest_percent_q8_);
    count(out, improvements.size());
    for (std::size_t i = 0; i < improvements.size(); ++i) {
        Write(out, improvements[i]);
        Write(out, t.GetGoldDispersalForImprovmenet(Id(i)));
    }
    count(out, t.deals_.size());
    for (const auto& key : t.deals_) WriteDeal(out, key);
    return out;
}

// Linux XP2 RVA 0x2b99350
In& TreasuryStream::ReadTreasury(In& in) const {
    auto& t = treasury;
    const Id version = take(in);
    Read(in, t.balance_q8_);
    Read(in, t.rate_q8_);
    t.excluding_trade_q8_ = version >= 9 ? take(in) : 0;
    t.bankruptcy_amenities_ = version >= 2 ? take(in) : 0;
    Read(in, t.maintenance_discount_per_unit);
    t.upgrade_discount_ = version >= 3 ? take(in) : 0;
    t.wmd_maintenance_modifier = version >= 7 ? take(in) : 0;
    t.levied_upgrade_discount_ = version >= 8 ? take(in) : 0;
    t.income_q8_ = version >= 5 ? take(in) : 0;
    t.interest_percent_q8_ = version >= 10 ? take(in) : 0;
    if (version < 4) t.dispersal_gold_q8.clear();
    else {
        for (auto n = take<Hash>(in); n; --n) {
            const Id index = lookup(improvements, take<Hash>(in));
            const Id amount = take(in);
            if (index < 0) continue;
            if (amount) t.dispersal_gold_q8[index] = amount;
            else t.dispersal_gold_q8.erase(index);
        }
    }
    // The version fallback is the existing sequence itself.
    if (version >= 6) {
        t.deals_.clear();
        for (auto n = take<Hash>(in); n; --n) ReadDeal(in, t.deals_.emplace_back());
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

void write_values(Out& out, const Rules& rules, const auto& rows, auto member) {
    write_array(out, rules, [&](std::size_t i) { Write(out, rows[i].*member); });
}

void read_values(In& in, const Rules& rules, auto& rows, auto member) {
    read_array(in, rules, [&](Id i) {
        const Id value = take(in);
        if (i >= 0) rows[i].*member = value;
    });
}
} // namespace

// Resource IndexList<FixedPointT<8>> used for the per-turn accumulation rates.
// Linux XP2 RVA 0x2b78e70
Out& ResourcesStream::WriteRates(Out& out) const {
    check_count(definitions, resources.accounts_.size());
    write_values(out, definitions, resources.accounts_, &GameCore::Player::Resources::Account::accumulated_q8);
    return out;
}

// Linux XP2 RVA 0x2b78e00
In& ResourcesStream::ReadRates(In& in) const {
    check_count(definitions, resources.accounts_.size());
    for (auto& account : resources.accounts_) account.accumulated_q8 = 0;
    read_values(in, definitions, resources.accounts_, &GameCore::Player::Resources::Account::accumulated_q8);
    return in;
}

// Linux XP2 RVA 0x2b6b0f0
Out& ResourcesStream::WriteResources(Out& out) const {
    using Account = GameCore::Player::Resources::Account;
    const auto& r = resources;
    check_count(definitions, r.accounts_.size());
    if (!r.viewer_) throw std::invalid_argument("unbound resource visibility");
    check_count(definitions, r.viewer_->unlocked.size());

    Write(out, Id{16});
    write_array(out, definitions, [&](std::size_t i) { Write(out, bool(r.viewer_->unlocked[i])); });
    Write(out, r.extra_per_owned_luxury);
    Write(out, r.extra_per_owned_bonus);
    Write(out, r.full_access_one_strategic_);
    Write(out, r.prevent_harvest_);
    write_array(out, definitions, [&](std::size_t i) {
        const auto& amounts = r.stock_[i].amounts;
        count(out, amounts.size());
        for (Id amount : amounts) Write(out, amount);
    });
    WriteRates(out);
    count(out, r.assignments_.size());
    for (const auto& row : r.assignments_) WriteCityResource(out, row);
    write_values(out, definitions, r.stock_, &ResourceStock::reserved);
    write_values(out, definitions, r.stock_, &ResourceStock::bans);
    write_values(out, definitions, r.stock_, &ResourceStock::no_cap);
    write_values(out, definitions, r.accounts_, &Account::exported);
    write_values(out, definitions, r.accounts_, &Account::imported);
    write_values(out, definitions, r.accounts_, &Account::free);
    write_values(out, definitions, r.accounts_, &Account::extra);
    write_values(out, definitions, r.accounts_, &Account::cap_modifier);
    write_values(out, definitions, r.accounts_, &Account::unit_demand_q8);
    write_values(out, definitions, r.accounts_, &Account::power_demand_q8);
    return out;
}

// Linux XP2 RVA 0x2b6b310
In& ResourcesStream::ReadResources(In& in) const {
    using Account = GameCore::Player::Resources::Account;
    auto& r = resources;
    check_count(definitions, r.accounts_.size());
    if (!r.viewer_) throw std::invalid_argument("unbound resource visibility");

    const Id version = take(in);
    r.Reset();
    if (version <= 1) read_array(in, definitions, [&](Id) { take(in); });
    if (version >= 3) read_array(in, definitions, [&](Id i) {
        const bool granted = take<bool>(in);
        if (i >= 0) r.viewer_->unlocked[i] = granted;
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
        auto& amounts = r.stock_[i].amounts;
        if (size != amounts.size()) throw std::invalid_argument("expected three ownership amounts");
        for (auto& amount : amounts) Read(in, amount);
    });
    if (version >= 9) ReadRates(in);
    // Reset leaves allocations intact. Earlier readers reuse this vector as the default.
    if (version >= 7) {
        r.assignments_.clear();
        for (auto n = take<Hash>(in); n; --n) ReadCityResource(in, r.assignments_.emplace_back());
    }
    if (version >= 9) read_values(in, definitions, r.stock_, &ResourceStock::reserved);
    for (auto& row : r.stock_) row.reserved = std::max(0, row.reserved);
    if (version >= 11) {
        read_values(in, definitions, r.stock_, &ResourceStock::bans);
        read_values(in, definitions, r.stock_, &ResourceStock::no_cap);
    }
    if (version >= 12) {
        read_values(in, definitions, r.accounts_, &Account::exported);
        read_values(in, definitions, r.accounts_, &Account::imported);
        read_values(in, definitions, r.accounts_, &Account::free);
    }
    if (version >= 13) read_values(in, definitions, r.accounts_, &Account::extra);
    if (version >= 14) read_values(in, definitions, r.accounts_, &Account::cap_modifier);
    if (version >= 15) {
        read_values(in, definitions, r.accounts_, &Account::unit_demand_q8);
        read_values(in, definitions, r.accounts_, &Account::power_demand_q8);
    }
    return in;
}

} // namespace Simulation::Initialization

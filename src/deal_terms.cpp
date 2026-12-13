#include "c6/deal_terms.hpp"

#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/elimination.hpp"
#include "c6/espionage.hpp"
#include "c6/message_stream.hpp"
#include "c6/relics.hpp"
#include "c6/spy_operations.hpp"
#include "c6/trade_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::deals {
namespace wire = message_stream;
namespace {

template<typename T>
T& Require(T* binding) {
    if (!binding) throw std::logic_error("missing deal manager binding");
    return *binding;
}

Int Reject(const Context& context, Reason reason) {
    if (context.reject) context.reject(reason);
    return 0;
}

} // namespace

// Linux XP2 RVA 0x2c6feb0
Favor::Favor(Context& context) : Item(context) {}

// Linux XP2 RVA 0x2c70150
std::unique_ptr<Favor> Favor::Create(Context& context) {
    return std::make_unique<Favor>(context);
}

// Linux XP2 RVA 0x2c70470
Id Favor::GetType() const { return type; }

// Linux XP2 RVA 0x2c70080
Favor& Favor::Assign(const Item& source) {
    if (this != &source && GetType() == source.GetType()) {
        Item::Assign(source);
        amount = source.amount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c70320
bool Favor::IsEquivalent(const Item& other) const {
    return Item::IsEquivalent(other) && amount == other.amount;
}

// Linux XP2 RVA 0x2c703c0
Int Favor::GetMaxAmount() const {
    return context.Valid(from) ? Require(context.players.at(from).congress).favor : 0;
}

// Linux XP2 RVA 0x2c6fff0
Int Favor::IsValid(const Instance* proposal) const {
    if (Item::IsValid(proposal) == 1 && GetMaxAmount() < amount)
        return Reject(context, Reason::favor);
    return 1;
}

// Linux XP2 RVA 0x2c6ff10
void Favor::DoTransfer() {
    if (!context.Alive(from) || !context.Alive(to)) return;
    auto& sender = context.players.at(from);
    auto& debit = Require(sender.congress);
    auto& credit = Require(context.players.at(to).congress);
    const Int payment = std::min(amount, debit.favor);
    debit.ChangeDiplomaticFavor(Int(0u - Id(payment)), 11);
    credit.ChangeDiplomaticFavor(payment, 11);
    sender.traded_favor = Int(Id(sender.traded_favor) + Id(payment));
}

// Linux XP2 RVA 0x2c6fef0
void Favor::Enact(Id deal_id) {
    Item::Enact(deal_id);
    DoTransfer();
}

// Linux XP2 RVA 0x2c6fee0
void Favor::DoTurn(Id) {}

// Linux XP2 RVA 0x2c70110
void Favor::Write(std::ostream& out) const {
    Item::Write(out);
    wire::Write(out, 1);
    wire::Write(out, amount);
}

// Linux XP2 RVA 0x2c700d0
void Favor::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    wire::Read(in, version);
    wire::Read(in, amount);
}

// Linux XP2 RVA 0x2c6dba0
Captive::Captive(Context& context) : Item(context) { SetCapturedSpyIndex(-1); }

// Linux XP2 RVA 0x2c6e090
std::unique_ptr<Captive> Captive::Create(Context& context) {
    return std::make_unique<Captive>(context);
}

// Linux XP2 RVA 0x2c6e4c0
Id Captive::GetType() const { return type; }

// Linux XP2 RVA 0x2c6dbf0
void Captive::SetCapturedSpyIndex(Int name) {
    parameters[value_key] = {Id(name)};
}

// Linux XP2 RVA 0x2c6e490
Int Captive::GetCapturedSpyIndex() const { return Int(GetValueType().bits); }

// Linux XP2 RVA 0x2c6df50
Captive& Captive::Assign(const Item& source) {
    if (this != &source && GetType() == source.GetType()) Item::Assign(source);
    return *this;
}

// Linux XP2 RVA 0x2c6df90
bool Captive::IsEquivalent(const Item& other) const {
    return Item::IsEquivalent(other) &&
           GetCapturedSpyIndex() == static_cast<const Captive&>(other).GetCapturedSpyIndex();
}

// Linux XP2 RVA 0x2c6de20
Int Captive::IsValid(const Instance* proposal) const {
    if (Item::IsValid(proposal) == 1) {
        for (const auto& spy : Require(context.players.at(from).captivity).spies)
            if (spy.name == GetCapturedSpyIndex() && spy.owner == to) return 1;
    }
    return Reject(context, Reason::captive);
}

// Linux XP2 RVA 0x2af29b0
void RemoveOffMapSpy(PlayerEspionage& player, const OffMapSpy& returning) {
    std::erase_if(player.off_map, [name = returning.name](const auto& spy) { return name == spy.name; });
}

// Linux XP2 RVA 0x2c6dc90
void Captive::Enact(Id deal_id) {
    Item::Enact(deal_id);
    if (!context.Alive(from) || !context.Alive(to) || GetCapturedSpyIndex() == -1) return;
    auto& prison = Require(context.players.at(from).captivity);
    auto& receiver = Require(context.players.at(to).espionage);
    const auto* spy = prison.GetCapturedSpy(to, GetCapturedSpyIndex());
    const auto home = receiver.capital();
    if (!spy || !home) return;
    OffMapSpy returning{spy->type, spy->name, spy->level};
    returning.promotions = spy->promotions;
    returning.destination = *home;
    returning.controller = UINT32_MAX;
    receiver.AddReturningSpy(returning);
    RemoveOffMapSpy(receiver, returning);
    prison.RemoveCapturedSpy(to, returning.name);
    SetCapturedSpyIndex(-1);
}

// Linux XP2 RVA 0x2c6dc80
void Captive::DoTurn(Id) {}

// Linux XP2 RVA 0x2c6e070
void Captive::Write(std::ostream& out) const {
    Item::Write(out);
    wire::Write(out, 2);
}

// Linux XP2 RVA 0x2c6dfe0
void Captive::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    wire::Read(in, version);
    if (version == 1 && context.Valid(from)) {
        const auto& spies = Require(context.players.at(from).captivity).spies;
        const Id index = Id(GetCapturedSpyIndex());
        SetCapturedSpyIndex(index < spies.size() ? spies[index].name : -1);
    }
}

// Linux XP2 RVA 0x2866b00
bool IsInCity(const relics::Buildings& city, Int work) {
    for (const auto& row : city.works)
        for (const auto& slot : row.slots)
            if (slot.work == work) return true;
    return false;
}

// Linux XP2 RVA 0x2a7c160
bool HasSlotsForGreatWorks(const relics::Player& player, std::span<const Int> incoming,
                          std::span<const Int> outgoing, Int candidate) {
    std::vector<relics::Slot> available;
    for (const auto& city : player.cities)
        for (const auto& row : city.works)
            for (const auto& slot : row.slots)
                if (slot.work == -1 || std::ranges::find(outgoing, slot.work) != outgoing.end())
                    available.push_back(slot);

    const auto& culture = player.culture;
    auto reserve = [&](Int work) {
        const Int type = culture.works.at(work).type;
        if (type == -1) return true;
        const Int object = culture.rules.definitions.at(type).object;
        const auto match = std::ranges::find_if(available, [&](const auto& slot) {
            return culture.IsValidObjectForSlot(slot.type, object);
        });
        if (match == available.end()) return false;
        available.erase(match);
        return true;
    };
    for (Int work : incoming)
        if (!reserve(work)) return false;
    return candidate == -1 || reserve(candidate);
}

// Linux XP2 RVA 0x2a7c4f0
bool ReceiveGreatWork(relics::Player& player, Int work) {
    for (auto& city : player.cities) {
        if (!city.CanAddGreatWork(work, player.culture)) continue;
        city.AddGreatWork(work, player.culture);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c71060
GreatWork::GreatWork(Context& context) : Item(context) { SetGreatWorkIndex(-1); }

// Linux XP2 RVA 0x2c71780
std::unique_ptr<GreatWork> GreatWork::Create(Context& context) {
    return std::make_unique<GreatWork>(context);
}

// Linux XP2 RVA 0x2c71cd0
Id GreatWork::GetType() const { return type; }

// Linux XP2 RVA 0x2c710b0
void GreatWork::SetGreatWorkIndex(Int work) {
    parameters[value_key] = {Id(work)};
}

// Linux XP2 RVA 0x2c71c60
Int GreatWork::GetGreatWorkIndex() const { return Int(GetValueType().bits); }

// Linux XP2 RVA 0x2c716b0
GreatWork& GreatWork::Assign(const Item& source) {
    if (this != &source && GetType() == source.GetType()) Item::Assign(source);
    return *this;
}

// Linux XP2 RVA 0x2c716f0
bool GreatWork::IsEquivalent(const Item& other) const {
    return Item::IsEquivalent(other) &&
           GetGreatWorkIndex() == static_cast<const GreatWork&>(other).GetGreatWorkIndex();
}

// Linux XP2 RVA 0x2c71350
Int GreatWork::IsValid(const Instance* proposal) const {
    if (Item::IsValid(proposal) != 1) return 1;
    const auto& sender = Require(context.players.at(from).culture);
    const Int work = GetGreatWorkIndex();
    if (std::ranges::none_of(sender.cities, [work](const auto& city) { return IsInCity(city, work); }))
        return Reject(context, Reason::great_work);
    if (GetParentType() == Cities::type) return 1;
    std::vector<Int> incoming, outgoing;
    if (proposal) {
        for (const auto& item : proposal->items) {
            if (item->GetType() != type || item->IsEquivalent(*this)) continue;
            (item->to == to ? incoming : outgoing).push_back(Int(item->GetValueType().bits));
        }
    }
    if (HasSlotsForGreatWorks(Require(context.players.at(to).culture), incoming, outgoing, work))
        return 1;
    if (context.reject) context.reject(Reason::slots);
    return 2;
}

// Linux XP2 RVA 0x2c71150
void GreatWork::Enact(Id deal_id) {
    Item::Enact(deal_id);
    if (GetParentType() == Cities::type || !context.Alive(from) || !context.Alive(to)) return;
    const Int work = GetGreatWorkIndex();
    if (work == -1) return;
    auto& sender = Require(context.players.at(from).culture);
    for (auto& city : sender.cities) {
        if (!IsInCity(city, work)) continue;
        spy_operations::RemoveGreatWork(city, work, sender.culture);
        if (!ReceiveGreatWork(Require(context.players.at(to).culture), work)) retry = work;
        break;
    }
    SetGreatWorkIndex(-1);
}

// Linux XP2 RVA 0x2c71300
void GreatWork::PostEnact(Id deal_id) {
    Item::PostEnact(deal_id);
    if (GetParentType() != Cities::type && retry != -1)
        ReceiveGreatWork(Require(context.players.at(to).culture), retry);
}

// Linux XP2 RVA 0x2c71140
void GreatWork::DoTurn(Id) {}

// Linux XP2 RVA 0x2c71760
void GreatWork::Write(std::ostream& out) const {
    Item::Write(out);
    wire::Write(out, 1);
}

// Linux XP2 RVA 0x2c71740
void GreatWork::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    wire::Read(in, version);
}

// Linux XP2 RVA 0x2c6e510
Cities::Cities(Context& context) : Item(context) { SetCityID(UINT32_MAX); }

// Linux XP2 RVA 0x2c6ed00
std::unique_ptr<Cities> Cities::Create(Context& context) {
    return std::make_unique<Cities>(context);
}

// Linux XP2 RVA 0x2c6fe70
Id Cities::GetType() const { return type; }

// Linux XP2 RVA 0x2c6e560
void Cities::SetCityID(Id city) { parameters[value_key] = {city, 3}; }

// Linux XP2 RVA 0x2c6fe40
Id Cities::GetCityID() const { return GetValueType().bits; }

// Linux XP2 RVA 0x2c6f660
WorkerCityID Cities::GetCityComponentID() const {
    if ((subtype == 0 || subtype == 2) && context.Valid(from)) return {from, GetCityID()};
    if (subtype == cede && context.Valid(to)) return {to, GetCityID()};
    return {-1, UINT32_MAX};
}

// Linux XP2 RVA 0x2c6ea00
const found_city::Record* Cities::GetCity() const {
    const auto key = GetCityComponentID();
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    return Require(context.city_trade).world.Find(key);
}

// Linux XP2 RVA 0x2c6e8d0
found_city::Record* Cities::EditCity() {
    const auto key = GetCityComponentID();
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    return Require(context.city_trade).world.Find(key);
}

// Linux XP2 RVA 0x2c6ec80
Cities& Cities::Assign(const Item& source) {
    if (this != &source && GetType() == source.GetType()) Item::Assign(source);
    return *this;
}

// Linux XP2 RVA 0x2c6f600
bool Cities::IsEquivalent(const Item& other) const {
    return GetType() == other.GetType() &&
           GetCityComponentID() == static_cast<const Cities&>(other).GetCityComponentID();
}

// Linux XP2 RVA 0x2c6eaa0
Int Cities::IsValid(const Instance* proposal) const {
    const Int status = Item::IsValid(proposal);
    if (status != 1) return status;
    const auto* city = GetCity();
    if (!city) return Reject(context, Reason::city);
    if (city_transfer::IsOriginalCapital(*city) && !context.city_trade->world.IsOccupied(*city, true) &&
        context.players.at(city_transfer::GetOriginalOwner(*city)).major) return 0;
    if (subtype == cede && city_transfer::GetOwnerBeforeOccupation(*city) != from) return 0;
    if (proposal) {
        for (const auto& term : proposal->items)
            if (term.get() != this && term->GetType() == type &&
                static_cast<const Cities&>(*term).GetCity() == city)
                return Reject(context, Reason::duplicate_city);
    }
    return 1;
}

// Linux XP2 RVA 0x2c6e600
void Cities::Enact(Id deal_id) {
    Item::Enact(deal_id);
    if (!context.Alive(from) || !context.Alive(to)) return;
    auto* city = EditCity();
    if (!city) return;
    auto& trade = *context.city_trade;
    auto& world = trade.world;
    if (subtype == cede) {
        world.SetOccupied(*city, false);
        if (trade.ceded) trade.ceded(from, *city);
        return;
    }
    const auto& majors = world.cities.grants.game.lists.majors;
    std::array<Int, 64> penalties{};
    if (trade.penalty)
        for (Int player : majors) penalties.at(player) = trade.penalty(*city, player);

    const bool conquered = city->key.owner != city_transfer::GetOriginalOwner(*city) ||
                           city->key.owner != city_transfer::GetOwnerBeforeOccupation(*city);
    city = world.Transfer(*city, to, city_transfer::rejected);
    if (!city) throw std::logic_error("city deal transfer failed");
    if (conquered) {
        world.state(*city).activation.SetJustConqueredFrom(from);
        if (world.effects.notify) world.effects.notify(to, 0xdac0133b, *city);
    }
    if (trade.set_penalty)
        for (Int player : majors) trade.set_penalty(*city, player, penalties.at(player));
    if (world.effects.placement) world.effects.placement(city->key, 5);
    if (trade.transferred) trade.transferred(from, *city);
    if (trade.set_penalty)
        for (Int player : majors) trade.set_penalty(*city, player, 0);
    SetCityID(UINT32_MAX);
}

// Linux XP2 RVA 0x2c6e5f0
void Cities::DoTurn(Id) {}

// Linux XP2 RVA 0x2c6f700
void Cities::OnRemoveFromDeal(Instance& owner) {
    const auto* city = GetCity();
    if (!city || !context.city_trade->world.IsOccupied(*city, true) || owner.FindEquivalent(*this))
        return;
    auto reverse = Create(context);
    reverse->from = to;
    reverse->to = from;
    reverse->SetCityID(city->key.id);
    if (city->key.owner == from) reverse->subtype = cede;
    owner.AddItem(std::move(reverse));
}

// Linux XP2 RVA 0x2c6fe00
bool Cities::ValidateAssociated(Item& child) const {
    if (child.parent_id != id) return false;
    child.locked = true;
    return true;
}

// Linux XP2 RVA 0x2c73650
bool Resources::CanTrade(const plot_yield::Definitions& definitions, Id resource) {
    const Int index = trade_operations::Resources{definitions}.GetIndex(resource);
    if (index == -1) return false;
    const auto kind = definitions.resources.at(index).class_hash;
    return kind == 0xa9f06a65 || kind == 0xc163880a;
}

// Linux XP2 RVA 0x2c6fa20
void Cities::MakeAssociated(std::vector<std::unique_ptr<Item>>& result) const {
    if (subtype == cede) return;
    const auto& trade = Require(context.city_trade);
    const WorkerCityID key{from, GetCityID()};
    for (const auto& [resource, amount] : trade.extraction(key)) {
        if (!Resources::CanTrade(Require(context.definitions), Id(resource))) continue;
        auto term = Manager::CreateDealItem(context, Resources::type);
        term->from = from;
        term->to = to;
        term->locked = true;
        term->parent_id = id;
        static_cast<Resources&>(*term).resource = resource;
        term->amount = amount;
        ValidateAssociated(*term);
        result.push_back(std::move(term));
    }
    for (Int work : trade.works(key)) {
        auto term = Manager::CreateDealItem(context, GreatWork::type);
        term->from = from;
        term->to = to;
        term->locked = true;
        term->parent_id = id;
        static_cast<GreatWork&>(*term).SetGreatWorkIndex(work);
        ValidateAssociated(*term);
        result.push_back(std::move(term));
    }
}

// Linux XP2 RVA 0x2c6ece0
void Cities::Write(std::ostream& out) const {
    Item::Write(out);
    wire::Write(out, 1);
}

// Linux XP2 RVA 0x2c6ecc0
void Cities::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    wire::Read(in, version);
}

} // namespace c6::deals

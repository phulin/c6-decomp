#include "c6/deals.hpp"
#include "c6/deal_terms.hpp"
#include "c6/treaty_terms.hpp"
#include "c6/trade_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::deals {
namespace {

Int Add(Int a, Int b) { return static_cast<Int>(std::int64_t{a} + b); }
Int Negate(Int a) { return static_cast<Int>(-std::int64_t{a}); }

bool AtWar(const Item& item) {
    return item.context.AtWar(item.from, item.to);
}

Int Reject(const Context& context, Reason reason) {
    if (context.reject) context.reject(reason);
    return 0;
}

std::unique_ptr<Instance>& Slot(WorkingDeal& pair, Direction direction) {
    return direction == Direction::outgoing ? pair.outgoing : pair.incoming;
}

}  // namespace

// Linux XP2 RVA 0x2c682c0
Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2c69e80
void Instance::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x206f470
Int Instance::GetPlayer1() const { return first; }

// Linux XP2 RVA 0x206f480
Int Instance::GetPlayer2() const { return second; }

// Linux XP2 RVA 0x206f7d0
bool Instance::IsDemand() const { return demand; }

// Linux XP2 RVA 0x206f800
void Instance::SetIsDemand(bool value) { demand = value; }

// Linux XP2 RVA 0x206f820
bool Instance::IsGift() const { return gift; }

// Linux XP2 RVA 0x206f810
void Instance::SetIsGift(bool value) { gift = value; }

// Linux XP2 RVA 0x2c6a0d0
Id Item::GetID() const { return id; }

// Linux XP2 RVA 0x2c6a130
void Item::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x2c6a220
Id Item::GetParentID() const { return parent_id; }

// Linux XP2 RVA 0x2c6fe60
void Item::SetParentID(Id value) { parent_id = value; }

// Linux XP2 RVA 0x2c73a00
Instance* Item::GetDeal() const { return deal; }

// Linux XP2 RVA 0x2c6a110
void Item::SetDeal(Instance* value) { deal = value; }

// Linux XP2 RVA 0x206f240
Int Item::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x2ca9910
void Item::SetFromPlayer(Int value) { from = value; }

// Linux XP2 RVA 0x206f250
Int Item::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x2ca9920
void Item::SetToPlayer(Int value) { to = value; }

// Linux XP2 RVA 0x206f330
Int Item::GetDuration() const { return duration; }

// Linux XP2 RVA 0x2c71ff0
void Item::SetDuration(Int value) { duration = value; }

// Linux XP2 RVA 0x2b9c950
Int Item::GetEnactedTurn() const { return enacted_turn; }

// Linux XP2 RVA 0x2c6db30
Id Item::GetSubType() const { return subtype; }

// Linux XP2 RVA 0x2c71db0
void Item::SetSubType(Id value) { subtype = value; }

// Linux XP2 RVA 0x2c6db50
bool Item::IsLocked() const { return locked; }

// Linux XP2 RVA 0x2c6db60
void Item::SetLocked(bool value) { locked = value; }

// Linux XP2 RVA 0x2c6db80
bool Item::IsUnacceptable() const { return unacceptable; }

// Linux XP2 RVA 0x2c6db90
void Item::SetUnacceptable(bool value) { unacceptable = value; }

// Linux XP2 RVA 0x208ea60
Int Instance::GetItemCount() const { return static_cast<Int>(items.size()); }

// Linux XP2 RVA 0x206f070
auto Instance::GetItems() const -> const std::vector<std::unique_ptr<Item>>& { return items; }

// Linux XP2 RVA 0x2c697c0
void Instance::SetUnacceptableItems(std::span<const Int> indices) {
    for (Int index : indices)
        if (index >= 0 && index < GetItemCount()) items[index]->SetUnacceptable(true);
}

// Linux XP2 RVA 0x2c69140
void Instance::ClearItemsByType(Int from, Int to, Id type, Id subtype) {
    for (std::size_t i = 0; i < items.size();) {
        const auto& item = *items[i];
        if ((type == any_type || item.GetType() == type) &&
            ((item.GetFromPlayer() == from && item.GetToPlayer() == to) ||
             (item.IsBidirectional() && item.GetOtherPlayer(from) == to)) &&
            (!subtype || item.GetSubType() == subtype)) {
            i = RemoveItem(i);
        } else {
            ++i;
        }
    }
}

// Linux XP2 RVA 0x2c71fc0
Int Item::GetAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fd0
Int Item::GetMaxAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fe0
Int Item::GetMinAmount() const { return 0; }

// Linux XP2 RVA 0x2c72000
void Item::SetAmount(Int) {}

// Linux XP2 RVA 0x2c724f0
void Item::SetValueType(const Parameter& value) { parameters[value_key] = value; }

// Linux XP2 RVA 0x2c72510
Id Item::GetValueCategory() const { return 0; }

// Linux XP2 RVA 0x2c725c0
bool Item::IsMutuallyExclusiveWith(const Item&) const { return false; }

// Linux XP2 RVA 0x2c725d0
void Item::MakeAssociated(std::vector<std::unique_ptr<Item>>& out) const { out.clear(); }

// Linux XP2 RVA 0x2c72620
bool Item::ValidateAssociated(Item&) const { return true; }

// Linux XP2 RVA 0x2c72630
bool Item::ValidateAssociated(std::span<Item* const> associated) const {
    bool valid = true;
    for (auto* item : associated)
        if (item) valid &= ValidateAssociated(*item);
    return valid;
}

// Linux XP2 RVA 0x2c70d30
Int Gold::GetAmount() const { return amount; }

// Linux XP2 RVA 0x2c70d40
void Gold::SetAmount(Int value) { amount = value; }

// Linux XP2 RVA 0x2c703a0
Int Favor::GetAmount() const { return amount; }

// Linux XP2 RVA 0x2c703b0
void Favor::SetAmount(Int value) { amount = value; }

// Linux XP2 RVA 0x2c738c0
Int Resources::GetAmount() const { return amount; }

// Linux XP2 RVA 0x2c738d0
void Resources::SetAmount(Int value) { amount = value; }

// Linux XP2 RVA 0x2c70be0
Id Gold::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c73770
Id Resources::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c702a0
Id Favor::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c6e340
Id Captive::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c6f5f0
Id Cities::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c71af0
Id GreatWork::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c6d190
Id Agreements::GetValueCategory() const { return GetAgreementType() == research ? 0x58ff9801u : 0u; }

// Linux XP2 RVA 0x2c6fe50
Id Cities::TranslateValueType(Id, Id value) { return value; }

// Linux XP2 RVA 0x2c6f7c0
void Cities::SetValueType(const Parameter& value) {
    parameters[value_key] = {TranslateValueType(GetSubType(), value.bits), 3};
}

// Linux XP2 RVA 0x2c6f6f0
bool Cities::IsMutuallyExclusiveWith(const Item& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c71cc0
Id GreatWork::TranslateValueType(Id, Id value) { return value; }

// Linux XP2 RVA 0x2c71b00
void GreatWork::SetValueType(const Parameter& value) {
    parameters[value_key] = {TranslateValueType(GetSubType(), value.bits), 2};
}

// Linux XP2 RVA 0x2c71730
bool GreatWork::IsMutuallyExclusiveWith(const Item& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c6e4b0
Id Captive::TranslateValueType(Id, Id value) { return value; }

// Linux XP2 RVA 0x2c6e350
void Captive::SetValueType(const Parameter& value) {
    parameters[value_key] = {TranslateValueType(GetSubType(), value.bits), 2};
}

// Linux XP2 RVA 0x2c6dfd0
bool Captive::IsMutuallyExclusiveWith(const Item& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c73690
Int Resources::TranslateValueType(const plot_yield::Definitions& defs, Id, Id value) {
    return trade_operations::Resources{defs}.GetIndex(value);
}

// Linux XP2 RVA 0x2c73730
void Resources::SetValueType(const Parameter& value) {
    if (!context.definitions) throw std::logic_error("missing deal resource definitions");
    resource = TranslateValueType(*context.definitions, GetSubType(), value.bits);
}

// Linux XP2 RVA 0x2c73860
bool Resources::IsMutuallyExclusiveWith(const Item& other) const {
    return GetType() == other.GetType() && subtype == other.GetSubType() &&
           from == other.GetFromPlayer() && to == other.GetToPlayer();
}

// Linux XP2 RVA 0x2c70350
bool Favor::IsMutuallyExclusiveWith(const Item& other) const {
    return GetType() == other.GetType() && subtype == other.GetSubType() &&
           !duration && !other.GetDuration();
}

// Linux XP2 RVA 0x2c70ca0
bool Gold::IsMutuallyExclusiveWith(const Item& other) const {
    return GetType() == other.GetType() && subtype == other.GetSubType() &&
           from == other.GetFromPlayer() && to == other.GetToPlayer() &&
           (duration == 0) == (other.GetDuration() == 0);
}

bool Context::Valid(Int player) const {
    auto it = players.find(player);
    return it != players.end() && it->second.valid;
}

bool Context::Alive(Int player) const {
    auto it = players.find(player);
    return it != players.end() && it->second.alive;
}

bool Context::Accumulates(Int resource) const {
    return resource >= 0 && static_cast<std::size_t>(resource) < consumption.size() &&
           consumption[resource] && consumption[resource]->accumulate;
}

// Linux XP2 RVA 0x2b6d7f0
void Player::BeginExportResource(Int resource, Int amount) {
    resources.ChangeResourceAmount(resource, ResourceOwnership::Owned, Negate(amount), effects);
    resources.ChangeResourceAmount(resource, ResourceOwnership::Exported, amount, effects);
}

// Linux XP2 RVA 0x2b6d9a0
void Player::EndExportResource(Int resource, Int amount) {
    resources.ChangeResourceAmount(resource, ResourceOwnership::Exported, Negate(amount), effects);
    resources.ChangeResourceAmount(resource, ResourceOwnership::Owned, amount, effects);
}

// Linux XP2 RVA 0x2b6d9d0
void Player::BeginImportResource(Int resource, Int amount) {
    if (import_started) import_started(resource, amount);
    resources.ChangeResourceAmount(resource, ResourceOwnership::Imported, amount, effects);
}

// Linux XP2 RVA 0x2b6da30
void Player::EndImportResource(Int resource, Int amount) {
    resources.ChangeResourceAmount(resource, ResourceOwnership::Imported, Negate(amount), effects);
}

// Linux XP2 RVA 0x2c72460
Parameter Item::GetValueType() const {
    if (const auto* resource = dynamic_cast<const Resources*>(this)) return {Id(resource->resource)};
    const auto it = parameters.find(value_key);
    return it == parameters.end() ? Parameter{UINT32_MAX} : it->second;
}

// Linux XP2 RVA 0x2c71ee0
const Item* Item::GetParent() const {
    return deal && parent_id ? deal->GetItemByID(parent_id) : nullptr;
}

// Linux XP2 RVA 0x2c71f20
Id Item::GetParentType() const {
    const auto* parent = GetParent();
    return parent ? parent->GetType() : 0;
}

// Linux XP2 RVA 0x2c72990
Int Item::GetEndTurn() const {
    return Add(enacted_turn, duration);
}

// Linux XP2 RVA 0x2c6a200
bool Item::IsEnacted() const {
    return enacted_turn >= 0;
}

// Linux XP2 RVA 0x2c71dd0
bool Item::IsExpired() const {
    return context.turn >= GetEndTurn() || AtWar(*this);
}

// Linux XP2 RVA 0x2c71e20
Int Item::IsValid(const Instance*) const {
    if (!context.Alive(from) || !context.Alive(to) || from == to)
        return Reject(context, Reason::players);
    return 1;
}

// Linux XP2 RVA 0x2c72010
void Item::Enact(Id) {
    enacted_turn = context.turn;
}

// Linux XP2 RVA 0x2c6db40
void Item::PostEnact(Id) {}

// Linux XP2 RVA 0x2c6db70
void Item::OnRemoveFromDeal(Instance&) {}

// Local adapter for the lifetime of GetDealItemByID results. Destruction alone
// does not unregister a treasury key or refresh its cached income.
Gold::~Gold() {
    if (lookup_) {
        context.players.at(from).gold.deal_items.erase(*lookup_);
        context.players.at(to).gold.deal_items.erase(*lookup_);
    }
}

// Linux XP2 RVA 0x2c70d50
Int Gold::GetMaxAmount() const {
    if (!context.Valid(from)) return 0;
    const auto& sender = context.players.at(from);
    if (duration == 0) return sender.treasury.GetGoldBalance() >> 8;
    const Int yield = sender.treasury.GetGoldYield(sender.gold);
    const Int costs = sender.treasury.GetTotalMaintenance(sender.gold);
    return Add(yield, Negate(costs)) >> 8;
}

// Linux XP2 RVA 0x2c707d0
Int Gold::IsValid(const Instance* proposal) const {
    // The native gold override leaves the success register set on base failure.
    if (Item::IsValid(proposal) == 1 && GetMaxAmount() < amount)
        return Reject(context, duration == 0 ? Reason::gold : Reason::gold_per_turn);
    return 1;
}

// Linux XP2 RVA 0x2c706c0
void Gold::DoTransfer() {
    if (!context.Alive(from) || !context.Alive(to)) return;
    auto& sender = context.players.at(from).treasury;
    auto& receiver = context.players.at(to).treasury;
    const Int payment = std::min(amount, sender.GetGoldBalance() >> 8);
    const Int q8 = static_cast<Int>(std::int64_t{payment} * 256);
    sender.ChangeGoldBalance(Negate(q8));
    receiver.ChangeGoldBalance(q8);
}

// Local lookup mirror. Loading saves must not replay treasury mutations.
void Gold::BindLookup(Id deal_id) {
    auto& sender = context.players.at(from);
    auto& receiver = context.players.at(to);
    lookup_ = GoldDealKey{deal_id, id};
    sender.gold.deal_items[*lookup_] = receiver.gold.deal_items[*lookup_] =
        {from, to, amount, duration, enacted_turn};
}

// Linux XP2 RVA 0x2c705c0
void Gold::Enact(Id deal_id) {
    Item::Enact(deal_id);
    if (duration == 0) {
        DoTransfer();
        return;
    }
    auto& sender = context.players.at(from);
    auto& receiver = context.players.at(to);
    // The native balance comparison discards its result on the timed path.
    BindLookup(deal_id);
    sender.treasury.ChangeGoldDiplomaticDeal(*lookup_, true, sender.gold);
    receiver.treasury.ChangeGoldDiplomaticDeal(*lookup_, true, receiver.gold);
}

// Linux XP2 RVA 0x2c704d0
void Gold::DoTurn(Id deal_id) {
    if (!IsExpired() || duration <= 0) return;
    auto& sender = context.players.at(from);
    auto& receiver = context.players.at(to);
    sender.treasury.ChangeGoldDiplomaticDeal({deal_id, id}, false, sender.gold);
    receiver.treasury.ChangeGoldDiplomaticDeal({deal_id, id}, false, receiver.gold);
}

// Linux XP2 RVA 0x2c73110
Int Resources::GetRemainingResourceAmount(const Context& context, Int player,
                                          Int resource, const Instance* proposal) {
    if (!context.Valid(player)) return 0;
    const auto& stock = context.players.at(player).resources;
    Int remaining = stock.GetResourceAmount(resource, ResourceOwnership::Owned);
    const Int cap = stock.GetResourceStockpileCap(resource);
    if (cap > 0) remaining = std::min(remaining, cap);
    if (proposal) {
        for (const auto& term : proposal->items) {
            const auto* item = dynamic_cast<const Resources*>(term.get());
            if (item && item->from == player && item->resource == resource)
                remaining = Add(remaining, Negate(item->amount));
        }
    }
    return remaining;
}

// Linux XP2 RVA 0x2c738e0
Int Resources::GetMaxAmount() const {
    Int available = GetRemainingResourceAmount(context, from, resource, deal);
    if (deal) available = Add(available, amount);
    if (!context.Accumulates(resource)) return available;
    const auto& receiver = context.players.at(to).resources;
    const Int cap = receiver.GetResourceStockpileCap(resource);
    const Int owned = receiver.GetResourceAmount(resource, ResourceOwnership::Owned);
    return std::min(available, Add(cap, Negate(owned)));
}

// Linux XP2 RVA 0x2c72fd0
Int Resources::IsValid(const Instance* proposal) const {
    const Int result = Item::IsValid(proposal);
    if (result != 1 || IsEnacted() || parent_id != 0) return result;
    if (duration == 0) {
        const auto& receiver = context.players.at(to).resources;
        const Int cap = receiver.GetResourceStockpileCap(resource);
        return cap > receiver.GetResourceAmount(resource, ResourceOwnership::Owned);
    }
    const Int available = proposal && proposal != deal
        ? GetRemainingResourceAmount(context, from, resource, proposal)
        : GetMaxAmount();
    return available >= amount ? result : Reject(context, Reason::resources);
}

// Linux XP2 RVA 0x2c72db0
void Resources::Enact(Id deal_id) {
    Item::Enact(deal_id);
    if (duration > 0) {
        if (!context.Alive(from) || !context.Alive(to) || resource == -1) return;
        context.players.at(from).BeginExportResource(resource, amount);
        context.players.at(to).BeginImportResource(resource, amount);
    } else if (context.Accumulates(resource)) {
        auto& sender = context.players.at(from);
        auto& receiver = context.players.at(to);
        sender.resources.ChangeResourceAmount(resource, ResourceOwnership::Owned,
                                              Negate(amount), sender.effects);
        receiver.resources.ChangeResourceAmount(resource, ResourceOwnership::Owned,
                                                amount, receiver.effects);
    }
}

// Linux XP2 RVA 0x2c72c80
void Resources::Revoke() {
    if (!context.initialized || enacted_turn < 0) return;
    if (duration > 0 && context.Valid(from) && context.Valid(to) && resource != -1) {
        context.players.at(from).EndExportResource(resource, amount);
        context.players.at(to).EndImportResource(resource, amount);
    }
    enacted_turn = -1;
}

// Linux XP2 RVA 0x2c72d90
void Resources::DoTurn(Id) {
    if (IsExpired()) Revoke();
}

// Linux XP2 RVA 0x2c72c40
Resources::~Resources() {
    Revoke();
}

// Linux XP2 RVA 0x2c71d10
Item::Item(Context& context) : Item(context, -1, -1, 0, 0) {}

// Linux XP2 RVA 0x2c704a0
Gold::Gold(Context& context) : Item(context) {}

// Linux XP2 RVA 0x2c72b90
Resources::Resources(Context& context) : Item(context), resource(-1) {}

// Linux XP2 RVA 0x2c70ee0
Id Gold::GetType() const { return type; }

// Linux XP2 RVA 0x2c73a10
Id Resources::GetType() const { return type; }

// Linux XP2 RVA 0x2c6e4d0
bool Item::IsBidirectional() const { return false; }

// Linux XP2 RVA 0x2c71dc0
Int Item::GetOtherPlayer(Int player) const { return player == from ? to : from; }

// Linux XP2 RVA 0x2c72560
bool Item::IsEquivalent(const Item& other) const {
    return GetType() == other.GetType() && stored_type == other.stored_type &&
           subtype == other.subtype && enacted_turn == other.enacted_turn &&
           duration == other.duration && from == other.from && to == other.to;
}

// Linux XP2 RVA 0x2c70c70
bool Gold::IsEquivalent(const Item& other) const {
    return Item::IsEquivalent(other) && amount == other.amount;
}

// Linux XP2 RVA 0x2c73800
bool Resources::IsEquivalent(const Item& other) const {
    return Item::IsEquivalent(other) && resource == dynamic_cast<const Resources&>(other).resource &&
           (duration != 0 || parent_id == other.parent_id);
}

// Linux XP2 RVA 0x2c725e0
bool Item::IsAssociatedWith(const Item& other) const {
    return other.parent_id == id || parent_id == other.id;
}

// Linux XP2 RVA 0x2c71f40
Item& Item::Assign(const Item& source) {
    if (&source == this) return *this;
    id = source.id;
    parent_id = source.parent_id;
    stored_type = source.stored_type;
    subtype = source.subtype;
    enacted_turn = source.enacted_turn;
    duration = source.duration;
    from = source.from;
    to = source.to;
    from_renewed = source.from_renewed;
    to_renewed = source.to_renewed;
    locked = source.locked;
    unacceptable = source.unacceptable;
    parameters = source.parameters;
    return *this;
}

// Linux XP2 RVA 0x2c708b0
Gold& Gold::Assign(const Item& source) {
    if (this != &source && GetType() == source.GetType()) {
        Item::Assign(source);
        amount = source.amount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c73220
Resources& Resources::Assign(const Item& source) {
    if (this != &source && GetType() == source.GetType()) {
        Item::Assign(source);
        resource = dynamic_cast<const Resources&>(source).resource;
        amount = source.amount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c67ee0
Instance::Instance(Context& context) : Instance(context, -1, -1) {}

// Linux XP2 RVA 0x2c67f10
Instance::Instance(const Instance& source) : Instance(source.context) { Assign(source); }

// Linux XP2 RVA 0x2c67f50
Instance& Instance::Assign(const Instance& source) {
    if (&source == this) return *this;
    ClearItems();
    id = source.id;
    first = source.first;
    second = source.second;
    demand = source.demand;
    gift = source.gift;
    enacted = source.enacted;
    for (const auto& item : source.items) {
        auto copy = Manager::CreateDealItem(context, item->GetType());
        if (!copy) throw std::invalid_argument("unregistered deal item");
        copy->Assign(*item);
        AddItem(copy);
    }
    return *this;
}

// Linux XP2 RVA 0x2c68040
bool Instance::IsEquivalent(const Instance& other) const {
    if (&other == this) return true;
    if (items.size() != other.items.size()) return false;
    std::vector<const Item*> matched;
    for (const auto& item : items) {
        const auto* match = other.FindEquivalent(*item, matched);
        if (!match) return false;
        matched.push_back(match);
    }
    return true;
}

// Linux XP2 RVA 0x2c68120
const Item* Instance::FindEquivalent(const Item& other, std::span<const Item* const> exclude) const {
    for (const auto& item : items) {
        if (std::ranges::find(exclude, item.get()) != exclude.end()) continue;
        if (item->IsEquivalent(other)) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68700
bool Instance::FindAssociatedItems(const Item& term, std::vector<Item*>& result) const {
    result.clear();
    for (const auto& item : items) {
        if (item && item.get() != &term && term.IsAssociatedWith(*item))
            result.push_back(item.get());
    }
    return !result.empty();
}

// Linux XP2 RVA 0x2c68620
bool Instance::RemoveItemByPointer(Item* term) {
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (items[i].get() != term) continue;
        std::vector<Item*> linked;
        FindAssociatedItems(*term, linked);
        RemoveItem(i);
        for (auto* other : linked) RemoveItemByPointer(other);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c684d0
bool Instance::RemoveItemByID(Id item_id) {
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (items[i]->id != item_id) continue;
        std::vector<Item*> linked;
        FindAssociatedItems(*items[i], linked);
        RemoveItem(i);
        for (auto* other : linked) RemoveItemByPointer(other);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c68350
Item* Instance::AddItem(Id type) {
    auto term = Manager::CreateDealItem(context, type);
    return AddItem(term);
}

// Linux XP2 RVA 0x2c67ec0
Item* Instance::AddItem(std::unique_ptr<Item>& item) {
    return item ? AddItem(std::move(item)) : nullptr;
}

// The native pointer overload takes ownership of the released term.
// Linux XP2 RVA 0x2c683d0
Item* Instance::AddItem(std::unique_ptr<Item>&& item) {
    if (!item) return nullptr;
    if (const auto* old = FindEquivalent(*item); old && !old->IsBidirectional())
        RemoveItemByID(old->id);
    items.push_back(std::move(item));
    Item* result = items.back().get();
    result->SetDeal(this);
    if (!result->GetID()) result->SetID(GetNextItemID());
    return result;
}

// Linux XP2 RVA 0x2c68880
Int Instance::GetItemCount(Int from, Int to, Id type, Id value) const {
    Int count = 0;
    for (const auto& item : items) {
        if (type != any_type && item->GetType() != type) continue;
        if ((item->from != from || item->to != to) &&
            (!item->IsBidirectional() || item->GetOtherPlayer(from) != to)) continue;
        if (value != UINT32_MAX && item->GetValueType().bits != value) continue;
        count = Add(count, 1);
    }
    return count;
}

// Linux XP2 RVA 0x2c70980
std::unique_ptr<Gold> Gold::Create(Context& context) {
    return std::make_unique<Gold>(context);
}

// Linux XP2 RVA 0x2c73410
std::unique_ptr<Resources> Resources::Create(Context& context) {
    return std::make_unique<Resources>(context);
}

// Initialized item registrations from Manager::Initialize at 0x2c73b80.
// Linux XP2 RVA 0x2c745c0
std::unique_ptr<Item> Manager::CreateDealItem(Context& context, Id type) {
    switch (type) {
    case Favor::type: return Favor::Create(context);
    case Gold::type: return Gold::Create(context);
    case Resources::type: return Resources::Create(context);
    case Cities::type: return Cities::Create(context);
    case Agreements::type: return Agreements::Create(context);
    case Captive::type: return Captive::Create(context);
    case GreatWork::type: return GreatWork::Create(context);
    default: return {};
    }
}

// Linux XP2 RVA 0x2c74480
bool Manager::AreWorkingDealsEqual(Int first, Int second) {
    auto* in = GetWorkingDeal(Direction::incoming, first, second);
    auto* out = GetWorkingDeal(Direction::outgoing, first, second);
    return in && out && in->IsEquivalent(*out);
}

// Linux XP2 RVA 0x2c743e0
void Manager::CopyIncomingToOutgoingWorkingDeal(Int first, Int second) {
    auto* out = GetWorkingDeal(Direction::outgoing, first, second);
    const auto* in = GetWorkingDeal(Direction::incoming, first, second);
    if (out && in) out->Assign(*in);
}

// Linux XP2 RVA 0x2c682e0
Id Instance::GetNextItemID() const {
    if (items.empty()) return 1;
    Id highest = 1;
    for (const auto& item : items) highest = std::max(highest, item->id);
    return highest + 1;
}

// Linux XP2 RVA 0x2c68f50
const Item* Instance::GetItemByID(Id item_id) const {
    for (const auto& item : items)
        if (item->id == item_id) return item.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c682d0
Int Instance::GetOtherPlayer(Int player) const {
    return player == first ? second : first;
}

// Linux XP2 RVA 0x2c69230
Int Instance::IsValid() const {
    if (!context.Alive(first) || !context.Alive(second) || first == second)
        return Reject(context, Reason::players);
    Int result = 1;
    for (const auto& item : items) {
        const Int status = item->IsValid(this);
        if (status != 1) result = status;
    }
    return result;
}

// Linux XP2 RVA 0x2c696b0
bool Instance::IsExpired() const {
    for (const auto& item : items)
        if (!item->IsExpired()) return false;
    return true;
}

// Linux XP2 RVA 0x2c67ea0
void Instance::ClearItems() {
    items.clear();
    enacted = demand = gift = false;
    id = 0;
}

// Linux XP2 RVA 0x2c68270
std::size_t Instance::RemoveItem(std::size_t index) {
    auto removed = std::move(items.at(index));
    items.erase(items.begin() + index);
    removed->SetDeal(nullptr);
    removed->OnRemoveFromDeal(*this);
    return index;
}

// Linux XP2 RVA 0x2c69b30
void Instance::RemoveExpiredItems() {
    bool signaled = false;
    for (std::size_t index = 0; index < items.size();) {
        const auto& item = *items[index];
        if (!item.IsExpired()) {
            ++index;
            continue;
        }
        if (AtWar(item) && !signaled) {
            const bool sender_started = context.started_war ? context.started_war(item.from, item.to)
                : context.treaties && context.treaties->relations.StartedWarWith(item.from, item.to);
            if (context.war_expiration) {
                if (sender_started) context.war_expiration(item.from, item.to, item);
                else context.war_expiration(item.to, item.from, item);
            }
            signaled = true;
        }
        index = RemoveItem(index);
    }
}

// Linux XP2 RVA 0x2c698a0
void Instance::Enact() {
    if (enacted) return;
    enacted = true;
    for (const auto& item : items)
        if (item) item->Enact(id);
    for (const auto& item : items) item->PostEnact(id);
    if (context.enacted) context.enacted(first, second, *this);
    RemoveExpiredItems();
    if (demand && context.demand) context.demand(first, second);
}

// Linux XP2 RVA 0x2c69de0
void Instance::DoTurn(Int player) {
    if (!enacted) return;
    for (const auto& item : items)
        if (item->from == player) item->DoTurn(id);
    RemoveExpiredItems();
}

// Linux XP2 RVA 0x2c74350
std::unique_ptr<Instance> Manager::CreateDeal(Int first, Int second) const {
    return std::make_unique<Instance>(context_, first, second);
}

// Linux XP2 RVA 0x2c75b90
std::vector<WorkingDeal>* Manager::EditPlayerWorkingDeals(Int player) {
    if (player < 0) return nullptr;
    for (auto& [id, pairs] : working_)
        if (id == player) return &pairs;
    return &working_.emplace_back(player, std::vector<WorkingDeal>{}).second;
}

// Linux XP2 RVA 0x2c742b0
WorkingDeal* Manager::EditPlayerWorkingDeals(Int first, Int second) {
    auto* pairs = EditPlayerWorkingDeals(first);
    if (!pairs) return nullptr;
    for (auto& pair : *pairs)
        if (pair.other == second) return &pair;
    return &pairs->emplace_back(WorkingDeal{second});
}

// Linux XP2 RVA 0x2c74210
Instance* Manager::GetWorkingDeal(Direction direction, Int first, Int second) {
    if (!context_.Valid(first) || !context_.Valid(second)) return nullptr;
    auto* pair = EditPlayerWorkingDeals(first, second);
    if (!pair) return nullptr;
    auto& deal = Slot(*pair, direction);
    if (!deal) deal = CreateDeal(first, second);
    return deal.get();
}

// Linux XP2 RVA 0x2c74420
std::unique_ptr<Instance> Manager::RemoveWorkingDeal(Direction direction, Int first, Int second) {
    auto* pair = EditPlayerWorkingDeals(first, second);
    if (!pair) return {};
    return std::move(Slot(*pair, direction));
}

// Linux XP2 RVA 0x2c74460
void Manager::ClearWorkingDeal(Direction direction, Int first, Int second) {
    if (auto* deal = GetWorkingDeal(direction, first, second)) deal->ClearItems();
}

// Linux XP2 RVA 0x2c74730
Int Manager::EnactWorkingDeal(Int first, Int second) {
    auto* deal = GetWorkingDeal(Direction::outgoing, first, second);
    if (!deal) return 0;
    const Int result = deal->IsValid();
    if (result != 1) return result;
    auto outgoing = RemoveWorkingDeal(Direction::outgoing, first, second);
    outgoing->id = next_id++;
    AddDeal(std::move(outgoing));
    RemoveWorkingDeal(Direction::incoming, second, first);
    UpdateDiploModifiers(*deal, first, second);
    deal->Enact();
    if (context_.recheck_visibility) {
        context_.recheck_visibility(first, second);
        context_.recheck_visibility(second, first);
    }
    if (context_.report_enacted) context_.report_enacted(first, second);
    RemoveExpiredDeals();
    return result;
}

// Linux XP2 RVA 0x2c748c0
void Manager::UpdateDiploModifiers(const Instance& deal, Int first, Int second) {
    if (context_.find_item_by_type
        ? context_.find_item_by_type(deal, first, second, Agreements::type, Agreements::peace)
        : deal.FindItemByType(first, second, Agreements::type, Agreements::peace) != nullptr) return;
    if (!context_.evaluate_q8) return;
    const Int a = context_.evaluate_q8(first, deal) >> 8;
    const Int b = context_.evaluate_q8(second, deal) >> 8;
    if (a > context_.lopsided_threshold && context_.change_one_sided_value)
        context_.change_one_sided_value(second, first, a);
    if (b > context_.lopsided_threshold && context_.change_one_sided_value)
        context_.change_one_sided_value(first, second, b);
}

// Linux XP2 RVA 0x2c68c40
const Item* Instance::FindEnactedItemByType(Int from, Int to, Id type, Id subtype) const {
    for (const auto& item : items) {
        if (item->GetType() != type || !item->IsEnacted() || item->IsExpired()) continue;
        if ((item->from != from || item->to != to) &&
            (!item->IsBidirectional() || item->GetOtherPlayer(from) != to)) continue;
        if (!subtype || item->subtype == subtype) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c754d0
const Item* Manager::FindDealItemByType(Int from, Int to, Id type, Id subtype) const {
    for (const auto* deal : GetPlayerDeals(from))
        if (const auto* item = deal->FindEnactedItemByType(from, to, type, subtype)) return item;
    return nullptr;
}

// Linux XP2 RVA 0x2c73f70
Instance* Manager::GetDealByID(Id deal_id) const {
    for (const auto& deal : deals_)
        if (deal && deal->id == deal_id) return deal.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c73fd0
const Item* Manager::GetDealItemByID(Id deal_id, Id item_id) const {
    for (const auto& deal : deals_) {
        if (!deal || deal->id != deal_id) continue;
        for (const auto& item : deal->items)
            if (item && item->id == item_id) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c74090
const std::vector<Instance*>& Manager::GetPlayerDeals(Int player) const {
    static const std::vector<Instance*> empty;
    for (const auto& [id, deals] : players_)
        if (id == player) return deals;
    return empty;
}

// Linux XP2 RVA 0x2c74150
std::vector<Instance*>* Manager::EditPlayerDeals(Int player) {
    if (player < 0) return nullptr;
    for (auto& [id, deals] : players_)
        if (id == player) return &deals;
    return &players_.emplace_back(player, std::vector<Instance*>{}).second;
}

// Linux XP2 RVA 0x2c740f0
bool Manager::PlayersHaveDeal(Int first, Int second) const {
    for (auto* deal : GetPlayerDeals(first))
        if (deal->GetOtherPlayer(first) == second) return true;
    return false;
}

// Linux XP2 RVA 0x2c744d0
void Manager::AddDeal(std::unique_ptr<Instance> deal) {
    if (!deal) return;
    auto* entry = deal.get();
    deals_.push_back(std::move(deal));
    if (auto* first = EditPlayerDeals(entry->first)) first->push_back(entry);
    if (auto* second = EditPlayerDeals(entry->second)) second->push_back(entry);
}

// Linux XP2 RVA 0x2c73a50
void Manager::RemoveDealFromPlayers(const Instance* deal) {
    for (auto& [id, deals] : players_) {
        auto it = std::find(deals.begin(), deals.end(), deal);
        if (it != deals.end()) deals.erase(it);
    }
}

// Linux XP2 RVA 0x2c73af0
std::size_t Manager::RemoveDeal(std::size_t index) {
    RemoveDealFromPlayers(deals_.at(index).get());
    deals_.erase(deals_.begin() + index);
    return index;
}

// Linux XP2 RVA 0x2c73b10
std::size_t Manager::EraseOwnedDeal(const Instance* deal) {
    const auto it = std::ranges::find(deals_, deal, &std::unique_ptr<Instance>::get);
    const auto index = std::size_t(it - deals_.begin());
    if (it != deals_.end()) deals_.erase(it);
    return index;
}

// Linux XP2 RVA 0x2c745b0
void Manager::RemoveDealByPointer(const Instance* deal) {
    EraseOwnedDeal(deal);
}

// Linux XP2 RVA 0x2c749e0
void Manager::RemoveExpiredDeals() {
    for (std::size_t index = 0; index < deals_.size();) {
        const auto& deal = *deals_[index];
        if (!deal.IsExpired()) {
            ++index;
            continue;
        }
        if (context_.report_expired) context_.report_expired(deal.first, deal.second, deal.id);
        index = RemoveDeal(index);
    }
}

// Linux XP2 RVA 0x2c75470
void Manager::DoTurn(Int player) {
    if (auto* list = EditPlayerDeals(player))
        for (auto* deal : *list) deal->DoTurn(player);
    RemoveExpiredDeals();
}

}  // namespace c6::deals

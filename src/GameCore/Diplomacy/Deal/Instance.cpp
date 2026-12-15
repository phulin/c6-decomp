#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <algorithm>
#include <stdexcept>
#include <type_traits>

namespace Simulation::Deals {
namespace {

Int Add(Int a, Int b) { return static_cast<Int>(std::int64_t{a} + b); }
Int Negate(Int a) { return static_cast<Int>(-std::int64_t{a}); }

bool AtWar(const GameCore::Diplomacy::Deal::Item::Instance& item) {
    return item.context.AtWar(item.from, item.to);
}

std::unique_ptr<GameCore::Diplomacy::Deal::Instance>& Slot(WorkingDeal& pair, Direction direction) {
    return direction == Direction::outgoing ? pair.outgoing : pair.incoming;
}

}  // namespace

}

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x206f8e0
Instance::~Instance() = default;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6a210
bool Instance::IsChild() const { return parent_id != 0; }

// Linux XP2 RVA 0x2c71ec0
void Instance::SetParent(const Instance* parent) { parent_id = parent ? parent->GetID() : 0; }

// Linux XP2 RVA 0x2c71f00
Instance* Instance::EditParent() { return parent_id && deal ? deal->EditItemByID(parent_id) : nullptr; }

// Linux XP2 RVA 0x2c6dab0
void Instance::SetPlayers(Simulation::Deals::Int sender, Simulation::Deals::Int recipient) {
    from = sender;
    to = recipient;
}

// Linux XP2 RVA 0x2c72440
const Simulation::Deals::Parameters& Instance::GetParameters() const { return parameters; }

// Linux XP2 RVA 0x2c72450
Simulation::Deals::Parameters& Instance::EditParameters() { return parameters; }

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2ca9930
Simulation::Deals::Items& Instance::EditItems() { return items; }

// Linux XP2 RVA 0x2c69620
Simulation::Deals::Int Instance::GetItemIDs(std::vector<Simulation::Deals::Id>& out) const {
    out.clear();
    out.reserve(items.size());
    for (const auto& term : items) out.push_back(term->GetID());
    return Simulation::Deals::Int(out.size());
}

// Linux XP2 RVA 0x2c68ef0
GameCore::Diplomacy::Deal::Item::Instance* Instance::EditItemByID(Simulation::Deals::Id value) {
    for (auto& term : items)
        if (term->GetID() == value) return term.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c68fb0
GameCore::Diplomacy::Deal::Item::Instance* Instance::EditItemParent(GameCore::Diplomacy::Deal::Item::Instance* term) {
    return term && term->IsChild() ? EditItemByID(term->GetParentID()) : nullptr;
}

// Linux XP2 RVA 0x2c68ff0
const GameCore::Diplomacy::Deal::Item::Instance* Instance::GetItemParent(const GameCore::Diplomacy::Deal::Item::Instance* term) const {
    return term && term->IsChild() ? GetItemByID(term->GetParentID()) : nullptr;
}

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::Deals {

namespace {
bool Matches(const GameCore::Diplomacy::Deal::Item::Instance& term, Int from, Int to, Id subtype) {
    return ((term.GetFromPlayer() == from && term.GetToPlayer() == to) ||
            (term.IsBidirectional() && term.GetOtherPlayer(from) == to)) &&
           (!subtype || term.GetSubType() == subtype);
}
} // namespace

}

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c68e30
GameCore::Diplomacy::Deal::Item::Instance* Instance::EditItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype) {
    for (auto& term : items)
        if (term->GetType() == type && Simulation::Deals::Matches(*term, from, to, subtype)) return term.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c68d30
GameCore::Diplomacy::Deal::Item::Instance* Instance::EditItemByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) {
    for (auto& term : items)
        if (term->GetType() == type && Simulation::Deals::Matches(*term, from, to, subtype) &&
            term->GetValueType().AsUnsigned() == value) return term.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c68970
const GameCore::Diplomacy::Deal::Item::Instance* Instance::FindItemByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) const {
    for (const auto& term : GetItems())
        if (term->GetType() == type && Simulation::Deals::Matches(*term, from, to, subtype) &&
            term->GetValueType().AsUnsigned() == value) return term.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c68b30
const GameCore::Diplomacy::Deal::Item::Instance* Instance::FindEnactedItemByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) const {
    for (const auto& term : GetItems())
        if (term->GetType() == type && term->IsEnacted() && !term->IsExpired() &&
            Simulation::Deals::Matches(*term, from, to, subtype) && term->GetValueType().AsUnsigned() == value) return term.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c69030
void Instance::ClearItemsByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) {
    for (std::size_t i = 0; i < items.size();) {
        const auto& term = *items[i];
        if ((type == any_type || term.GetType() == type) && Simulation::Deals::Matches(term, from, to, subtype) &&
            term.GetValueType().AsUnsigned() == value) i = RemoveItem(i);
        else ++i;
    }
}

// Linux XP2 RVA 0x2c685c0
void Instance::AddItems(Simulation::Deals::Items& terms) {
    for (auto& item : terms) AddItem(std::move(item));
    terms.clear();
}

// Linux XP2 RVA 0x2c681e0
bool Instance::RemoveMutuallyExclusiveItems(const GameCore::Diplomacy::Deal::Item::Instance& keep) {
    bool removed = false;
    for (std::size_t i = 0; i < items.size();) {
        if (items[i].get() != &keep && items[i]->IsMutuallyExclusiveWith(keep)) {
            i = RemoveItem(i);
            removed = true;
        } else ++i;
    }
    return removed;
}

// Linux XP2 RVA 0x2c687a0
bool Instance::RemoveItemIndex(Simulation::Deals::Id index) {
    if (index >= items.size()) return false;
    std::vector<GameCore::Diplomacy::Deal::Item::Instance*> linked;
    FindAssociatedItems(*items[index], linked);
    RemoveItem(index);
    for (auto* other : linked) RemoveItemByPointer(other);
    return true;
}

// Linux XP2 RVA 0x2c694f0
bool Instance::RemoveInvalidItems(std::span<GameCore::Diplomacy::Deal::Item::Instance* const> exclude) {
    std::vector<Simulation::Deals::Id> ids;
    (void)GetItemIDs(ids);
    bool removed = false;
    for (Simulation::Deals::Id key : ids) {
        auto* item = EditItemByID(key);
        if (!item || item->IsValid(nullptr) == 1) continue;
        if (std::ranges::find(exclude, item) != exclude.end()) continue;
        removed = true;
        RemoveItemByPointer(item);
    }
    return removed;
}

// Linux XP2 RVA 0x2c69320
Simulation::Deals::Int Instance::Validate() {
    for (std::size_t i = 0; i < items.size();) {
        auto& item = *items[i];
        std::vector<GameCore::Diplomacy::Deal::Item::Instance*> linked;
        if (FindAssociatedItems(item, linked)) {
            (void)item.ValidateAssociated(linked);
            i = RemoveInvalidItems() ? 0 : i + 1;
            continue;
        }
        Simulation::Deals::Items generated;
        item.MakeAssociated(generated);
        if (generated.empty()) {
            ++i;
            continue;
        }
        for (const auto& child : generated) linked.push_back(child.get());
        AddItems(generated);
        RemoveInvalidItems(linked);
        i = 0;
    }
    return IsValid();
}

// Linux XP2 RVA 0x2c69710
void Instance::SetUnacceptableItem(Simulation::Deals::Int index) {
    if (index >= 0 && index < GetItemCount()) items[index]->SetUnacceptable(true);
}

// Linux XP2 RVA 0x2c69760
void Instance::SetUnacceptableItemByID(Simulation::Deals::Id key) {
    if (auto* term = EditItemByID(key)) term->SetUnacceptable(true);
}

// Linux XP2 RVA 0x2c69840
bool Instance::HasUnacceptableItems() const {
    for (const auto& item : items)
        if (item && item->IsUnacceptable()) return true;
    return false;
}

// Linux XP2 RVA 0x2c682c0
Simulation::Deals::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2c69e80
void Instance::SetID(Simulation::Deals::Id value) { id = value; }

// Linux XP2 RVA 0x206f470
Simulation::Deals::Int Instance::GetPlayer1() const { return first; }

// Linux XP2 RVA 0x206f480
Simulation::Deals::Int Instance::GetPlayer2() const { return second; }

// Linux XP2 RVA 0x206f7d0
bool Instance::IsDemand() const { return demand; }

// Linux XP2 RVA 0x206f800
void Instance::SetIsDemand(bool value) { demand = value; }

// Linux XP2 RVA 0x206f820
bool Instance::IsGift() const { return gift; }

// Linux XP2 RVA 0x206f810
void Instance::SetIsGift(bool value) { gift = value; }

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6a0d0
Simulation::Deals::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2c6a130
void Instance::SetID(Simulation::Deals::Id value) { id = value; }

// Linux XP2 RVA 0x2c6a220
Simulation::Deals::Id Instance::GetParentID() const { return parent_id; }

// Linux XP2 RVA 0x2c6fe60
void Instance::SetParentID(Simulation::Deals::Id value) { parent_id = value; }

// Linux XP2 RVA 0x2c73a00
GameCore::Diplomacy::Deal::Instance* Instance::GetDeal() const { return deal; }

// Linux XP2 RVA 0x2c6a110
void Instance::SetDeal(GameCore::Diplomacy::Deal::Instance* value) { deal = value; }

// Linux XP2 RVA 0x206f240
Simulation::Deals::Int Instance::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x2ca9910
void Instance::SetFromPlayer(Simulation::Deals::Int value) { from = value; }

// Linux XP2 RVA 0x206f250
Simulation::Deals::Int Instance::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x2ca9920
void Instance::SetToPlayer(Simulation::Deals::Int value) { to = value; }

// Linux XP2 RVA 0x206f330
Simulation::Deals::Int Instance::GetDuration() const { return duration; }

// Linux XP2 RVA 0x2c71ff0
void Instance::SetDuration(Simulation::Deals::Int value) { duration = value; }

// Linux XP2 RVA 0x2b9c950
Simulation::Deals::Int Instance::GetEnactedTurn() const { return enacted_turn; }

// Linux XP2 RVA 0x2c6db30
Simulation::Deals::Id Instance::GetSubType() const { return subtype; }

// Linux XP2 RVA 0x2c71db0
void Instance::SetSubType(Simulation::Deals::Id value) { subtype = value; }

// Linux XP2 RVA 0x2c6db50
bool Instance::IsLocked() const { return locked; }

// Linux XP2 RVA 0x2c6db60
void Instance::SetLocked(bool value) { locked = value; }

// Linux XP2 RVA 0x2c6db80
bool Instance::IsUnacceptable() const { return unacceptable; }

// Linux XP2 RVA 0x2c6db90
void Instance::SetUnacceptable(bool value) { unacceptable = value; }

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x208ea60
Simulation::Deals::Int Instance::GetItemCount() const { return static_cast<Simulation::Deals::Int>(items.size()); }

// Linux XP2 RVA 0x206f070
auto Instance::GetItems() const -> const std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>>& { return items; }

// Linux XP2 RVA 0x2c697c0
void Instance::SetUnacceptableItems(std::span<const Simulation::Deals::Int> indices) {
    for (Simulation::Deals::Int index : indices)
        if (index >= 0 && index < GetItemCount()) items[index]->SetUnacceptable(true);
}

// Linux XP2 RVA 0x2c69140
void Instance::ClearItemsByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype) {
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

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71fc0
Simulation::Deals::Int Instance::GetAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fd0
Simulation::Deals::Int Instance::GetMaxAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fe0
Simulation::Deals::Int Instance::GetMinAmount() const { return 0; }

// Linux XP2 RVA 0x2c72000
void Instance::SetAmount(Simulation::Deals::Int) {}

// Linux XP2 RVA 0x2c724f0
void Instance::SetValueType(const Simulation::Deals::Parameter& value) { parameters.SetVariant(value_key, value); }

// Linux XP2 RVA 0x2c72510
Simulation::Deals::Id Instance::GetValueCategory() const { return 0; }

// Linux XP2 RVA 0x2c725c0
bool Instance::IsMutuallyExclusiveWith(const Instance&) const { return false; }

// Linux XP2 RVA 0x2c725d0
void Instance::MakeAssociated(std::vector<std::unique_ptr<Instance>>& out) const { out.clear(); }

// Linux XP2 RVA 0x2c72620
bool Instance::ValidateAssociated(Instance&) const { return true; }

// Linux XP2 RVA 0x2c72630
bool Instance::ValidateAssociated(std::span<Instance* const> associated) const {
    bool valid = true;
    for (auto* item : associated)
        if (item) valid &= ValidateAssociated(*item);
    return valid;
}

// Linux XP2 RVA 0x2c70d30
Simulation::Deals::Int Gold::GetAmount() const { return amount; }

// Linux XP2 RVA 0x2c70d40
void Gold::SetAmount(Simulation::Deals::Int value) { amount = value; }

// Linux XP2 RVA 0x2c703a0
Simulation::Deals::Int Favor::GetAmount() const { return amount; }

// Linux XP2 RVA 0x2c703b0
void Favor::SetAmount(Simulation::Deals::Int value) { amount = value; }

// Linux XP2 RVA 0x2c738c0
Simulation::Deals::Int Resources::GetAmount() const { return amount; }

// Linux XP2 RVA 0x2c738d0
void Resources::SetAmount(Simulation::Deals::Int value) { amount = value; }

// Linux XP2 RVA 0x2c70be0
Simulation::Deals::Id Gold::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c73770
Simulation::Deals::Id Resources::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c702a0
Simulation::Deals::Id Favor::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c6e340
Simulation::Deals::Id Captive::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c6f5f0
Simulation::Deals::Id Cities::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c71af0
Simulation::Deals::Id GreatWork::GetValueCategory() const { return type; }

// Linux XP2 RVA 0x2c6d190
Simulation::Deals::Id Agreements::GetValueCategory() const { return GetAgreementType() == research ? 0x58ff9801u : 0u; }

// Linux XP2 RVA 0x2c6fe50
Simulation::Deals::Id Cities::TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value) { return value; }

// Linux XP2 RVA 0x2c6f7c0
void Cities::SetValueType(const Simulation::Deals::Parameter& value) {
    parameters.SetVariant(value_key, TranslateValueType(GetSubType(), value.AsUnsigned()));
}

// Linux XP2 RVA 0x2c6f6f0
bool Cities::IsMutuallyExclusiveWith(const Instance& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c71cc0
Simulation::Deals::Id GreatWork::TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value) { return value; }

// Linux XP2 RVA 0x2c71b00
void GreatWork::SetValueType(const Simulation::Deals::Parameter& value) {
    parameters.SetVariant(value_key, Simulation::Deals::Int(TranslateValueType(GetSubType(), value.AsInt())));
}

// Linux XP2 RVA 0x2c71730
bool GreatWork::IsMutuallyExclusiveWith(const Instance& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c6e4b0
Simulation::Deals::Id Captive::TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value) { return value; }

// Linux XP2 RVA 0x2c6e350
void Captive::SetValueType(const Simulation::Deals::Parameter& value) {
    parameters.SetVariant(value_key, Simulation::Deals::Int(TranslateValueType(GetSubType(), value.AsInt())));
}

// Linux XP2 RVA 0x2c6dfd0
bool Captive::IsMutuallyExclusiveWith(const Instance& other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c73690
Simulation::Deals::Int Resources::TranslateValueType(const GameCore::AI::ValueManager& defs, Simulation::Deals::Id, Simulation::Deals::Id value) {
    return Simulation::TradeOperations::Resources{defs}.GetIndex(value);
}

// Linux XP2 RVA 0x2c73730
void Resources::SetValueType(const Simulation::Deals::Parameter& value) {
    if (!context.definitions) throw std::logic_error("missing deal resource definitions");
    resource = TranslateValueType(*context.definitions, GetSubType(), value.AsInt());
}

// Linux XP2 RVA 0x2c73860
bool Resources::IsMutuallyExclusiveWith(const Instance& other) const {
    return GetType() == other.GetType() && subtype == other.GetSubType() &&
           from == other.GetFromPlayer() && to == other.GetToPlayer();
}

// Linux XP2 RVA 0x2c70350
bool Favor::IsMutuallyExclusiveWith(const Instance& other) const {
    return GetType() == other.GetType() && subtype == other.GetSubType() &&
           !duration && !other.GetDuration();
}

// Linux XP2 RVA 0x2c70ca0
bool Gold::IsMutuallyExclusiveWith(const Instance& other) const {
    return GetType() == other.GetType() && subtype == other.GetSubType() &&
           from == other.GetFromPlayer() && to == other.GetToPlayer() &&
           (duration == 0) == (other.GetDuration() == 0);
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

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

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c72460
Simulation::Deals::Parameter Instance::GetValueType() const {
    if (const auto* resource = dynamic_cast<const Resources*>(this)) return {2, Simulation::Deals::Id(resource->resource)};
    const auto it = parameters.find(value_key);
    return it == parameters.end() ? Simulation::Deals::Parameter{2, UINT32_MAX} : it->second;
}

// Linux XP2 RVA 0x2c71ee0
const Instance* Instance::GetParent() const {
    return deal && parent_id ? deal->GetItemByID(parent_id) : nullptr;
}

// Linux XP2 RVA 0x2c71f20
Simulation::Deals::Id Instance::GetParentType() const {
    const auto* parent = GetParent();
    return parent ? parent->GetType() : 0;
}

// Linux XP2 RVA 0x2c72990
Simulation::Deals::Int Instance::GetEndTurn() const {
    return Simulation::Deals::Add(enacted_turn, duration);
}

// Linux XP2 RVA 0x2c6a200
bool Instance::IsEnacted() const {
    return enacted_turn >= 0;
}

// Linux XP2 RVA 0x2c71dd0
bool Instance::IsExpired() const {
    return context.turn >= GetEndTurn() || Simulation::Deals::AtWar(*this);
}

// Linux XP2 RVA 0x2c71e20
Simulation::Deals::Int Instance::IsValid(const GameCore::Diplomacy::Deal::Instance*, Data::TypedVariantMap* results) const {
    if (!context.Alive(from) || !context.Alive(to) || from == to)
        return context.Reject(results, Simulation::Deals::Reason::players);
    return 1;
}

// Linux XP2 RVA 0x2c72010
void Instance::Enact(Simulation::Deals::Id) {
    enacted_turn = context.turn;
}

// Linux XP2 RVA 0x2c6db40
void Instance::PostEnact(Simulation::Deals::Id) {}

// Linux XP2 RVA 0x2c6db70
void Instance::OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance&) {}

// Local adapter for the lifetime of GetDealItemByID results. Destruction alone
// does not unregister a treasury key or refresh its cached income.
Gold::~Gold() {
    if (lookup_) {
        context.players.at(from).gold.deal_items.erase(*lookup_);
        context.players.at(to).gold.deal_items.erase(*lookup_);
    }
}

// Linux XP2 RVA 0x2c70d50
Simulation::Deals::Int Gold::GetMaxAmount() const {
    if (!context.Valid(from)) return 0;
    const auto& sender = context.players.at(from);
    if (duration == 0) return sender.treasury.GetGoldBalance() >> 8;
    const Simulation::Deals::Int yield = sender.treasury.GetGoldYield(sender.gold);
    const Simulation::Deals::Int costs = sender.treasury.GetTotalMaintenance(sender.gold);
    return Simulation::Deals::Add(yield, Simulation::Deals::Negate(costs)) >> 8;
}

// Linux XP2 RVA 0x2c707d0
Simulation::Deals::Int Gold::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    // The native gold override leaves the success register set on base failure.
    if (Instance::IsValid(proposal, results) == 1 && GetMaxAmount() < amount)
        return context.Reject(results, duration == 0 ? Simulation::Deals::Reason::gold : Simulation::Deals::Reason::gold_per_turn);
    return 1;
}

// Linux XP2 RVA 0x2c706c0
void Gold::DoTransfer() {
    if (!context.Alive(from) || !context.Alive(to)) return;
    auto& sender = context.players.at(from).treasury;
    auto& receiver = context.players.at(to).treasury;
    const Simulation::Deals::Int payment = std::min(amount, sender.GetGoldBalance() >> 8);
    const Simulation::Deals::Int q8 = static_cast<Simulation::Deals::Int>(std::int64_t{payment} * 256);
    sender.ChangeGoldBalance(Simulation::Deals::Negate(q8));
    receiver.ChangeGoldBalance(q8);
}

// Local lookup mirror. Loading saves must not replay treasury mutations.
void Gold::BindLookup(Simulation::Deals::Id deal_id) {
    auto& sender = context.players.at(from);
    auto& receiver = context.players.at(to);
    lookup_ = Simulation::GoldDealKey{deal_id, id};
    sender.gold.deal_items[*lookup_] = receiver.gold.deal_items[*lookup_] =
        {from, to, amount, duration, enacted_turn};
}

// Linux XP2 RVA 0x2c705c0
void Gold::Enact(Simulation::Deals::Id deal_id) {
    Instance::Enact(deal_id);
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
void Gold::DoTurn(Simulation::Deals::Id deal_id) {
    if (!IsExpired() || duration <= 0) return;
    auto& sender = context.players.at(from);
    auto& receiver = context.players.at(to);
    sender.treasury.ChangeGoldDiplomaticDeal({deal_id, id}, false, sender.gold);
    receiver.treasury.ChangeGoldDiplomaticDeal({deal_id, id}, false, receiver.gold);
}

// Linux XP2 RVA 0x2c73110
Simulation::Deals::Int Resources::GetRemainingResourceAmount(const Simulation::Deals::Context& context, Simulation::Deals::Int player,
                                          Simulation::Deals::Int resource, const GameCore::Diplomacy::Deal::Instance* proposal) {
    if (!context.Valid(player)) return 0;
    const auto& stock = context.players.at(player).resources;
    Simulation::Deals::Int remaining = stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned);
    const Simulation::Deals::Int cap = stock.GetResourceStockpileCap(resource);
    if (cap > 0) remaining = std::min(remaining, cap);
    if (proposal) {
        for (const auto& term : proposal->items) {
            const auto* item = dynamic_cast<const Resources*>(term.get());
            if (item && item->from == player && item->resource == resource)
                remaining = Simulation::Deals::Add(remaining, Simulation::Deals::Negate(item->amount));
        }
    }
    return remaining;
}

// Linux XP2 RVA 0x2c738e0
Simulation::Deals::Int Resources::GetMaxAmount() const {
    Simulation::Deals::Int available = GetRemainingResourceAmount(context, from, resource, deal);
    if (deal) available = Simulation::Deals::Add(available, amount);
    if (!context.Accumulates(resource)) return available;
    const auto& receiver = context.players.at(to).resources;
    const Simulation::Deals::Int cap = receiver.GetResourceStockpileCap(resource);
    const Simulation::Deals::Int owned = receiver.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned);
    return std::min(available, Simulation::Deals::Add(cap, Simulation::Deals::Negate(owned)));
}

// Linux XP2 RVA 0x2c72fd0
Simulation::Deals::Int Resources::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    const Simulation::Deals::Int result = Instance::IsValid(proposal, results);
    if (result != 1 || IsEnacted() || parent_id != 0) return result;
    if (duration == 0) {
        const auto& receiver = context.players.at(to).resources;
        const Simulation::Deals::Int cap = receiver.GetResourceStockpileCap(resource);
        return cap > receiver.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned);
    }
    const Simulation::Deals::Int available = proposal && proposal != deal
        ? GetRemainingResourceAmount(context, from, resource, proposal)
        : GetMaxAmount();
    return available >= amount ? result : context.Reject(results, Simulation::Deals::Reason::resources);
}

// Linux XP2 RVA 0x2c72db0
void Resources::Enact(Simulation::Deals::Id deal_id) {
    Instance::Enact(deal_id);
    if (duration > 0) {
        if (!context.Alive(from) || !context.Alive(to) || resource == -1) return;
        context.players.at(from).BeginExportResource(resource, amount);
        context.players.at(to).BeginImportResource(resource, amount);
    } else if (context.Accumulates(resource)) {
        auto& sender = context.players.at(from);
        auto& receiver = context.players.at(to);
        sender.resources.ChangeResourceAmount(resource, Simulation::ResourceOwnership::Owned,
                                              Simulation::Deals::Negate(amount), sender.effects);
        receiver.resources.ChangeResourceAmount(resource, Simulation::ResourceOwnership::Owned,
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
void Resources::DoTurn(Simulation::Deals::Id) {
    if (IsExpired()) Revoke();
}

// Linux XP2 RVA 0x2c72c40
Resources::~Resources() {
    Revoke();
}

// Linux XP2 RVA 0x2c71d10
Instance::Instance(Simulation::Deals::Context& context) : Instance(context, -1, -1, 0, 0) {}

// Linux XP2 RVA 0x2c704a0
Gold::Gold(Simulation::Deals::Context& context) : Instance(context) {}

// Linux XP2 RVA 0x2c72b90
Resources::Resources(Simulation::Deals::Context& context) : Instance(context), resource(-1) {}

// Linux XP2 RVA 0x2c70ee0
Simulation::Deals::Id Gold::GetType() const { return type; }

// Linux XP2 RVA 0x2c73a10
Simulation::Deals::Id Resources::GetType() const { return type; }

// Linux XP2 RVA 0x2c6e4d0
bool Instance::IsBidirectional() const { return false; }

// Linux XP2 RVA 0x2c71dc0
Simulation::Deals::Int Instance::GetOtherPlayer(Simulation::Deals::Int player) const { return player == from ? to : from; }

// Linux XP2 RVA 0x2c72560
bool Instance::IsEquivalent(const Instance& other) const {
    return GetType() == other.GetType() && stored_type == other.stored_type &&
           subtype == other.subtype && enacted_turn == other.enacted_turn &&
           duration == other.duration && from == other.from && to == other.to;
}

// Linux XP2 RVA 0x2c70c70
bool Gold::IsEquivalent(const Instance& other) const {
    return Instance::IsEquivalent(other) && amount == other.amount;
}

// Linux XP2 RVA 0x2c73800
bool Resources::IsEquivalent(const Instance& other) const {
    return Instance::IsEquivalent(other) && resource == dynamic_cast<const Resources&>(other).resource &&
           (duration != 0 || parent_id == other.parent_id);
}

// Linux XP2 RVA 0x2c725e0
bool Instance::IsAssociatedWith(const Instance& other) const {
    return other.parent_id == id || parent_id == other.id;
}

// Linux XP2 RVA 0x2c71f40
Instance& Instance::Assign(const Instance& source) {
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
    parameters.Copy(source.parameters);
    return *this;
}

// Linux XP2 RVA 0x2c708b0
Gold& Gold::Assign(const Instance& source) {
    if (this != &source && GetType() == source.GetType()) {
        Instance::Assign(source);
        amount = source.amount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c73220
Resources& Resources::Assign(const Instance& source) {
    if (this != &source && GetType() == source.GetType()) {
        Instance::Assign(source);
        resource = dynamic_cast<const Resources&>(source).resource;
        amount = source.amount;
    }
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c67ee0
Instance::Instance(Simulation::Deals::Context& context) : Instance(context, -1, -1) {}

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
    std::vector<const GameCore::Diplomacy::Deal::Item::Instance*> matched;
    for (const auto& item : items) {
        const auto* match = other.FindEquivalent(*item, matched);
        if (!match) return false;
        matched.push_back(match);
    }
    return true;
}

// Linux XP2 RVA 0x2c68120
const GameCore::Diplomacy::Deal::Item::Instance* Instance::FindEquivalent(const GameCore::Diplomacy::Deal::Item::Instance& other, std::span<const GameCore::Diplomacy::Deal::Item::Instance* const> exclude) const {
    for (const auto& item : items) {
        if (std::ranges::find(exclude, item.get()) != exclude.end()) continue;
        if (item->IsEquivalent(other)) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68700
bool Instance::FindAssociatedItems(const GameCore::Diplomacy::Deal::Item::Instance& term, std::vector<GameCore::Diplomacy::Deal::Item::Instance*>& result) const {
    result.clear();
    for (const auto& item : items) {
        if (item && item.get() != &term && term.IsAssociatedWith(*item))
            result.push_back(item.get());
    }
    return !result.empty();
}

// Linux XP2 RVA 0x2c68620
bool Instance::RemoveItemByPointer(GameCore::Diplomacy::Deal::Item::Instance* term) {
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (items[i].get() != term) continue;
        std::vector<GameCore::Diplomacy::Deal::Item::Instance*> linked;
        FindAssociatedItems(*term, linked);
        RemoveItem(i);
        for (auto* other : linked) RemoveItemByPointer(other);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c684d0
bool Instance::RemoveItemByID(Simulation::Deals::Id item_id) {
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (items[i]->id != item_id) continue;
        std::vector<GameCore::Diplomacy::Deal::Item::Instance*> linked;
        FindAssociatedItems(*items[i], linked);
        RemoveItem(i);
        for (auto* other : linked) RemoveItemByPointer(other);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c68350
GameCore::Diplomacy::Deal::Item::Instance* Instance::AddItem(Simulation::Deals::Id type) {
    auto term = Manager::CreateDealItem(context, type);
    return AddItem(term);
}

// Linux XP2 RVA 0x2c67ec0
GameCore::Diplomacy::Deal::Item::Instance* Instance::AddItem(std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>& item) {
    return item ? AddItem(std::move(item)) : nullptr;
}

// The native pointer overload takes ownership of the released term.
// Linux XP2 RVA 0x2c683d0
GameCore::Diplomacy::Deal::Item::Instance* Instance::AddItem(std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>&& item) {
    if (!item) return nullptr;
    if (const auto* old = FindEquivalent(*item); old && !old->IsBidirectional())
        RemoveItemByID(old->id);
    items.push_back(std::move(item));
    GameCore::Diplomacy::Deal::Item::Instance* result = items.back().get();
    result->SetDeal(this);
    if (!result->GetID()) result->SetID(GetNextItemID());
    return result;
}

// Linux XP2 RVA 0x2c68880
Simulation::Deals::Int Instance::GetItemCount(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id value) const {
    Simulation::Deals::Int count = 0;
    for (const auto& item : items) {
        if (type != any_type && item->GetType() != type) continue;
        if ((item->from != from || item->to != to) &&
            (!item->IsBidirectional() || item->GetOtherPlayer(from) != to)) continue;
        if (value != UINT32_MAX && item->GetValueType().AsUnsigned() != value) continue;
        count = Simulation::Deals::Add(count, 1);
    }
    return count;
}

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c70980
std::unique_ptr<Gold> Gold::Create(Simulation::Deals::Context& context) {
    return std::make_unique<Gold>(context);
}

// Linux XP2 RVA 0x2c73410
std::unique_ptr<Resources> Resources::Create(Simulation::Deals::Context& context) {
    return std::make_unique<Resources>(context);
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

// Linux XP2 RVA 0x2c75cb0
PlayerDeals::PlayerDeals() = default;

// Linux XP2 RVA 0x2c75cc0
PlayerDeals::~PlayerDeals() = default;

// Linux XP2 RVA 0x2c776c0
PlayerDeals::PlayerDeals(PlayerDeals&&) noexcept = default;

// Linux XP2 RVA 0x2c77bd0
PlayerDeals& PlayerDeals::operator=(PlayerDeals&&) noexcept = default;

// Linux XP2 RVA 0x2c76320
WorkingDeal::WorkingDeal() : other(-1) {}

// Linux XP2 RVA 0x2c76330
WorkingDeal::~WorkingDeal() = default;

// Linux XP2 RVA 0x2c76ab0
WorkingDeal::WorkingDeal(WorkingDeal&&) noexcept = default;

// Linux XP2 RVA 0x2c76940
WorkingDeal& WorkingDeal::operator=(WorkingDeal&&) noexcept = default;

// Linux XP2 RVA 0x2c763d0
PlayerWorkingDeals::PlayerWorkingDeals() = default;

// Linux XP2 RVA 0x2c763e0
PlayerWorkingDeals::~PlayerWorkingDeals() = default;

// Linux XP2 RVA 0x2c76400
PlayerWorkingDeals::PlayerWorkingDeals(PlayerWorkingDeals&&) noexcept = default;

// Linux XP2 RVA 0x2c76b50
PlayerWorkingDeals& PlayerWorkingDeals::operator=(PlayerWorkingDeals&&) noexcept = default;

// Linux XP2 RVA 0x2c75f20
ItemCreator::ItemCreator(Create factory, Generate candidates, Translate conversion)
    : create(factory), generate(candidates), translate(conversion) {}

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c75f10
Simulation::Deals::Id Favor::TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value) { return value; }

// Linux XP2 RVA 0x2c75f30
Simulation::Deals::Id Gold::TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value) { return value; }

// Linux XP2 RVA 0x2c6d170
Simulation::Deals::Id Agreements::TranslateValueType(const Simulation::Deals::Context& context, Simulation::Deals::Id subtype, Simulation::Deals::Id value) {
    if (subtype != research) return value;
    if (!context.treaties) throw std::logic_error("missing treaty definitions");
    return Simulation::Deals::Id(context.treaties->TechIndex(value));
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

namespace {
template<class T>
ItemCreator Creator() {
    return {
        [](Context& c) -> std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance> { return T::Create(c); },
        T::CreatePossible,
        [](const Context& c, Id subtype, Id value) -> Id {
            if constexpr (std::is_same_v<T, GameCore::Diplomacy::Deal::Item::Agreements>) return T::TranslateValueType(c, subtype, value);
            else if constexpr (std::is_same_v<T, GameCore::Diplomacy::Deal::Item::Resources>) {
                if (!c.definitions) throw std::logic_error("missing deal resource definitions");
                return Id(T::TranslateValueType(*c.definitions, subtype, value));
            } else return T::TranslateValueType(subtype, value);
        }
    };
}

const ItemCreator* Lookup(const Context& context, Id type) {
    if (!context.registered) return nullptr;
    static const std::pair<Id, ItemCreator> creators[]{
        {GameCore::Diplomacy::Deal::Item::Favor::type, Creator<GameCore::Diplomacy::Deal::Item::Favor>()}, {GameCore::Diplomacy::Deal::Item::Gold::type, Creator<GameCore::Diplomacy::Deal::Item::Gold>()},
        {GameCore::Diplomacy::Deal::Item::Resources::type, Creator<GameCore::Diplomacy::Deal::Item::Resources>()}, {GameCore::Diplomacy::Deal::Item::Cities::type, Creator<GameCore::Diplomacy::Deal::Item::Cities>()},
        {GameCore::Diplomacy::Deal::Item::Agreements::type, Creator<GameCore::Diplomacy::Deal::Item::Agreements>()}, {GameCore::Diplomacy::Deal::Item::Captive::type, Creator<GameCore::Diplomacy::Deal::Item::Captive>()},
        {GameCore::Diplomacy::Deal::Item::GreatWork::type, Creator<GameCore::Diplomacy::Deal::Item::GreatWork>()}
    };
    for (const auto& [hash, creator] : creators)
        if (hash == type) return &creator;
    return nullptr;
}
} // namespace

}

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c73e50
void Manager::Uninitialize() {
    next_id = 1000;
    context_.registered = false;
    candidate_order_.clear();
    if (context_.sessions) context_.sessions->pending_deals.clear();
    players_.clear();
    deals_.clear();
    working_.clear();
}

// Linux XP2 RVA 0x2c73b80
void Manager::Initialize() {
    Uninitialize();
    context_.registered = true;
    // Native unsigned hash table after insertion and rehashing to eleven buckets.
    candidate_order_ = {GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Favor::type, GameCore::Diplomacy::Deal::Item::Captive::type, GameCore::Diplomacy::Deal::Item::Cities::type,
                        GameCore::Diplomacy::Deal::Item::Gold::type, GameCore::Diplomacy::Deal::Item::GreatWork::type, GameCore::Diplomacy::Deal::Item::Resources::type};
    context_.parameter_manager.RegisterKey("Value");
    context_.parameter_manager.RegisterKey("WarType");
}

// Linux XP2 RVA 0x2c73ed0
const Manager::ParameterManager& Manager::GetParameterManager() const { return context_.parameter_manager; }

// Linux XP2 RVA 0x2c73ee0
Simulation::Deals::Id Manager::GetItemValueType(const Simulation::Deals::Context& context, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) {
    const auto* entry = Simulation::Deals::Lookup(context, type);
    return entry ? entry->translate(context, subtype, value) : value;
}

// Linux XP2 RVA 0x2c745c0
std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance> Manager::CreateDealItem(Simulation::Deals::Context& context, Simulation::Deals::Id type) {
    const auto* entry = Simulation::Deals::Lookup(context, type);
    return entry ? entry->create(context) : nullptr;
}

// Linux XP2 RVA 0x2c74640
void Manager::CreatePossibleDealItems(const Instance* offer, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype,
                                      Simulation::Deals::Items& out) const {
    const auto* entry = Simulation::Deals::Lookup(context_, type);
    if (entry && entry->generate) entry->generate(*this, offer, from, to, subtype, out);
}

// Linux XP2 RVA 0x2c75270
void Manager::GetPossibleDealItems(const Instance* offer, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype,
                                   Simulation::Deals::Items& out) const {
    if (!type) return;
    if (type == Instance::any_type) {
        for (Simulation::Deals::Id key : candidate_order_) CreatePossibleDealItems(offer, from, to, key, subtype, out);
    } else CreatePossibleDealItems(offer, from, to, type, subtype, out);
}

// Linux XP2 RVA 0x2c75370
void Manager::GetPossibleDealItems(const Instance* offer, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Items& out) const {
    if (!type) return;
    if (type == Instance::any_type) {
        for (Simulation::Deals::Id key : candidate_order_) CreatePossibleDealItems(offer, from, to, key, 0, out);
    } else CreatePossibleDealItems(offer, from, to, type, 0, out);
}

// Linux XP2 RVA 0x2c75550
Simulation::Deals::Int Manager::CreateDiplomacySession(Simulation::Deals::Int action, const Instance& offer, Simulation::Deals::Int from, Simulation::Deals::Int to,
                                    GameCore::Diplomacy::Manager& sessions) const {
    using Simulation::DealMessages::Action;
    auto statement = Simulation::DealMessages::CreateDeal(from, to, offer, Simulation::DealMessages::Action(action), Simulation::DealMessages::Action::none);
    if (!sessions.RequestSession(std::move(statement)) && context_.report_session)
        context_.report_session(0x34ef1bb7, from, to, action);
    return 9;
}

// Linux XP2 RVA 0x2c74480
bool Manager::AreWorkingDealsEqual(Simulation::Deals::Int first, Simulation::Deals::Int second) {
    auto* in = GetWorkingDeal(Simulation::Deals::Direction::incoming, first, second);
    auto* out = GetWorkingDeal(Simulation::Deals::Direction::outgoing, first, second);
    return in && out && in->IsEquivalent(*out);
}

// Linux XP2 RVA 0x2c743e0
void Manager::CopyIncomingToOutgoingWorkingDeal(Simulation::Deals::Int first, Simulation::Deals::Int second) {
    auto* out = GetWorkingDeal(Simulation::Deals::Direction::outgoing, first, second);
    const auto* in = GetWorkingDeal(Simulation::Deals::Direction::incoming, first, second);
    if (out && in) out->Assign(*in);
}

// Linux XP2 RVA 0x2c682e0
Simulation::Deals::Id Instance::GetNextItemID() const {
    if (items.empty()) return 1;
    Simulation::Deals::Id highest = 1;
    for (const auto& item : items) highest = std::max(highest, item->id);
    return highest + 1;
}

// Linux XP2 RVA 0x2c68f50
const GameCore::Diplomacy::Deal::Item::Instance* Instance::GetItemByID(Simulation::Deals::Id item_id) const {
    for (const auto& item : items)
        if (item->id == item_id) return item.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c682d0
Simulation::Deals::Int Instance::GetOtherPlayer(Simulation::Deals::Int player) const {
    return player == first ? second : first;
}

// Linux XP2 RVA 0x2c69230
Simulation::Deals::Int Instance::IsValid(Data::TypedVariantMap* results) const {
    if (!context.Alive(first) || !context.Alive(second) || first == second)
        return context.Reject(results, Simulation::Deals::Reason::players);
    Simulation::Deals::Int result = 1;
    for (const auto& item : items) {
        const Simulation::Deals::Int status = item->IsValid(this, results);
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
        if (Simulation::Deals::AtWar(item) && !signaled) {
            const bool sender_started = context.treaties &&
                context.treaties->relations.StartedWarWith(item.from, item.to);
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
void Instance::DoTurn(Simulation::Deals::Int player) {
    if (!enacted) return;
    for (const auto& item : items)
        if (item->from == player) item->DoTurn(id);
    RemoveExpiredItems();
}

// Linux XP2 RVA 0x2c74350
std::unique_ptr<Instance> Manager::CreateDeal(Simulation::Deals::Int first, Simulation::Deals::Int second) const {
    return std::make_unique<Instance>(context_, first, second);
}

// Linux XP2 RVA 0x2c75b90
std::vector<Simulation::Deals::WorkingDeal>* Manager::EditPlayerWorkingDeals(Simulation::Deals::Int player) {
    if (player < 0) return nullptr;
    for (auto& [id, pairs] : working_)
        if (id == player) return &pairs;
    auto& entry = working_.emplace_back();
    entry.player = player;
    return &entry.proposals;
}

// Linux XP2 RVA 0x2c742b0
Simulation::Deals::WorkingDeal* Manager::EditPlayerWorkingDeals(Simulation::Deals::Int first, Simulation::Deals::Int second) {
    auto* pairs = EditPlayerWorkingDeals(first);
    if (!pairs) return nullptr;
    for (auto& pair : *pairs)
        if (pair.other == second) return &pair;
    auto& pair = pairs->emplace_back();
    pair.other = second;
    return &pair;
}

// Linux XP2 RVA 0x2c74210
Instance* Manager::GetWorkingDeal(Simulation::Deals::Direction direction, Simulation::Deals::Int first, Simulation::Deals::Int second) {
    if (!context_.Valid(first) || !context_.Valid(second)) return nullptr;
    auto* pair = EditPlayerWorkingDeals(first, second);
    if (!pair) return nullptr;
    auto& deal = Simulation::Deals::Slot(*pair, direction);
    if (!deal) deal = CreateDeal(first, second);
    return deal.get();
}

// Linux XP2 RVA 0x2c74420
std::unique_ptr<Instance> Manager::RemoveWorkingDeal(Simulation::Deals::Direction direction, Simulation::Deals::Int first, Simulation::Deals::Int second) {
    auto* pair = EditPlayerWorkingDeals(first, second);
    if (!pair) return {};
    return std::move(Simulation::Deals::Slot(*pair, direction));
}

// Linux XP2 RVA 0x2c74460
void Manager::ClearWorkingDeal(Simulation::Deals::Direction direction, Simulation::Deals::Int first, Simulation::Deals::Int second) {
    if (auto* deal = GetWorkingDeal(direction, first, second)) deal->ClearItems();
}

// Linux XP2 RVA 0x2c74730
Simulation::Deals::Int Manager::EnactWorkingDeal(Simulation::Deals::Int first, Simulation::Deals::Int second) {
    auto* deal = GetWorkingDeal(Simulation::Deals::Direction::outgoing, first, second);
    if (!deal) return 0;
    const Simulation::Deals::Int result = deal->IsValid();
    if (result != 1) return result;
    auto outgoing = RemoveWorkingDeal(Simulation::Deals::Direction::outgoing, first, second);
    outgoing->id = next_id++;
    AddDeal(std::move(outgoing));
    RemoveWorkingDeal(Simulation::Deals::Direction::incoming, second, first);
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
void Manager::UpdateDiploModifiers(const Instance& deal, Simulation::Deals::Int first, Simulation::Deals::Int second) {
    if (deal.FindItemByType(first, second, GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Agreements::peace)) return;
    if (!context_.evaluate_q8) return;
    const Simulation::Deals::Int a = context_.evaluate_q8(first, deal) >> 8;
    const Simulation::Deals::Int b = context_.evaluate_q8(second, deal) >> 8;
    if (a > context_.lopsided_threshold && context_.change_one_sided_value)
        context_.change_one_sided_value(second, first, a);
    if (b > context_.lopsided_threshold && context_.change_one_sided_value)
        context_.change_one_sided_value(first, second, b);
}

// Linux XP2 RVA 0x2c68c40
const GameCore::Diplomacy::Deal::Item::Instance* Instance::FindEnactedItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype) const {
    for (const auto& item : items) {
        if (item->GetType() != type || !item->IsEnacted() || item->IsExpired()) continue;
        if ((item->from != from || item->to != to) &&
            (!item->IsBidirectional() || item->GetOtherPlayer(from) != to)) continue;
        if (!subtype || item->subtype == subtype) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c754d0
const GameCore::Diplomacy::Deal::Item::Instance* Manager::FindDealItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype) const {
    for (const auto* deal : GetPlayerDeals(from))
        if (const auto* item = deal->FindEnactedItemByType(from, to, type, subtype)) return item;
    return nullptr;
}

// Linux XP2 RVA 0x2c73f70
Instance* Manager::GetDealByID(Simulation::Deals::Id deal_id) const {
    for (const auto& deal : deals_)
        if (deal && deal->id == deal_id) return deal.get();
    return nullptr;
}

// Linux XP2 RVA 0x2c73fd0
const GameCore::Diplomacy::Deal::Item::Instance* Manager::GetDealItemByID(Simulation::Deals::Id deal_id, Simulation::Deals::Id item_id) const {
    for (const auto& deal : deals_) {
        if (!deal || deal->id != deal_id) continue;
        for (const auto& item : deal->items)
            if (item && item->id == item_id) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c74090
const std::vector<Instance*>& Manager::GetPlayerDeals(Simulation::Deals::Int player) const {
    static const std::vector<Instance*> empty;
    for (const auto& [id, deals] : players_)
        if (id == player) return deals;
    return empty;
}

// Linux XP2 RVA 0x2c74150
std::vector<Instance*>* Manager::EditPlayerDeals(Simulation::Deals::Int player) {
    if (player < 0) return nullptr;
    for (auto& [id, deals] : players_)
        if (id == player) return &deals;
    auto& entry = players_.emplace_back();
    entry.player = player;
    return &entry.active;
}

// Linux XP2 RVA 0x2c740f0
bool Manager::PlayersHaveDeal(Simulation::Deals::Int first, Simulation::Deals::Int second) const {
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
void Manager::DoTurn(Simulation::Deals::Int player) {
    if (auto* list = EditPlayerDeals(player))
        for (auto* deal : *list) deal->DoTurn(player);
    RemoveExpiredDeals();
}

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::Deals {

namespace {
std::string_view ValidationKey(Reason reason) {
    switch (reason) {
    case Reason::players: return "LOC_DEAL_INVALID_PLAYER";
    case Reason::gold:
    case Reason::favor: return "LOC_DEAL_GOLD_NOT_ENOUGH_IN_TREASURY";
    case Reason::gold_per_turn: return "LOC_DEAL_GOLD_NOT_ENOUGH_YIELD";
    case Reason::resources: return "LOC_DEAL_RESOURCES_NOT_ENOUGH";
    case Reason::captive: return "LOC_DEAL_SPY_NOT_FOUND";
    case Reason::city: return "LOC_DEAL_CITY_NOT_FOUND";
    case Reason::duplicate_city: return "LOC_DEAL_CITY_DUPLICATE";
    case Reason::great_work: return "LOC_DEAL_GREAT_WORK_NOT_FOUND";
    case Reason::slots: return "LOC_DEAL_NO_SLOT_TO_RECEIVE_WORK";
    }
    throw std::logic_error("unknown deal validation reason");
}
} // namespace

Int Context::Reject(Data::TypedVariantMap* results, Reason reason, Int status) const {
    if (reject) reject(reason);
    if (!results) return status;

    // Reporting::AddString (0x2d4c7f0) creates a vector only for an absent key.
    // A previously stored non-vector survives even when validation fails.
    constexpr Id failures = 0x87150719;
    auto* value = results->FindVariant(failures);
    if (!value) {
        Data::TypedVariant messages;
        messages.type = static_cast<std::uint16_t>(Data::VariantValueType::dvt_TypedVariantVector);
        messages.flags = 0x11000000;
        messages.entries = std::make_shared<Data::TypedVariantMap>();
        value = results->SetVariant(failures, messages);
    }
    if (value->GetType() == Data::VariantValueType::dvt_TypedVariantVector && value->entries) {
        const auto key = ValidationKey(reason);
        const auto found = validation_text.find(key);
        value->entries->SetVariant(value->entries->GetSize(),
                                   found == validation_text.end() ? key.data() : found->second.c_str());
    }
    return status;
}

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c72280
void Instance::SetPossibleTableItems(Simulation::Deals::PossibleTable& row, Simulation::Deals::Int viewer) const {
    row.type = GetType();
    row.Write("Type", Simulation::Deals::Int(row.type));
    row.subtype = GetSubType();
    row.Write("SubType", Simulation::Deals::Int(row.subtype));
    row.duration = GetDuration();
    row.Write("Duration", row.duration);
    row.max_amount = GetAmount(); // Virtual slot 0x38, despite the table field's name.
    row.Write("MaxAmount", row.max_amount);
    row.reason.reset();
    row.validation_messages.clear();
    {
        // The native call passes a fresh output map for the validation reason.
        struct Restore {
            Simulation::Deals::Context& context;
            std::function<void(Simulation::Deals::Reason)> previous;
            ~Restore() { context.reject = std::move(previous); }
        } restore{context, std::move(context.reject)};
        context.reject = [&](Simulation::Deals::Reason reason) {
            row.reason = reason;
            const auto key = Simulation::Deals::ValidationKey(reason);
            row.validation_messages.push_back(row.localize ? row.localize(key, {}) : std::string(key));
        };
        row.validation_result = IsValid(nullptr);
    }
    row.valid = row.validation_result == 1;
    row.Write("IsValid", row.valid);
    row.Write("ValidationResult", row.validation_result);
    // Key 0x87150719 is absent or contains Reporting::AddString's vector.
    // GetAs<char const>() returns null for a vector, so both paths push nil.
    row.Write("ValidationReason", {});
    if (viewer != -1) {
        if (!context.desirability) throw std::logic_error("missing deal desirability binding");
        row.desirability = context.desirability(viewer, *this);
        row.Write("AiDesirability", *row.desirability);
    }
}

// Linux XP2 RVA 0x2c709f0
void Gold::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    const auto& sender = c.players.at(from);
    auto cash = Create(c);
    cash->SetPlayers(from, to);
    cash->amount = sender.treasury.GetGoldBalance() >> 8;
    out.push_back(std::move(cash));
    if (!c.gold_duration) return;
    const Simulation::Deals::Int yield = sender.treasury.GetGoldYield(sender.gold);
    const Simulation::Deals::Int maintenance = sender.treasury.CalculateTotalMaintenance(sender.gold).Value();
    const Simulation::Deals::Int net = Simulation::Deals::Add(yield, Simulation::Deals::Negate(maintenance)) >> 8;
    if (net <= 0) return;
    auto timed = Create(c);
    timed->SetPlayers(from, to);
    timed->duration = 30;
    timed->amount = net;
    out.push_back(std::move(timed));
}

// Linux XP2 RVA 0x2c72be0
void Resources::SetResource(Simulation::Deals::Int index) { SetValueType({2, Simulation::Deals::Id(index)}); }

// Linux XP2 RVA 0x2c739f0
Simulation::Deals::Int Resources::GetResource() const { return GetValueType().AsInt(); }

// Linux XP2 RVA 0x2c73480
void Resources::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.resource_duration || !c.Alive(from) || !c.Alive(to)) return;
    if (!c.definitions) throw std::logic_error("missing deal resource definitions");
    for (Simulation::Deals::Id i = 0; i < c.definitions->resources.size(); ++i) {
        if (!CanTrade(*c.definitions, i)) continue;
        const Simulation::Deals::Int available = GetRemainingResourceAmount(c, from, Simulation::Deals::Int(i), nullptr);
        if (available <= 0) continue;
        auto term = Create(c);
        term->SetPlayers(from, to);
        term->duration = c.Accumulates(Simulation::Deals::Int(i)) ? 0 : 30;
        term->SetResource(Simulation::Deals::Int(i));
        term->amount = available;
        out.push_back(std::move(term));
    }
}

// Linux XP2 RVA 0x2c736a0
void Resources::SetPossibleTableItems(Simulation::Deals::PossibleTable& row, Simulation::Deals::Int viewer) const {
    Instance::SetPossibleTableItems(row, viewer);
    row.SetForType(Simulation::Deals::Id(GetResource()));
    if (!context.definitions) throw std::logic_error("missing deal resource definitions");
    const Simulation::Deals::Int index = Simulation::TradeOperations::Resources{*context.definitions}.GetIndex(Simulation::Deals::Id(GetResource()));
    row.for_type_name.reset();
    if (index != -1) row.for_type_name = context.definitions->resources.at(index).name;
    row.WriteText("ForTypeName", row.for_type_name);
}

// Linux XP2 RVA 0x2c70ef0
bool Gold::HasPossibleValues() const { return false; }

// Linux XP2 RVA 0x2c70c50
bool Gold::HasPossibleDurations() const { return true; }

// Linux XP2 RVA 0x2c70c60
bool Gold::HasPossibleAmounts() const { return true; }

// Linux XP2 RVA 0x2c70480
bool Favor::HasPossibleValues() const { return false; }

// Linux XP2 RVA 0x2c70490
bool Favor::HasPossibleDurations() const { return false; }

// Linux XP2 RVA 0x2c70310
bool Favor::HasPossibleAmounts() const { return true; }

// Linux XP2 RVA 0x2c71ce0
bool GreatWork::HasPossibleValues() const { return false; }

// Linux XP2 RVA 0x2c71cf0
bool GreatWork::HasPossibleDurations() const { return false; }

// Linux XP2 RVA 0x2c71d00
bool GreatWork::HasPossibleAmounts() const { return true; }

// Linux XP2 RVA 0x2c6e4e0
bool Captive::HasPossibleValues() const { return true; }

// Linux XP2 RVA 0x2c6e4f0
bool Captive::HasPossibleDurations() const { return false; }

// Linux XP2 RVA 0x2c6e500
bool Captive::HasPossibleAmounts() const { return false; }

// Linux XP2 RVA 0x2c73a20
bool Resources::HasPossibleValues() const { return false; }

// Linux XP2 RVA 0x2c73a30
bool Resources::HasPossibleDurations() const { return false; }

// Linux XP2 RVA 0x2c73a40
bool Resources::HasPossibleAmounts() const { return true; }

// Linux XP2 RVA 0x2c6fe80
bool Cities::HasPossibleValues() const { return true; }

// Linux XP2 RVA 0x2c6fe90
bool Cities::HasPossibleDurations() const { return false; }

// Linux XP2 RVA 0x2c6fea0
bool Cities::HasPossibleAmounts() const { return false; }

// Linux XP2 RVA 0x2c6d3f0
bool Agreements::HasPossibleValues() const {
    return subtype == research || subtype == joint_war || subtype == third_party_war || subtype == alliance;
}

// Linux XP2 RVA 0x2c6d440
bool Agreements::HasPossibleDurations() const { return false; }

// Linux XP2 RVA 0x2c6d450
bool Agreements::HasPossibleAmounts() const { return false; }

// XP2 pending 0x2c70bf0
const char * Gold::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c70bf0: push   rbx
    0x2c70bf1: mov    rbx,rsi
    0x2c70bf4: test   rbx,rbx
    0x2c70bf7: je     2c70c0e
    0x2c70bf9: lea    rax,[rip+0x304e0e]        # 2f75a0e <typeinfo name for GameCore::Diplomacy::Deal::Item::Favor+0x9e>
    0x2c70c00: mov    rdi,rbx
    0x2c70c03: mov    rsi,rdx
    0x2c70c06: mov    rdx,rax
    0x2c70c09: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70c0e: mov    rax,rbx
    0x2c70c11: pop    rbx
    0x2c70c12: ret
    */
    ::xp2::unimplemented(0x2c70bf0);
}

// XP2 pending 0x2c70c20
const char * Gold::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c70c20: push   rbx
    0x2c70c21: mov    rbx,rsi
    0x2c70c24: test   rbx,rbx
    0x2c70c27: je     2c70c3e
    0x2c70c29: lea    rax,[rip+0x304de9]        # 2f75a19 <typeinfo name for GameCore::Diplomacy::Deal::Item::Favor+0xa9>
    0x2c70c30: mov    rdi,rbx
    0x2c70c33: mov    rsi,rdx
    0x2c70c36: mov    rdx,rax
    0x2c70c39: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70c3e: mov    rax,rbx
    0x2c70c41: pop    rbx
    0x2c70c42: ret
    */
    ::xp2::unimplemented(0x2c70c20);
}

// XP2 pending 0x2c70e10
const char * Gold::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c70e10: push   rbx
    0x2c70e11: mov    rbx,rsi
    0x2c70e14: test   rbx,rbx
    0x2c70e17: je     2c70e31
    0x2c70e19: mov    BYTE PTR [rbx],0x0
    0x2c70e1c: lea    rax,[rip+0x31b708]        # 2f8c52b <rapidjson::internal::Pow10(int)::e+0xa1b>
    0x2c70e23: mov    rdi,rbx
    0x2c70e26: mov    rsi,rdx
    0x2c70e29: mov    rdx,rax
    0x2c70e2c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70e31: mov    rax,rbx
    0x2c70e34: pop    rbx
    0x2c70e35: ret
    */
    ::xp2::unimplemented(0x2c70e10);
}

// XP2 pending 0x2c70ec0
void Gold::Destruct() {
    /* XP2 assembly
    0x2c70ec0: push   rbx
    0x2c70ec1: mov    rbx,rdi
    0x2c70ec4: call   1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    0x2c70ec9: mov    rdi,rbx
    0x2c70ecc: pop    rbx
    0x2c70ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c70ec0);
}

// XP2 pending 0x2c71d80
// XP2 pending 0x2c71da0
void Instance::Destruct() {
    /* XP2 assembly
    0x2c71d80: mov    rax,QWORD PTR [rip+0xeacad9]        # 3b1e860 <vtable for GameCore::Diplomacy::Deal::Item::Instance+0x34018>
    0x2c71d87: add    rax,0x10
    0x2c71d8b: mov    QWORD PTR [rdi],rax
    0x2c71d8e: add    rdi,0x30
    0x2c71d92: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    /* XP2 assembly
    0x2c71da0: ud2
    */
    ::xp2::unimplemented(0x2c71d80);
}

// Linux XP2 RVA 0x2c72520
const char * Instance::GetSubTypeID(char * pszBuffer, size_t) const {
    if (pszBuffer) pszBuffer[0] = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72530
const char * Instance::GetSubTypeNameID(char * pszBuffer, size_t) const {
    if (pszBuffer) pszBuffer[0] = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72540
const char * Instance::GetValueTypeID(char * pszBuffer, size_t) {
    if (pszBuffer) pszBuffer[0] = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72550
const char * Instance::GetValueTypeNameID(char * pszBuffer, size_t) {
    if (pszBuffer) pszBuffer[0] = '\0';
    return pszBuffer;
}

// XP2 pending 0x2c726a0
void Instance::MakeLoggingDescription(char * pszBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2c726a0: push   rbp
    0x2c726a1: push   r15
    0x2c726a3: push   r14
    0x2c726a5: push   r13
    0x2c726a7: push   r12
    0x2c726a9: push   rbx
    0x2c726aa: sub    rsp,0x478
    0x2c726b1: mov    r15d,edx
    0x2c726b4: mov    r12,rsi
    0x2c726b7: mov    rbx,rdi
    0x2c726ba: test   r12,r12
    0x2c726bd: je     2c728de
    0x2c726c3: test   r15d,r15d
    0x2c726c6: je     2c728de
    0x2c726cc: lea    rbp,[rsp+0xc8]
    0x2c726d4: mov    rdi,rbp
    0x2c726d7: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2c726dc: mov    rax,QWORD PTR [rbx]
    0x2c726df: mov    r14,QWORD PTR [rax+0x28]
    0x2c726e3: lea    rdi,[rsp+0x10]
    0x2c726e8: mov    rsi,rbp
    0x2c726eb: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2c726f0: lea    rdi,[rsp+0x10]
    0x2c726f5: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2c726fa: mov    rbp,rax
    0x2c726fd: lea    rdi,[rsp+0xc8]
    0x2c72705: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2c7270a: mov    rdi,rbx
    0x2c7270d: mov    rsi,rbp
    0x2c72710: mov    rdx,rax
    0x2c72713: call   r14
    0x2c72716: lea    rdi,[rsp+0x10]
    0x2c7271b: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72720: lea    rdi,[rsp+0x38]
    0x2c72725: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2c7272a: mov    rax,QWORD PTR [rbx]
    0x2c7272d: mov    r14,QWORD PTR [rax+0x68]
    0x2c72731: lea    rdi,[rsp+0x8]
    0x2c72736: lea    rsi,[rsp+0x38]
    0x2c7273b: call   1f62550 <String::Buffer<128u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2c72740: lea    rdi,[rsp+0x8]
    0x2c72745: call   1e6eff0 <String::Buffer<128u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2c7274a: mov    rbp,rax
    0x2c7274d: lea    rdi,[rsp+0x38]
    0x2c72752: call   1f070c0 <String::Buffer<128u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2c72757: mov    rdi,rbx
    0x2c7275a: mov    rsi,rbp
    0x2c7275d: mov    rdx,rax
    0x2c72760: call   r14
    0x2c72763: lea    rdi,[rsp+0x8]
    0x2c72768: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c7276d: lea    rdi,[rsp+0x158]
    0x2c72775: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2c7277a: mov    rax,QWORD PTR [rbx]
    0x2c7277d: mov    r14,QWORD PTR [rax+0xb0]
    0x2c72784: mov    rdi,rsp
    0x2c72787: lea    rsi,[rsp+0x158]
    0x2c7278f: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2c72794: mov    QWORD PTR [rsp+0x28],r12
    0x2c72799: mov    rdi,rsp
    0x2c7279c: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2c727a1: mov    rbp,rax
    0x2c727a4: lea    rdi,[rsp+0x158]
    0x2c727ac: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2c727b1: mov    rdi,rbx
    0x2c727b4: mov    rsi,rbp
    0x2c727b7: mov    rdx,rax
    0x2c727ba: call   r14
    0x2c727bd: mov    rdi,rsp
    0x2c727c0: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c727c5: lea    rdi,[rsp+0x268]
    0x2c727cd: call   1f31aa0 <String::Buffer<512u, (String::Encoding)0>::Buffer()@plt>
    0x2c727d2: mov    rdi,rbx
    0x2c727d5: call   1fb9520 <GameCore::Diplomacy::Deal::Item::Instance::GetID() const@plt>
    0x2c727da: mov    DWORD PTR [rsp+0x24],eax
    0x2c727de: mov    rdi,rbx
    0x2c727e1: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2c727e6: mov    DWORD PTR [rsp+0x20],eax
    0x2c727ea: mov    rdi,rbx
    0x2c727ed: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x2c727f2: mov    DWORD PTR [rsp+0x1c],eax
    0x2c727f6: lea    rdi,[rsp+0x158]
    0x2c727fe: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c72803: mov    QWORD PTR [rsp+0x30],rax
    0x2c72808: mov    rax,QWORD PTR [rbx]
    0x2c7280b: mov    rdi,rbx
    0x2c7280e: call   QWORD PTR [rax+0x18]
    0x2c72811: mov    r13d,eax
    0x2c72814: lea    rdi,[rsp+0xc8]
    0x2c7281c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c72821: mov    r14,rax
    0x2c72824: lea    rdi,[rsp+0x38]
    0x2c72829: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c7282e: mov    rbp,rax
    0x2c72831: mov    rax,QWORD PTR [rbx]
    0x2c72834: mov    rdi,rbx
    0x2c72837: call   QWORD PTR [rax+0x38]
    0x2c7283a: mov    r12d,eax
    0x2c7283d: mov    rdi,rbx
    0x2c72840: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2c72845: mov    ebx,eax
    0x2c72847: sub    rsp,0x8
    0x2c7284b: lea    rsi,[rip+0x30334e]        # 2f75ba0 <typeinfo name for GameCore::Diplomacy::Deal::Item::GreatWork+0x60>
    0x2c72852: lea    rdi,[rsp+0x270]
    0x2c7285a: mov    eax,0x0
    0x2c7285f: mov    edx,DWORD PTR [rsp+0x2c]
    0x2c72863: mov    ecx,DWORD PTR [rsp+0x28]
    0x2c72867: mov    r8d,DWORD PTR [rsp+0x24]
    0x2c7286c: mov    r9,QWORD PTR [rsp+0x38]
    0x2c72871: push   rbx
    0x2c72872: push   r12
    0x2c72874: push   rbp
    0x2c72875: push   r14
    0x2c72877: push   r13
    0x2c72879: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c7287e: add    rsp,0x30
    0x2c72882: lea    rdi,[rsp+0x268]
    0x2c7288a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c7288f: mov    edx,r15d
    0x2c72892: mov    rdi,QWORD PTR [rsp+0x28]
    0x2c72897: mov    rsi,rax
    0x2c7289a: call   1fa44e0 <Platform::strncpy(char*, char const*, unsigned long)@plt>
    0x2c7289f: add    r15d,0xffffffff
    0x2c728a3: mov    rax,QWORD PTR [rsp+0x28]
    0x2c728a8: mov    BYTE PTR [rax+r15*1],0x0
    0x2c728ad: lea    rdi,[rsp+0x268]
    0x2c728b5: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728ba: lea    rdi,[rsp+0x158]
    0x2c728c2: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728c7: lea    rdi,[rsp+0x38]
    0x2c728cc: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728d1: lea    rdi,[rsp+0xc8]
    0x2c728d9: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c728de: add    rsp,0x478
    0x2c728e5: pop    rbx
    0x2c728e6: pop    r12
    0x2c728e8: pop    r13
    0x2c728ea: pop    r14
    0x2c728ec: pop    r15
    0x2c728ee: pop    rbp
    0x2c728ef: ret
    0x2c728f0: mov    rbx,rax
    0x2c728f3: jmp    2c72949
    0x2c728f5: mov    rbx,rax
    0x2c728f8: mov    rdi,rsp
    0x2c728fb: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72900: jmp    2c72949
    0x2c72902: mov    rbx,rax
    0x2c72905: jmp    2c72949
    0x2c72907: mov    rbx,rax
    0x2c7290a: jmp    2c72956
    0x2c7290c: mov    rbx,rax
    0x2c7290f: lea    rdi,[rsp+0x8]
    0x2c72914: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72919: jmp    2c72956
    0x2c7291b: mov    rbx,rax
    0x2c7291e: jmp    2c72956
    0x2c72920: mov    rbx,rax
    0x2c72923: jmp    2c72960
    0x2c72925: mov    rbx,rax
    0x2c72928: lea    rdi,[rsp+0x10]
    0x2c7292d: call   1f819b0 <String::Buffer<128u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2c72932: jmp    2c72960
    0x2c72934: mov    rbx,rax
    0x2c72937: jmp    2c72960
    0x2c72939: mov    rbx,rax
    0x2c7293c: lea    rdi,[rsp+0x268]
    0x2c72944: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c72949: lea    rdi,[rsp+0x158]
    0x2c72951: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c72956: lea    rdi,[rsp+0x38]
    0x2c7295b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c72960: lea    rdi,[rsp+0xc8]
    0x2c72968: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2c7296d: mov    rdi,rbx
    0x2c72970: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c726a0);
}

// XP2 pending 0x2c72d70
void Resources::Destruct() {
    /* XP2 assembly
    0x2c72d70: push   rbx
    0x2c72d71: mov    rbx,rdi
    0x2c72d74: call   1e8f270 <GameCore::Diplomacy::Deal::Item::Resources::~Resources()@plt>
    0x2c72d79: mov    rdi,rbx
    0x2c72d7c: pop    rbx
    0x2c72d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c72d70);
}

// XP2 pending 0x2c72f50
const char * Resources::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c72f50: push   rbp
    0x2c72f51: push   r14
    0x2c72f53: push   rbx
    0x2c72f54: mov    r14,rdx
    0x2c72f57: mov    rbx,rsi
    0x2c72f5a: test   rbx,rbx
    0x2c72f5d: je     2c72fb0
    0x2c72f5f: mov    BYTE PTR [rbx],0x0
    0x2c72f62: call   1e57f20 <GameCore::Diplomacy::Deal::Item::Resources::GetResource() const@plt>
    0x2c72f67: mov    ebp,eax
    0x2c72f69: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c72f6e: mov    rdi,rax
    0x2c72f71: mov    esi,ebp
    0x2c72f73: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2c72f78: test   rax,rax
    0x2c72f7b: je     2c72f95
    0x2c72f7d: mov    rdi,rax
    0x2c72f80: call   1f7d910 <GameCore::Definition::Resource::GetResourceType() const@plt>
    0x2c72f85: mov    rdi,rbx
    0x2c72f88: mov    rsi,r14
    0x2c72f8b: mov    rdx,rax
    0x2c72f8e: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c72f93: jmp    2c72fb0
    0x2c72f95: cmp    ebp,0xffffffff
    0x2c72f98: je     2c72fb8
    0x2c72f9a: lea    rdx,[rip+0x302cb4]        # 2f75c55 <typeinfo name for GameCore::Diplomacy::Deal::Item::Instance+0x35>
    0x2c72fa1: xor    eax,eax
    0x2c72fa3: mov    rdi,rbx
    0x2c72fa6: mov    rsi,r14
    0x2c72fa9: mov    ecx,ebp
    0x2c72fab: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2c72fb0: mov    rax,rbx
    0x2c72fb3: pop    rbx
    0x2c72fb4: pop    r14
    0x2c72fb6: pop    rbp
    0x2c72fb7: ret
    0x2c72fb8: lea    rdx,[rip+0x302c8a]        # 2f75c49 <typeinfo name for GameCore::Diplomacy::Deal::Item::Instance+0x29>
    0x2c72fbf: mov    rdi,rbx
    0x2c72fc2: mov    rsi,r14
    0x2c72fc5: jmp    2c72f8e
    */
    ::xp2::unimplemented(0x2c72f50);
}

// XP2 pending 0x2c73780
const char * Resources::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c73780: push   r14
    0x2c73782: push   rbx
    0x2c73783: push   rax
    0x2c73784: mov    r14,rdx
    0x2c73787: mov    rbx,rsi
    0x2c7378a: test   rbx,rbx
    0x2c7378d: je     2c737b1
    0x2c7378f: mov    BYTE PTR [rbx],0x0
    0x2c73792: call   1e57f20 <GameCore::Diplomacy::Deal::Item::Resources::GetResource() const@plt>
    0x2c73797: mov    edi,eax
    0x2c73799: call   1e3bf90 <GameCore::Types::GetName(GameCore::ResourceTypes)@plt>
    0x2c7379e: test   rax,rax
    0x2c737a1: je     2c737b1
    0x2c737a3: mov    rdi,rbx
    0x2c737a6: mov    rsi,r14
    0x2c737a9: mov    rdx,rax
    0x2c737ac: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c737b1: mov    rax,rbx
    0x2c737b4: add    rsp,0x8
    0x2c737b8: pop    rbx
    0x2c737b9: pop    r14
    0x2c737bb: ret
    */
    ::xp2::unimplemented(0x2c73780);
}

// XP2 pending 0x2c737c0
const char * Resources::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c737c0: push   r14
    0x2c737c2: push   rbx
    0x2c737c3: push   rax
    0x2c737c4: mov    r14,rdx
    0x2c737c7: mov    rbx,rsi
    0x2c737ca: test   rbx,rbx
    0x2c737cd: je     2c737f1
    0x2c737cf: mov    BYTE PTR [rbx],0x0
    0x2c737d2: call   1e57f20 <GameCore::Diplomacy::Deal::Item::Resources::GetResource() const@plt>
    0x2c737d7: mov    edi,eax
    0x2c737d9: call   1f2a070 <GameCore::Types::GetDisplayName(GameCore::ResourceTypes)@plt>
    0x2c737de: test   rax,rax
    0x2c737e1: je     2c737f1
    0x2c737e3: mov    rdi,rbx
    0x2c737e6: mov    rsi,r14
    0x2c737e9: mov    rdx,rax
    0x2c737ec: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c737f1: mov    rax,rbx
    0x2c737f4: add    rsp,0x8
    0x2c737f8: pop    rbx
    0x2c737f9: pop    r14
    0x2c737fb: ret
    */
    ::xp2::unimplemented(0x2c737c0);
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

// XP2 pending 0x2c75ae0
void Manager::Log(const char * pszMessage) {
    /* XP2 assembly
    0x2c75ae0: push   r14
    0x2c75ae2: push   rbx
    0x2c75ae3: push   rax
    0x2c75ae4: mov    r14,rdi
    0x2c75ae7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c75aec: mov    rcx,QWORD PTR [rax]
    0x2c75aef: mov    esi,0x76893986
    0x2c75af4: mov    rdi,rax
    0x2c75af7: call   QWORD PTR [rcx+0x48]
    0x2c75afa: mov    rbx,rax
    0x2c75afd: test   rbx,rbx
    0x2c75b00: je     2c75b28
    0x2c75b02: mov    rax,QWORD PTR [rbx]
    0x2c75b05: mov    rdi,rbx
    0x2c75b08: call   QWORD PTR [rax+0x38]
    0x2c75b0b: test   al,al
    0x2c75b0d: je     2c75b28
    0x2c75b0f: mov    rax,QWORD PTR [rbx]
    0x2c75b12: mov    rax,QWORD PTR [rax+0x90]
    0x2c75b19: mov    rdi,rbx
    0x2c75b1c: mov    rsi,r14
    0x2c75b1f: add    rsp,0x8
    0x2c75b23: pop    rbx
    0x2c75b24: pop    r14
    0x2c75b26: jmp    rax
    0x2c75b28: add    rsp,0x8
    0x2c75b2c: pop    rbx
    0x2c75b2d: pop    r14
    0x2c75b2f: ret
    */
    ::xp2::unimplemented(0x2c75ae0);
}

// XP2 pending 0x2c75b30
bool Manager::IsLoggingEnabledA() {
    /* XP2 assembly
    0x2c75b30: push   rax
    0x2c75b31: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c75b36: mov    rcx,QWORD PTR [rax]
    0x2c75b39: mov    esi,0x76893986
    0x2c75b3e: mov    rdi,rax
    0x2c75b41: call   QWORD PTR [rcx+0x48]
    0x2c75b44: test   rax,rax
    0x2c75b47: je     2c75b53
    0x2c75b49: mov    rcx,QWORD PTR [rax]
    0x2c75b4c: mov    rdi,rax
    0x2c75b4f: pop    rax
    0x2c75b50: jmp    QWORD PTR [rcx+0x38]
    0x2c75b53: xor    eax,eax
    0x2c75b55: pop    rcx
    0x2c75b56: ret
    */
    ::xp2::unimplemented(0x2c75b30);
}

// XP2 pending 0x2c75b60
Manager::ILogFile * Manager::GetLogFile() {
    /* XP2 assembly
    0x2c75b60: push   rbx
    0x2c75b61: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c75b66: mov    rcx,QWORD PTR [rax]
    0x2c75b69: mov    esi,0x76893986
    0x2c75b6e: mov    rdi,rax
    0x2c75b71: call   QWORD PTR [rcx+0x48]
    0x2c75b74: mov    rbx,rax
    0x2c75b77: test   rbx,rbx
    0x2c75b7a: je     2c75b89
    0x2c75b7c: mov    rax,QWORD PTR [rbx]
    0x2c75b7f: mov    rdi,rbx
    0x2c75b82: call   QWORD PTR [rax+0x38]
    0x2c75b85: test   al,al
    0x2c75b87: jne    2c75b8b
    0x2c75b89: xor    ebx,ebx
    0x2c75b8b: mov    rax,rbx
    0x2c75b8e: pop    rbx
    0x2c75b8f: ret
    */
    ::xp2::unimplemented(0x2c75b60);
}

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::Deals {

void PossibleTable::Write(std::string_view key, Field value) const {
    if (set_field) set_field(key, value);
}

void PossibleTable::WriteText(std::string_view key, const Text& value) const {
    Write(key, value ? Field{std::string_view{*value}} : Field{});
}

void PossibleTable::SetForType(Id value) {
    for_type = value;
    Write("ForType", Int(value));
}

} // namespace Simulation::Deals

namespace GameCore::Diplomacy::Deal::Item {

bool Instance::HasPossibleValues() const { return false; }

bool Instance::HasPossibleDurations() const { return false; }

bool Instance::HasPossibleAmounts() const { return false; }

Instance::Instance(Simulation::Deals::Context& context, Simulation::Deals::Int from, Simulation::Deals::Int to,
        Simulation::Deals::Int duration, Simulation::Deals::Int amount)
    : context(context), from(from), to(to), duration(duration), amount(amount) {}

Simulation::Deals::Id Instance::GetType() const { return 0; }

Resources::Resources(Simulation::Deals::Context& context, Simulation::Deals::Int from, Simulation::Deals::Int to,
        Simulation::Deals::Int duration, Simulation::Deals::Int amount, Simulation::Deals::Int resource)
    : Instance(context, from, to, duration, amount), resource(resource) {}

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

Instance::Instance(Simulation::Deals::Context& context, Simulation::Deals::Int first, Simulation::Deals::Int second)
    : context(context), first(first), second(second) {}

Manager::Manager(Simulation::Deals::Context& context) : context_(context) { Initialize(); }

Simulation::Deals::Id Manager::GetItemValueType(Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) const {
    return GetItemValueType(context_, type, subtype, value);
}

Simulation::Deals::Context& Manager::GetContext() const { return context_; }

} // namespace GameCore::Diplomacy::Deal

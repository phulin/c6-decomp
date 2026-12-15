#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Deals {
namespace wire = MessageStream;
namespace {

template<typename T>
T& Require(T* binding) {
    if (!binding) throw std::logic_error("missing deal manager binding");
    return *binding;
}

} // namespace

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6feb0
Favor::Favor(Simulation::Deals::Context& context) : Instance(context) {}

// Linux XP2 RVA 0x2c70150
std::unique_ptr<Favor> Favor::Create(Simulation::Deals::Context& context) {
    return std::make_unique<Favor>(context);
}

// Linux XP2 RVA 0x2c70470
Simulation::Deals::Id Favor::GetType() const { return type; }

// Linux XP2 RVA 0x2c70080
Favor& Favor::Assign(const Instance& source) {
    if (this != &source && GetType() == source.GetType()) {
        Instance::Assign(source);
        amount = source.amount;
    }
    return *this;
}

// Linux XP2 RVA 0x2c70320
bool Favor::IsEquivalent(const Instance& other) const {
    return Instance::IsEquivalent(other) && amount == other.amount;
}

// Linux XP2 RVA 0x2c703c0
Simulation::Deals::Int Favor::GetMaxAmount() const {
    return context.Valid(from) ? Simulation::Deals::Require(context.players.at(from).congress).favor : 0;
}

// Linux XP2 RVA 0x2c6fff0
Simulation::Deals::Int Favor::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    if (Instance::IsValid(proposal, results) == 1 && GetMaxAmount() < amount)
        return context.Reject(results, Simulation::Deals::Reason::favor);
    return 1;
}

// Linux XP2 RVA 0x2c6ff10
void Favor::DoTransfer() {
    if (!context.Alive(from) || !context.Alive(to)) return;
    auto& sender = context.players.at(from);
    auto& debit = Simulation::Deals::Require(sender.congress);
    auto& credit = Simulation::Deals::Require(context.players.at(to).congress);
    const Simulation::Deals::Int payment = std::min(amount, debit.favor);
    debit.ChangeDiplomaticFavor(Simulation::Deals::Int(0u - Simulation::Deals::Id(payment)), 11);
    credit.ChangeDiplomaticFavor(payment, 11);
    sender.traded_favor = Simulation::Deals::Int(Simulation::Deals::Id(sender.traded_favor) + Simulation::Deals::Id(payment));
}

// Linux XP2 RVA 0x2c6fef0
void Favor::Enact(Simulation::Deals::Id deal_id) {
    Instance::Enact(deal_id);
    DoTransfer();
}

// Linux XP2 RVA 0x2c6fee0
void Favor::DoTurn(Simulation::Deals::Id) {}

// Linux XP2 RVA 0x2c70110
void Favor::Write(std::ostream& out) const {
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 1);
    Simulation::MessageStream::Write(out, amount);
}

// Linux XP2 RVA 0x2c700d0
void Favor::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, amount);
}

// Linux XP2 RVA 0x2c6dba0
Captive::Captive(Simulation::Deals::Context& context) : Instance(context) { SetCapturedSpyIndex(-1); }

// Linux XP2 RVA 0x2c6e090
std::unique_ptr<Captive> Captive::Create(Simulation::Deals::Context& context) {
    return std::make_unique<Captive>(context);
}

// Linux XP2 RVA 0x2c6e4c0
Simulation::Deals::Id Captive::GetType() const { return type; }

// Linux XP2 RVA 0x2c6dbf0
void Captive::SetCapturedSpyIndex(Simulation::Deals::Int name) {
    parameters[value_key] = {2, Simulation::Deals::Id(name)};
}

// Linux XP2 RVA 0x2c6e490
Simulation::Deals::Int Captive::GetCapturedSpyIndex() const { return GetValueType().AsInt(); }

// Linux XP2 RVA 0x2c6df50
Captive& Captive::Assign(const Instance& source) {
    if (this != &source && GetType() == source.GetType()) Instance::Assign(source);
    return *this;
}

// Linux XP2 RVA 0x2c6df90
bool Captive::IsEquivalent(const Instance& other) const {
    return Instance::IsEquivalent(other) &&
           GetCapturedSpyIndex() == static_cast<const Captive&>(other).GetCapturedSpyIndex();
}

// Linux XP2 RVA 0x2c6de20
Simulation::Deals::Int Captive::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    if (Instance::IsValid(proposal, results) == 1) {
        for (const auto& spy : Simulation::Deals::Require(context.players.at(from).captivity).spies)
            if (spy.m_iNameIndex == GetCapturedSpyIndex() && spy.m_eOwningPlayer == GameCore::PlayerTypes(to)) return 1;
    }
    return context.Reject(results, Simulation::Deals::Reason::captive);
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

// Linux XP2 RVA 0x2af29b0
void RemoveOffMapSpy(GameCore::Player::Espionage& player, const GameCore::Player::OffMapSpy& returning) {
    std::erase_if(player.off_map, [name = returning.m_iNameIndex](const auto& spy) { return name == spy.m_iNameIndex; });
}

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6dc90
void Captive::Enact(Simulation::Deals::Id deal_id) {
    Instance::Enact(deal_id);
    if (!context.Alive(from) || !context.Alive(to) || GetCapturedSpyIndex() == -1) return;
    auto& prison = Simulation::Deals::Require(context.players.at(from).captivity);
    auto& receiver = Simulation::Deals::Require(context.players.at(to).espionage);
    const auto* spy = prison.GetCapturedSpy(to, GetCapturedSpyIndex());
    const auto home = receiver.capital();
    if (!spy || !home) return;
    GameCore::Player::OffMapSpy returning;
    returning.m_eUnitTypeHash = spy->m_eUnitTypeHash;
    returning.m_iNameIndex = spy->m_iNameIndex;
    returning.m_iLevel = spy->m_iLevel;
    returning.m_ePromotions = spy->m_ePromotions;
    returning.m_kReturnLocation = *home;
    returning.m_aiController = UINT32_MAX;
    receiver.AddReturningSpy(returning);
    Simulation::Deals::RemoveOffMapSpy(receiver, returning);
    prison.RemoveCapturedSpy(to, returning.m_iNameIndex);
    SetCapturedSpyIndex(-1);
}

// Linux XP2 RVA 0x2c6dc80
void Captive::DoTurn(Simulation::Deals::Id) {}

// Linux XP2 RVA 0x2c6e070
void Captive::Write(std::ostream& out) const {
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 2);
}

// Linux XP2 RVA 0x2c6dfe0
void Captive::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    if (version == 1 && context.Valid(from)) {
        const auto& spies = Simulation::Deals::Require(context.players.at(from).captivity).spies;
        const Simulation::Deals::Id index = Simulation::Deals::Id(GetCapturedSpyIndex());
        SetCapturedSpyIndex(index < spies.size() ? spies[index].m_iNameIndex : -1);
    }
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

// Linux XP2 RVA 0x2866b00
bool IsInCity(const Relics::Buildings& city, Int work) {
    for (const auto& row : city.works)
        for (const auto& slot : row.slots)
            if (slot.work == work) return true;
    return false;
}

// Linux XP2 RVA 0x2a7c160
bool HasSlotsForGreatWorks(const Relics::Player& player, std::span<const Int> incoming,
                          std::span<const Int> outgoing, Int candidate) {
    std::vector<Relics::Slot> available;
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
bool ReceiveGreatWork(Relics::Player& player, Int work) {
    for (auto& city : player.cities) {
        if (!city.CanAddGreatWork(work, player.culture)) continue;
        city.AddGreatWork(work, player.culture);
        return true;
    }
    return false;
}

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71060
GreatWork::GreatWork(Simulation::Deals::Context& context) : Instance(context) { SetGreatWorkIndex(-1); }

// Linux XP2 RVA 0x2c71780
std::unique_ptr<GreatWork> GreatWork::Create(Simulation::Deals::Context& context) {
    return std::make_unique<GreatWork>(context);
}

// Linux XP2 RVA 0x2c71cd0
Simulation::Deals::Id GreatWork::GetType() const { return type; }

// Linux XP2 RVA 0x2c710b0
void GreatWork::SetGreatWorkIndex(Simulation::Deals::Int work) {
    parameters[value_key] = {2, Simulation::Deals::Id(work)};
}

// Linux XP2 RVA 0x2c71c60
Simulation::Deals::Int GreatWork::GetGreatWorkIndex() const { return GetValueType().AsInt(); }

// Linux XP2 RVA 0x2c716b0
GreatWork& GreatWork::Assign(const Instance& source) {
    if (this != &source && GetType() == source.GetType()) Instance::Assign(source);
    return *this;
}

// Linux XP2 RVA 0x2c716f0
bool GreatWork::IsEquivalent(const Instance& other) const {
    return Instance::IsEquivalent(other) &&
           GetGreatWorkIndex() == static_cast<const GreatWork&>(other).GetGreatWorkIndex();
}

// Linux XP2 RVA 0x2c71350
Simulation::Deals::Int GreatWork::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    if (Instance::IsValid(proposal, results) != 1) return 1;
    const auto& sender = Simulation::Deals::Require(context.players.at(from).culture);
    const Simulation::Deals::Int work = GetGreatWorkIndex();
    if (std::ranges::none_of(sender.cities, [work](const auto& city) { return Simulation::Deals::IsInCity(city, work); }))
        return context.Reject(results, Simulation::Deals::Reason::great_work);
    if (GetParentType() == Cities::type) return 1;
    std::vector<Simulation::Deals::Int> incoming, outgoing;
    if (proposal) {
        for (const auto& item : proposal->items) {
            if (item->GetType() != type || item->IsEquivalent(*this)) continue;
            (item->to == to ? incoming : outgoing).push_back(item->GetValueType().AsInt());
        }
    }
    if (Simulation::Deals::HasSlotsForGreatWorks(Simulation::Deals::Require(context.players.at(to).culture), incoming, outgoing, work))
        return 1;
    return context.Reject(results, Simulation::Deals::Reason::slots, 2);
}

// Linux XP2 RVA 0x2c71150
void GreatWork::Enact(Simulation::Deals::Id deal_id) {
    Instance::Enact(deal_id);
    if (GetParentType() == Cities::type || !context.Alive(from) || !context.Alive(to)) return;
    const Simulation::Deals::Int work = GetGreatWorkIndex();
    if (work == -1) return;
    auto& sender = Simulation::Deals::Require(context.players.at(from).culture);
    for (auto& city : sender.cities) {
        if (!Simulation::Deals::IsInCity(city, work)) continue;
        Simulation::SpyOperations::RemoveGreatWork(city, work, sender.culture);
        if (!Simulation::Deals::ReceiveGreatWork(Simulation::Deals::Require(context.players.at(to).culture), work)) retry = work;
        break;
    }
    SetGreatWorkIndex(-1);
}

// Linux XP2 RVA 0x2c71300
void GreatWork::PostEnact(Simulation::Deals::Id deal_id) {
    Instance::PostEnact(deal_id);
    if (GetParentType() != Cities::type && retry != -1)
        Simulation::Deals::ReceiveGreatWork(Simulation::Deals::Require(context.players.at(to).culture), retry);
}

// Linux XP2 RVA 0x2c71140
void GreatWork::DoTurn(Simulation::Deals::Id) {}

// Linux XP2 RVA 0x2c71760
void GreatWork::Write(std::ostream& out) const {
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 1);
}

// Linux XP2 RVA 0x2c71740
void GreatWork::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
}

// Linux XP2 RVA 0x2c6e510
Cities::Cities(Simulation::Deals::Context& context) : Instance(context) { SetCityID(UINT32_MAX); }

// Linux XP2 RVA 0x2c6ed00
std::unique_ptr<Cities> Cities::Create(Simulation::Deals::Context& context) {
    return std::make_unique<Cities>(context);
}

// Linux XP2 RVA 0x2c6fe70
Simulation::Deals::Id Cities::GetType() const { return type; }

// Linux XP2 RVA 0x2c6e560
void Cities::SetCityID(Simulation::Deals::Id city) { parameters[value_key] = {3, city}; }

// Linux XP2 RVA 0x2c6fe40
Simulation::Deals::Id Cities::GetCityID() const { return GetValueType().AsUnsigned(); }

// Linux XP2 RVA 0x2c6f660
Simulation::WorkerCityID Cities::GetCityComponentID() const {
    if ((subtype == 0 || subtype == 2) && context.Valid(from)) return {from, GetCityID()};
    if (subtype == cede && context.Valid(to)) return {to, GetCityID()};
    return {-1, UINT32_MAX};
}

// Linux XP2 RVA 0x2c6ea00
const GameCore::City::Instance* Cities::GetCity() const {
    const auto key = GetCityComponentID();
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    return Simulation::Deals::Require(context.city_trade).world.Find(key);
}

// Linux XP2 RVA 0x2c6e8d0
GameCore::City::Instance* Cities::EditCity() {
    const auto key = GetCityComponentID();
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    return Simulation::Deals::Require(context.city_trade).world.Find(key);
}

// Linux XP2 RVA 0x2c6ec80
Cities& Cities::Assign(const Instance& source) {
    if (this != &source && GetType() == source.GetType()) Instance::Assign(source);
    return *this;
}

// Linux XP2 RVA 0x2c6f600
bool Cities::IsEquivalent(const Instance& other) const {
    return GetType() == other.GetType() &&
           GetCityComponentID() == static_cast<const Cities&>(other).GetCityComponentID();
}

// Linux XP2 RVA 0x2c6eaa0
Simulation::Deals::Int Cities::IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results) const {
    const Simulation::Deals::Int status = Instance::IsValid(proposal, results);
    if (status != 1) return status;
    const auto* city = GetCity();
    if (!city) return context.Reject(results, Simulation::Deals::Reason::city);
    if (Simulation::CityTransfer::IsOriginalCapital(*city) && !context.city_trade->world.IsOccupied(*city, true) &&
        context.players.at(Simulation::CityTransfer::GetOriginalOwner(*city)).major) return 0;
    if (subtype == cede && Simulation::CityTransfer::GetOwnerBeforeOccupation(*city) != from) return 0;
    if (proposal) {
        for (const auto& term : proposal->items)
            if (term.get() != this && term->GetType() == type &&
                static_cast<const Cities&>(*term).GetCity() == city)
                return context.Reject(results, Simulation::Deals::Reason::duplicate_city);
    }
    return 1;
}

// Linux XP2 RVA 0x2c6e600
void Cities::Enact(Simulation::Deals::Id deal_id) {
    Instance::Enact(deal_id);
    if (!context.Alive(from) || !context.Alive(to)) return;
    auto* city = EditCity();
    if (!city) return;
    auto& trade = *context.city_trade;
    auto& world = trade.world;
    if (subtype == cede) {
        world.SetOccupied(*city, false);
        world.cities.grants.game.GetSignals().city_ceded.Emit(from, city);
        if (trade.ceded) trade.ceded(from, *city);
        return;
    }
    const auto& majors = world.cities.grants.game.lists.majors;
    std::array<Simulation::Deals::Int, 64> penalties{};
    for (Simulation::Deals::Int player : majors)
        penalties.at(player) = trade.penalty ? trade.penalty(*city, player) : Simulation::Diplomacy::GetLastWarmongerPenalty(*city, player);

    const bool conquered = city->key.owner != Simulation::CityTransfer::GetOriginalOwner(*city) ||
                           city->key.owner != Simulation::CityTransfer::GetOwnerBeforeOccupation(*city);
    city = world.Transfer(*city, to, Simulation::CityTransfer::rejected);
    if (!city) throw std::logic_error("city deal transfer failed");
    if (conquered) {
        world.state(*city).activation.SetJustConqueredFrom(from);
        if (world.effects.notify) world.effects.notify(to, 0xdac0133b, *city);
    }
    const auto set_penalty = [&](Simulation::Deals::Int player, Simulation::Deals::Int amount) {
        Simulation::Diplomacy::SetLastWarmongerPenalty(*city, player, amount);
        if (trade.set_penalty) trade.set_penalty(*city, player, amount);
    };
    for (Simulation::Deals::Int player : majors) set_penalty(player, penalties.at(player));
    if (world.effects.placement) world.effects.placement(city->key, 5);
    world.cities.grants.game.GetSignals().city_returned.Emit(from, city);
    if (trade.transferred) trade.transferred(from, *city);
    for (Simulation::Deals::Int player : majors) set_penalty(player, 0);
    SetCityID(UINT32_MAX);
}

// Linux XP2 RVA 0x2c6e5f0
void Cities::DoTurn(Simulation::Deals::Id) {}

// Linux XP2 RVA 0x2c6f700
void Cities::OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance& owner) {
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
bool Cities::ValidateAssociated(Instance& child) const {
    if (child.parent_id != id) return false;
    child.locked = true;
    return true;
}

// Linux XP2 RVA 0x2c73650
bool Resources::CanTrade(const GameCore::AI::ValueManager& definitions, Simulation::Deals::Id resource) {
    const Simulation::Deals::Int index = Simulation::TradeOperations::Resources{definitions}.GetIndex(resource);
    if (index == -1) return false;
    const auto kind = definitions.resources.at(index).class_hash;
    return kind == 0xa9f06a65 || kind == 0xc163880a;
}

// Linux XP2 RVA 0x2c6fa20
void Cities::MakeAssociated(std::vector<std::unique_ptr<Instance>>& result) const {
    if (subtype == cede) return;
    const auto& trade = Simulation::Deals::Require(context.city_trade);
    const Simulation::WorkerCityID key{from, GetCityID()};
    for (const auto& [resource, amount] : trade.extraction(key)) {
        if (!Resources::CanTrade(Simulation::Deals::Require(context.definitions), Simulation::Deals::Id(resource))) continue;
        auto term = GameCore::Diplomacy::Deal::Manager::CreateDealItem(context, Resources::type);
        term->from = from;
        term->to = to;
        term->locked = true;
        term->parent_id = id;
        static_cast<Resources&>(*term).resource = resource;
        term->amount = amount;
        ValidateAssociated(*term);
        result.push_back(std::move(term));
    }
    for (Simulation::Deals::Int work : trade.works(key)) {
        auto term = GameCore::Diplomacy::Deal::Manager::CreateDealItem(context, GreatWork::type);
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
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 1);
}

// Linux XP2 RVA 0x2c6ecc0
void Cities::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
}

// Linux XP2 RVA 0x2c701c0
void Favor::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    auto term = Create(c);
    term->SetPlayers(from, to);
    term->amount = Simulation::Deals::Require(c.players.at(from).congress).favor;
    out.push_back(std::move(term));
}

// Linux XP2 RVA 0x2c6e100
void Captive::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    for (const auto& spy : Simulation::Deals::Require(c.players.at(from).captivity).spies) {
        if (spy.m_eOwningPlayer != GameCore::PlayerTypes(to)) continue;
        auto term = Create(c);
        term->SetPlayers(from, to);
        term->SetCapturedSpyIndex(spy.m_iNameIndex);
        out.push_back(std::move(term));
    }
}

// Linux XP2 RVA 0x2c6e250
void Captive::SetPossibleTableItems(Simulation::Deals::PossibleTable& row, Simulation::Deals::Int viewer) const {
    Instance::SetPossibleTableItems(row, viewer);
    row.SetForType(Simulation::Deals::Id(GetCapturedSpyIndex()));
    row.for_type_name.reset();
    if (context.Valid(from)) {
        const auto& prison = Simulation::Deals::Require(context.players.at(from).captivity);
        const auto* spy = prison.GetCapturedSpy(to, GetCapturedSpyIndex());
        if (spy && spy->m_iNameIndex != -1) row.for_type_name = row.citizen_name(to, spy->m_iNameIndex);
    }
    row.WriteText("ForTypeName", row.for_type_name);
}

// Linux XP2 RVA 0x2c717f0
void GreatWork::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    for (const auto& city : Simulation::Deals::Require(c.players.at(from).culture).cities) {
        for (const auto& building : city.works) {
            for (const auto& slot : building.slots) {
                if (slot.work == -1) continue;
                auto term = Create(c);
                term->SetPlayers(from, to);
                term->SetGreatWorkIndex(slot.work);
                out.push_back(std::move(term));
            }
        }
    }
}

// Linux XP2 RVA 0x2c71a30
void GreatWork::SetPossibleTableItems(Simulation::Deals::PossibleTable& row, Simulation::Deals::Int viewer) const {
    Instance::SetPossibleTableItems(row, viewer);
    row.SetForType(Simulation::Deals::Id(GetGreatWorkIndex()));
    const auto& culture = row.culture ? *row.culture : Simulation::Deals::Require(context.players.at(from).culture).culture;
    const Simulation::Deals::Int definition = culture.works.at(GetGreatWorkIndex()).type;
    row.for_type_name.reset();
    if (definition != -1) row.for_type_name = row.work_name(definition);
    row.WriteText("ForTypeName", row.for_type_name);
    row.description_id = definition;
    row.Write("ForTypeDescriptionID", definition);
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

namespace {
bool Damaged(const DistrictWork& district, bool center) {
    if (const auto* combat = district.combat) {
        return (center || combat->garrison_max > 0) &&
               (combat->GetDamage(TurnDistrict::garrison) > 0 || combat->GetDamage(TurnDistrict::outer) > 0);
    }
    const auto* defenses = district.defenses;
    return defenses && (center || defenses->GetMaxDamage(Defense::garrison, 0) > 0) &&
           (defenses->GetDamage(Defense::garrison) > 0 || defenses->GetDamage(Defense::outer) > 0);
}
} // namespace

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6ed70
void Cities::CreatePossible(const GameCore::Diplomacy::Deal::Manager& manager, const GameCore::Diplomacy::Deal::Instance* proposal, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id, Simulation::Deals::Items& out) {
    auto& c = manager.GetContext();
    if (!c.Alive(from) || !c.Alive(to)) return;
    auto& trade = Simulation::Deals::Require(c.city_trade);
    auto& world = trade.world;
    const auto* peace = proposal ? proposal->FindItemByType(from, to, Agreements::type, Agreements::peace)
                                 : nullptr;
    const bool locked_peace = peace && peace->IsLocked();
    const auto append = [&](const GameCore::City::Instance& city, Simulation::Deals::Id subtype) {
        auto term = Create(c);
        term->SetPlayers(from, to);
        term->SetCityID(city.GetID());
        term->SetSubType(subtype);
        out.push_back(std::move(term));
    };
    const auto& roster = world.cities.grants.game.players;
    for (Simulation::Deals::Id key : roster.at(from).city_order) {
        const auto& city = world.cities.players.at(from).cities.at(key);
        if (trade.delayed_death && trade.delayed_death(city)) continue;
        const auto& states = world.states.at(from);
        const auto existing = states.find(key);
        const Simulation::CityTransfer::State empty;
        const auto& state = existing == states.end() ? empty : existing->second;
        if (state.IsTransferring()) continue;
        const auto* districts = city.GetDistricts().production;
        if (!districts || !districts->GetNumDistricts(false, false, false, false, false)) continue;
        const auto* center = city.GetDistrict();
        bool damaged = center && (center->combat || center->defenses)
            ? Simulation::Deals::Damaged(*center, true) : state.garrison_damage > 0 || state.outer_damage > 0;
        if (!damaged) {
            for (const auto* district : districts->districts) {
                if (!district || district == center || district->GetType() == districts->center) continue;
                damaged |= Simulation::Deals::Damaged(*district, false);
            }
        }
        const bool occupied = world.IsOccupied(city, true);
        const bool previous = Simulation::CityTransfer::GetOwnerBeforeOccupation(city) == to;
        if (city.IsCapital() && !(occupied && previous)) continue;
        if (((damaged && !locked_peace) || occupied) && !previous) continue;
        append(city, 2);
    }
    for (Simulation::Deals::Id key : roster.at(to).city_order) {
        const auto& city = world.cities.players.at(to).cities.at(key);
        if (world.IsOccupied(city, true) && Simulation::CityTransfer::GetOwnerBeforeOccupation(city) == from)
            append(city, cede);
    }
}

// Linux XP2 RVA 0x2c6f270
void Cities::SetPossibleTableItems(Simulation::Deals::PossibleTable& row, Simulation::Deals::Int viewer) const {
    if (!context.Valid(from) || !context.Valid(to)) return;
    const auto* city = GetCity();
    if (!city) return;
    Instance::SetPossibleTableItems(row, viewer);
    row.SetForType(GetCityID());

    std::string name, tooltip;
    const auto format = [&](std::string_view label, std::string_view hint) {
        const std::string_view args[]{city->name};
        name = row.localize(label, args);
        const auto leader = row.leader_name(to);
        const std::string_view tooltip_args[]{city->name, leader};
        tooltip = row.localize(hint, tooltip_args);
    };
    if (GetSubType() == 0 || GetSubType() == 2) {
        if (context.city_trade->world.IsOccupied(*city, true))
            format("LOC_DIPLOMACY_DEAL_RETURN_CITY", "LOC_DIPLOMACY_DEAL_RETURN_CITY_TOOLTIP");
        else
            name = city->name;
    } else if (GetSubType() == cede) {
        format("LOC_DIPLOMACY_DEAL_CEDE_CITY", "LOC_DIPLOMACY_DEAL_CEDE_CITY_TOOLTIP");
    }
    row.for_type_name = name.empty() ? std::nullopt : Simulation::Deals::PossibleTable::Text{std::move(name)};
    row.WriteText("ForTypeName", row.for_type_name);
    row.tooltip = tooltip.empty() ? std::nullopt : Simulation::Deals::PossibleTable::Text{std::move(tooltip)};
    row.WriteText("ForTypeNameToolTip", row.tooltip);
}

// XP2 pending 0x2c6dc50
// XP2 pending 0x2c6dc60
void Captive::Destruct() {
    /* XP2 assembly
    0x2c6dc50: jmp    1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2c6dc60: push   rbx
    0x2c6dc61: mov    rbx,rdi
    0x2c6dc64: call   1ebc2b0 <GameCore::Diplomacy::Deal::Item::Captive::~Captive()@plt>
    0x2c6dc69: mov    rdi,rbx
    0x2c6dc6c: pop    rbx
    0x2c6dc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c6dc50);
}

// XP2 pending 0x2c6e390
const char * Captive::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6e390: push   rbp
    0x2c6e391: push   r15
    0x2c6e393: push   r14
    0x2c6e395: push   r12
    0x2c6e397: push   rbx
    0x2c6e398: mov    r14,rdx
    0x2c6e39b: mov    rbx,rsi
    0x2c6e39e: mov    r15,rdi
    0x2c6e3a1: test   rbx,rbx
    0x2c6e3a4: je     2c6e435
    0x2c6e3aa: mov    BYTE PTR [rbx],0x0
    0x2c6e3ad: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6e3b2: mov    esi,DWORD PTR [r15+0x28]
    0x2c6e3b6: mov    rdi,rax
    0x2c6e3b9: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6e3be: test   al,al
    0x2c6e3c0: je     2c6e435
    0x2c6e3c2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6e3c7: mov    esi,DWORD PTR [r15+0x28]
    0x2c6e3cb: mov    rdi,rax
    0x2c6e3ce: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c6e3d3: mov    rdi,rax
    0x2c6e3d6: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x2c6e3db: mov    rbp,rax
    0x2c6e3de: mov    r12d,DWORD PTR [r15+0x2c]
    0x2c6e3e2: mov    rdi,r15
    0x2c6e3e5: call   1f28e20 <GameCore::Diplomacy::Deal::Item::Captive::GetCapturedSpyIndex() const@plt>
    0x2c6e3ea: mov    rdi,rbp
    0x2c6e3ed: mov    esi,r12d
    0x2c6e3f0: mov    edx,eax
    0x2c6e3f2: call   1e0aef0 <GameCore::Player::Espionage::GetCapturedSpy(GameCore::PlayerTypes, int) const@plt>
    0x2c6e3f7: test   rax,rax
    0x2c6e3fa: je     2c6e435
    0x2c6e3fc: mov    ebp,DWORD PTR [rax+0x8]
    0x2c6e3ff: cmp    ebp,0xffffffff
    0x2c6e402: je     2c6e435
    0x2c6e404: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6e409: mov    esi,DWORD PTR [r15+0x2c]
    0x2c6e40d: mov    rdi,rax
    0x2c6e410: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c6e415: mov    rdi,rax
    0x2c6e418: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x2c6e41d: mov    rdi,rax
    0x2c6e420: mov    esi,ebp
    0x2c6e422: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x2c6e427: mov    rdi,rbx
    0x2c6e42a: mov    rsi,r14
    0x2c6e42d: mov    rdx,rax
    0x2c6e430: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6e435: mov    rax,rbx
    0x2c6e438: pop    rbx
    0x2c6e439: pop    r12
    0x2c6e43b: pop    r14
    0x2c6e43d: pop    r15
    0x2c6e43f: pop    rbp
    0x2c6e440: ret
    */
    ::xp2::unimplemented(0x2c6e390);
}

// XP2 pending 0x2c6e450
const char * Captive::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6e450: mov    rax,QWORD PTR [rdi]
    0x2c6e453: mov    rax,QWORD PTR [rax+0x68]
    0x2c6e457: jmp    rax
    */
    ::xp2::unimplemented(0x2c6e450);
}

// XP2 pending 0x2c6e460
const char * Captive::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6e460: push   rbx
    0x2c6e461: mov    rbx,rsi
    0x2c6e464: test   rbx,rbx
    0x2c6e467: je     2c6e481
    0x2c6e469: mov    BYTE PTR [rbx],0x0
    0x2c6e46c: lea    rax,[rip+0x30729c]        # 2f7570f <typeinfo name for GameCore::Diplomacy::Deal::Item::Agreements+0x9f>
    0x2c6e473: mov    rdi,rbx
    0x2c6e476: mov    rsi,rdx
    0x2c6e479: mov    rdx,rax
    0x2c6e47c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6e481: mov    rax,rbx
    0x2c6e484: pop    rbx
    0x2c6e485: ret
    */
    ::xp2::unimplemented(0x2c6e460);
}

// XP2 pending 0x2c6e5c0
// XP2 pending 0x2c6e5d0
void Cities::Destruct() {
    /* XP2 assembly
    0x2c6e5c0: jmp    1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2c6e5d0: push   rbx
    0x2c6e5d1: mov    rbx,rdi
    0x2c6e5d4: call   1f6bf40 <GameCore::Diplomacy::Deal::Item::Cities::~Cities()@plt>
    0x2c6e5d9: mov    rdi,rbx
    0x2c6e5dc: pop    rbx
    0x2c6e5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c6e5c0);
}

// XP2 pending 0x2c6e970
const char * Cities::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c6e970: push   r15
    0x2c6e972: push   r14
    0x2c6e974: push   r12
    0x2c6e976: push   rbx
    0x2c6e977: push   rax
    0x2c6e978: mov    r14,rdx
    0x2c6e97b: mov    rbx,rsi
    0x2c6e97e: mov    r15,rdi
    0x2c6e981: test   rbx,rbx
    0x2c6e984: je     2c6e9eb
    0x2c6e986: mov    BYTE PTR [rbx],0x0
    0x2c6e989: mov    rdi,r15
    0x2c6e98c: call   1f52a80 <GameCore::Diplomacy::Deal::Item::Cities::GetCity() const@plt>
    0x2c6e991: test   rax,rax
    0x2c6e994: je     2c6e9d9
    0x2c6e996: mov    rcx,QWORD PTR [rax]
    0x2c6e999: mov    rdi,rax
    0x2c6e99c: call   QWORD PTR [rcx+0x30]
    0x2c6e99f: mov    r12,rax
    0x2c6e9a2: mov    rax,QWORD PTR [r15]
    0x2c6e9a5: mov    rdi,r15
    0x2c6e9a8: call   QWORD PTR [rax+0x18]
    0x2c6e9ab: cmp    eax,0x1
    0x2c6e9ae: lea    rax,[rip+0x306da3]        # 2f75758 <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0x28>
    0x2c6e9b5: lea    r8,[rip+0x306da2]        # 2f7575e <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0x2e>
    0x2c6e9bc: cmove  r8,rax
    0x2c6e9c0: lea    rdx,[rip+0x18c3a2]        # 2dfad69 <_fini+0xd95>
    0x2c6e9c7: xor    eax,eax
    0x2c6e9c9: mov    rdi,rbx
    0x2c6e9cc: mov    rsi,r14
    0x2c6e9cf: mov    rcx,r12
    0x2c6e9d2: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2c6e9d7: jmp    2c6e9eb
    0x2c6e9d9: lea    rdx,[rip+0x2e44a1]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2c6e9e0: mov    rdi,rbx
    0x2c6e9e3: mov    rsi,r14
    0x2c6e9e6: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6e9eb: mov    rax,rbx
    0x2c6e9ee: add    rsp,0x8
    0x2c6e9f2: pop    rbx
    0x2c6e9f3: pop    r12
    0x2c6e9f5: pop    r14
    0x2c6e9f7: pop    r15
    0x2c6e9f9: ret
    */
    ::xp2::unimplemented(0x2c6e970);
}

// XP2 pending 0x2c6f800
const char * Cities::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6f800: push   rbx
    0x2c6f801: mov    rbx,rsi
    0x2c6f804: test   rbx,rbx
    0x2c6f807: je     2c6f821
    0x2c6f809: mov    BYTE PTR [rbx],0x0
    0x2c6f80c: lea    rax,[rip+0x1bbd24]        # 2e2b537 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x377>
    0x2c6f813: mov    rdi,rbx
    0x2c6f816: mov    rsi,rdx
    0x2c6f819: mov    rdx,rax
    0x2c6f81c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f821: mov    rax,rbx
    0x2c6f824: pop    rbx
    0x2c6f825: ret
    */
    ::xp2::unimplemented(0x2c6f800);
}

// XP2 pending 0x2c6f830
const char * Cities::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c6f830: push   r15
    0x2c6f832: push   r14
    0x2c6f834: push   rbx
    0x2c6f835: sub    rsp,0x100
    0x2c6f83c: mov    r14,rdx
    0x2c6f83f: mov    r15,rsi
    0x2c6f842: mov    rbx,rdi
    0x2c6f845: test   r15,r15
    0x2c6f848: je     2c6f9dc
    0x2c6f84e: mov    BYTE PTR [r15],0x0
    0x2c6f852: mov    rax,QWORD PTR [rbx]
    0x2c6f855: mov    rdi,rbx
    0x2c6f858: call   QWORD PTR [rax+0x18]
    0x2c6f85b: test   eax,eax
    0x2c6f85d: je     2c6f871
    0x2c6f85f: mov    rax,QWORD PTR [rbx]
    0x2c6f862: mov    rdi,rbx
    0x2c6f865: call   QWORD PTR [rax+0x18]
    0x2c6f868: cmp    eax,0x2
    0x2c6f86b: jne    2c6f91a
    0x2c6f871: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6f876: mov    esi,DWORD PTR [rbx+0x28]
    0x2c6f879: mov    rdi,rax
    0x2c6f87c: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6f881: test   al,al
    0x2c6f883: je     2c6f91a
    0x2c6f889: mov    rdi,rbx
    0x2c6f88c: call   1f52a80 <GameCore::Diplomacy::Deal::Item::Cities::GetCity() const@plt>
    0x2c6f891: mov    rbx,rax
    0x2c6f894: test   rbx,rbx
    0x2c6f897: je     2c6f9dc
    0x2c6f89d: mov    esi,0x1
    0x2c6f8a2: mov    rdi,rbx
    0x2c6f8a5: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x2c6f8aa: test   al,al
    0x2c6f8ac: je     2c6f9c5
    0x2c6f8b2: mov    rdi,rsp
    0x2c6f8b5: call   1eeb740 <Localization::String::String()@plt>
    0x2c6f8ba: lea    rsi,[rip+0x305f2f]        # 2f757f0 <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0xc0>
    0x2c6f8c1: lea    rdi,[rsp+0x80]
    0x2c6f8c9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c6f8ce: mov    rdi,rsp
    0x2c6f8d1: lea    rsi,[rsp+0x80]
    0x2c6f8d9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c6f8de: lea    rdi,[rsp+0x80]
    0x2c6f8e6: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6f8eb: mov    rax,QWORD PTR [rbx]
    0x2c6f8ee: mov    rdi,rbx
    0x2c6f8f1: call   QWORD PTR [rax+0x30]
    0x2c6f8f4: mov    rdi,rsp
    0x2c6f8f7: mov    rsi,rax
    0x2c6f8fa: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c6f8ff: mov    rdi,rsp
    0x2c6f902: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c6f907: mov    rdi,r15
    0x2c6f90a: mov    rsi,r14
    0x2c6f90d: mov    rdx,rax
    0x2c6f910: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f915: jmp    2c6f9bb
    0x2c6f91a: mov    rax,QWORD PTR [rbx]
    0x2c6f91d: mov    rdi,rbx
    0x2c6f920: call   QWORD PTR [rax+0x18]
    0x2c6f923: cmp    eax,0x1
    0x2c6f926: jne    2c6f9dc
    0x2c6f92c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c6f931: mov    esi,DWORD PTR [rbx+0x2c]
    0x2c6f934: mov    rdi,rax
    0x2c6f937: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2c6f93c: test   al,al
    0x2c6f93e: je     2c6f9dc
    0x2c6f944: mov    rdi,rbx
    0x2c6f947: call   1f52a80 <GameCore::Diplomacy::Deal::Item::Cities::GetCity() const@plt>
    0x2c6f94c: mov    rbx,rax
    0x2c6f94f: test   rbx,rbx
    0x2c6f952: je     2c6f9dc
    0x2c6f958: mov    rdi,rsp
    0x2c6f95b: call   1eeb740 <Localization::String::String()@plt>
    0x2c6f960: lea    rsi,[rip+0x305ecf]        # 2f75836 <typeinfo name for GameCore::Diplomacy::Deal::Item::Captive+0x106>
    0x2c6f967: lea    rdi,[rsp+0x80]
    0x2c6f96f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c6f974: mov    rdi,rsp
    0x2c6f977: lea    rsi,[rsp+0x80]
    0x2c6f97f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c6f984: lea    rdi,[rsp+0x80]
    0x2c6f98c: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6f991: mov    rax,QWORD PTR [rbx]
    0x2c6f994: mov    rdi,rbx
    0x2c6f997: call   QWORD PTR [rax+0x30]
    0x2c6f99a: mov    rdi,rsp
    0x2c6f99d: mov    rsi,rax
    0x2c6f9a0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c6f9a5: mov    rdi,rsp
    0x2c6f9a8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c6f9ad: mov    rdi,r15
    0x2c6f9b0: mov    rsi,r14
    0x2c6f9b3: mov    rdx,rax
    0x2c6f9b6: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f9bb: mov    rdi,rsp
    0x2c6f9be: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6f9c3: jmp    2c6f9dc
    0x2c6f9c5: mov    rax,QWORD PTR [rbx]
    0x2c6f9c8: mov    rdi,rbx
    0x2c6f9cb: call   QWORD PTR [rax+0x30]
    0x2c6f9ce: mov    rdi,r15
    0x2c6f9d1: mov    rsi,r14
    0x2c6f9d4: mov    rdx,rax
    0x2c6f9d7: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c6f9dc: mov    rax,r15
    0x2c6f9df: add    rsp,0x100
    0x2c6f9e6: pop    rbx
    0x2c6f9e7: pop    r14
    0x2c6f9e9: pop    r15
    0x2c6f9eb: ret
    0x2c6f9ec: jmp    2c6f9f0
    0x2c6f9ee: jmp    2c6fa06
    0x2c6f9f0: mov    rbx,rax
    0x2c6f9f3: lea    rdi,[rsp+0x80]
    0x2c6f9fb: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6fa00: jmp    2c6fa09
    0x2c6fa02: jmp    2c6fa06
    0x2c6fa04: jmp    2c6fa06
    0x2c6fa06: mov    rbx,rax
    0x2c6fa09: mov    rdi,rsp
    0x2c6fa0c: call   1e2f960 <Localization::String::~String()@plt>
    0x2c6fa11: mov    rdi,rbx
    0x2c6fa14: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c6f830);
}

// XP2 pending 0x2c702b0
const char * Favor::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c702b0: push   rbx
    0x2c702b1: mov    rbx,rsi
    0x2c702b4: test   rbx,rbx
    0x2c702b7: je     2c702ce
    0x2c702b9: lea    rax,[rip+0x189df5]        # 2dfa0b5 <_fini+0xe1>
    0x2c702c0: mov    rdi,rbx
    0x2c702c3: mov    rsi,rdx
    0x2c702c6: mov    rdx,rax
    0x2c702c9: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c702ce: mov    rax,rbx
    0x2c702d1: pop    rbx
    0x2c702d2: ret
    */
    ::xp2::unimplemented(0x2c702b0);
}

// XP2 pending 0x2c702e0
const char * Favor::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c702e0: push   rbx
    0x2c702e1: mov    rbx,rsi
    0x2c702e4: test   rbx,rbx
    0x2c702e7: je     2c702fe
    0x2c702e9: lea    rax,[rip+0x305656]        # 2f75946 <typeinfo name for GameCore::Diplomacy::Deal::Item::Cities+0xa6>
    0x2c702f0: mov    rdi,rbx
    0x2c702f3: mov    rsi,rdx
    0x2c702f6: mov    rdx,rax
    0x2c702f9: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c702fe: mov    rax,rbx
    0x2c70301: pop    rbx
    0x2c70302: ret
    */
    ::xp2::unimplemented(0x2c702e0);
}

// XP2 pending 0x2c70400
const char * Favor::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c70400: push   rbx
    0x2c70401: mov    rbx,rsi
    0x2c70404: test   rbx,rbx
    0x2c70407: je     2c70421
    0x2c70409: mov    BYTE PTR [rbx],0x0
    0x2c7040c: lea    rax,[rip+0x2f100f]        # 2f61422 <RecycledIDContainerVersion_Current+0xc2>
    0x2c70413: mov    rdi,rbx
    0x2c70416: mov    rsi,rdx
    0x2c70419: mov    rdx,rax
    0x2c7041c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c70421: mov    rax,rbx
    0x2c70424: pop    rbx
    0x2c70425: ret
    */
    ::xp2::unimplemented(0x2c70400);
}

// XP2 pending 0x2c70450
void Favor::Destruct() {
    /* XP2 assembly
    0x2c70450: push   rbx
    0x2c70451: mov    rbx,rdi
    0x2c70454: call   1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    0x2c70459: mov    rdi,rbx
    0x2c7045c: pop    rbx
    0x2c7045d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c70450);
}

// XP2 pending 0x2c71110
// XP2 pending 0x2c71120
void GreatWork::Destruct() {
    /* XP2 assembly
    0x2c71110: jmp    1faca80 <GameCore::Diplomacy::Deal::Item::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2c71120: push   rbx
    0x2c71121: mov    rbx,rdi
    0x2c71124: call   1f37910 <GameCore::Diplomacy::Deal::Item::GreatWork::~GreatWork()@plt>
    0x2c71129: mov    rdi,rbx
    0x2c7112c: pop    rbx
    0x2c7112d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c71110);
}

// XP2 pending 0x2c71b40
const char * GreatWork::GetValueTypeID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c71b40: push   r15
    0x2c71b42: push   r14
    0x2c71b44: push   r12
    0x2c71b46: push   rbx
    0x2c71b47: push   rax
    0x2c71b48: mov    r14,rdx
    0x2c71b4b: mov    rbx,rsi
    0x2c71b4e: mov    r15,rdi
    0x2c71b51: test   rbx,rbx
    0x2c71b54: je     2c71ba2
    0x2c71b56: mov    BYTE PTR [rbx],0x0
    0x2c71b59: mov    rdi,r15
    0x2c71b5c: call   1f083e0 <GameCore::Diplomacy::Deal::Item::GreatWork::GetGreatWorkIndex() const@plt>
    0x2c71b61: cmp    eax,0xffffffff
    0x2c71b64: je     2c71ba2
    0x2c71b66: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c71b6b: mov    rdi,rax
    0x2c71b6e: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2c71b73: mov    r12,rax
    0x2c71b76: mov    rdi,r15
    0x2c71b79: call   1f083e0 <GameCore::Diplomacy::Deal::Item::GreatWork::GetGreatWorkIndex() const@plt>
    0x2c71b7e: mov    rdi,r12
    0x2c71b81: mov    esi,eax
    0x2c71b83: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2c71b88: mov    edi,DWORD PTR [rax]
    0x2c71b8a: call   1f872c0 <GameCore::Types::GetName(GameCore::GreatWorkTypes)@plt>
    0x2c71b8f: test   rax,rax
    0x2c71b92: je     2c71ba2
    0x2c71b94: mov    rdi,rbx
    0x2c71b97: mov    rsi,r14
    0x2c71b9a: mov    rdx,rax
    0x2c71b9d: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c71ba2: mov    rax,rbx
    0x2c71ba5: add    rsp,0x8
    0x2c71ba9: pop    rbx
    0x2c71baa: pop    r12
    0x2c71bac: pop    r14
    0x2c71bae: pop    r15
    0x2c71bb0: ret
    */
    ::xp2::unimplemented(0x2c71b40);
}

// XP2 pending 0x2c71bc0
const char * GreatWork::GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize) {
    /* XP2 assembly
    0x2c71bc0: push   r15
    0x2c71bc2: push   r14
    0x2c71bc4: push   r12
    0x2c71bc6: push   rbx
    0x2c71bc7: push   rax
    0x2c71bc8: mov    r14,rdx
    0x2c71bcb: mov    rbx,rsi
    0x2c71bce: mov    r15,rdi
    0x2c71bd1: test   rbx,rbx
    0x2c71bd4: je     2c71c15
    0x2c71bd6: mov    BYTE PTR [rbx],0x0
    0x2c71bd9: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c71bde: mov    rdi,rax
    0x2c71be1: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2c71be6: mov    r12,rax
    0x2c71be9: mov    rdi,r15
    0x2c71bec: call   1f083e0 <GameCore::Diplomacy::Deal::Item::GreatWork::GetGreatWorkIndex() const@plt>
    0x2c71bf1: mov    rdi,r12
    0x2c71bf4: mov    esi,eax
    0x2c71bf6: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2c71bfb: mov    edi,DWORD PTR [rax]
    0x2c71bfd: call   1ed9320 <GameCore::Types::GetDisplayName(GameCore::GreatWorkTypes)@plt>
    0x2c71c02: test   rax,rax
    0x2c71c05: je     2c71c15
    0x2c71c07: mov    rdi,rbx
    0x2c71c0a: mov    rsi,r14
    0x2c71c0d: mov    rdx,rax
    0x2c71c10: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c71c15: mov    rax,rbx
    0x2c71c18: add    rsp,0x8
    0x2c71c1c: pop    rbx
    0x2c71c1d: pop    r12
    0x2c71c1f: pop    r14
    0x2c71c21: pop    r15
    0x2c71c23: ret
    */
    ::xp2::unimplemented(0x2c71bc0);
}

// XP2 pending 0x2c71c30
const char * GreatWork::ItemDescription(char * pszBuffer, size_t uiBufferSize) const {
    /* XP2 assembly
    0x2c71c30: push   rbx
    0x2c71c31: mov    rbx,rsi
    0x2c71c34: test   rbx,rbx
    0x2c71c37: je     2c71c51
    0x2c71c39: mov    BYTE PTR [rbx],0x0
    0x2c71c3c: lea    rax,[rip+0x303ed4]        # 2f75b17 <typeinfo name for GameCore::Diplomacy::Deal::Item::Gold+0xd7>
    0x2c71c43: mov    rdi,rbx
    0x2c71c46: mov    rsi,rdx
    0x2c71c49: mov    rdx,rax
    0x2c71c4c: call   1f6f3f0 <Platform::strcpy_s(char*, unsigned long, char const*)@plt>
    0x2c71c51: mov    rax,rbx
    0x2c71c54: pop    rbx
    0x2c71c55: ret
    */
    ::xp2::unimplemented(0x2c71c30);
}

} // namespace GameCore::Diplomacy::Deal::Item

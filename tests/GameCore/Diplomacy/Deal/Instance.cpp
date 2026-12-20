#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "PlotRows.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace Simulation::Deals;
using Kind = Simulation::ResourceOwnership;
using enum Direction;
constexpr Int q = 256;

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Game {
    std::vector<std::optional<GameCore::Definition::Resource_Consumption>> rules{
        std::nullopt, GameCore::Definition::Resource_Consumption{true, 0, 1, 10},
        GameCore::Definition::Resource_Consumption{false, 0, 0, 0}};
    GameCore::Player::Resources stock0{Simulation::Economic{100}, rules};
    GameCore::Player::Resources stock1{Simulation::Economic{100}, rules};
    GameCore::Player::Treasury treasury0{0}, treasury1{1};
    Simulation::TreasuryInputs gold0, gold1;
    GameCore::AI::ValueManager definitions{};
    Context context;
    GameCore::Game::DiplomaticRelations relations{2};
    Treaties treaties{relations};
    GameCore::Diplomacy::Deal::Manager manager{context};

    Game() {
        definitions.resources.resize(3);
        context.definitions = &definitions;
        context.consumption = rules;
        context.treaties = &treaties;
        context.players.emplace(0, Player{treasury0, gold0, stock0});
        context.players.emplace(1, Player{treasury1, gold1, stock1});
        context.turn = 7;
    }
};

void TestCandidateAmounts() {
    Game g;
    auto& c = g.context;
    auto& m = g.manager;
    Items out;
    m.GetPossibleDealItems(nullptr, 0, 1, 0, out);
    m.GetPossibleDealItems(nullptr, 0, 1, 0, 10, out);
    m.CreatePossibleDealItems(nullptr, 0, 1, 0x12345, 0, out);
    GameCore::Diplomacy::Deal::Item::Gold::CreatePossible(m, nullptr, 0, 9, 0, out);
    Check(out.empty(), "zero type, unknown creator and missing recipient");
    g.gold0.beliefs_q8 = 7 * q - 1;
    const Simulation::UnitUpkeep units[]{{2, 1, 0, 0}};
    g.gold0.units = units;
    GameCore::Diplomacy::Deal::Item::Gold::CreatePossible(m, nullptr, 0, 1, 7, out);
    Check(out.size() == 1 && !out[0]->GetAmount() && !out[0]->duration && !out[0]->id && !out[0]->deal,
          "zero balance still has a detached cash candidate");
    c.gold_duration = true;
    g.treasury0.SetGoldBalance(3 * q + 1);
    m.GetPossibleDealItems(nullptr, 0, 1, GameCore::Diplomacy::Deal::Item::Gold::type, out);
    Check(out.size() == 3 && out[1]->GetAmount() == 3 && out[2]->duration == 30 && out[2]->GetAmount() == 4,
          "append cash and positive net income after expenses");
    g.gold0.beliefs_q8 = 3 * q - 1;
    m.CreatePossibleDealItems(nullptr, 0, 1, GameCore::Diplomacy::Deal::Item::Gold::type, 42, out);
    Check(out.size() == 4 && out[3]->GetAmount() == 3, "fractional net income suppressed");
    PossibleTable table;
    std::vector<std::string_view> fields;
    table.set_field = [&](std::string_view key, PossibleTable::Field value) {
        fields.push_back(key);
        if (key == "Type") Check(std::get<Int>(value) == Int(GameCore::Diplomacy::Deal::Item::Gold::type), "signed type");
        if (key == "IsValid") Check(std::get<bool>(value) == table.valid, "Lua boolean");
        if (key == "ValidationReason") Check(std::holds_alternative<std::monostate>(value),
                                               "missing reason and vector both produce nil");
        if (key == "AiDesirability") Check(std::get<Int>(value) == -77, "signed desirability");
    };
    table.localize = [&](std::string_view key, auto args) {
        Check(fields.back() == "MaxAmount" && key == "LOC_DEAL_GOLD_NOT_ENOUGH_YIELD" &&
              args.empty(), "localized before validation fields");
        return "Insufficient income";
    };
    Int calls = 0;
    c.reject = [&](Reason) { ++calls; };
    c.desirability = [&](Int viewer, const GameCore::Diplomacy::Deal::Item::Instance& item) {
        Check(viewer == 1 && &item == out[2].get() && table.validation_result == 0, "quote after validation");
        return -77;
    };
    out[2]->GameCore::Diplomacy::Deal::Item::Instance::SetPossibleTableItems(table, 1);
    Check(fields == std::vector<std::string_view>{"Type", "SubType", "Duration", "MaxAmount",
              "IsValid", "ValidationResult", "ValidationReason", "AiDesirability"} &&
          table.validation_messages == std::vector<std::string>{"Insufficient income"},
          "base field order and local validation vector");
    Check(table.type == GameCore::Diplomacy::Deal::Item::Gold::type && table.subtype == 0 && table.duration == 30 &&
          table.max_amount == 4 && !table.valid && table.reason == Reason::gold_per_turn &&
          table.desirability == -77 && !calls, "stored amount, local rejection and injected valuation");
    Check(!out[2]->IsValid(nullptr) && calls == 1, "normal rejection callback restored");
    fields.clear();
    out[1]->GameCore::Diplomacy::Deal::Item::Instance::SetPossibleTableItems(table);
    Check(table.valid && !table.reason && table.validation_messages.empty() &&
          fields.size() == 7 && fields.back() == "ValidationReason" && table.desirability == -77,
          "viewer sentinel skips the write and preserves an existing quote");
    table.localize = {};
    c.players.at(1).alive = false;
    out[1]->GameCore::Diplomacy::Deal::Item::Instance::SetPossibleTableItems(table);
    Check(table.valid && table.reason == Reason::players && table.validation_messages ==
          std::vector<std::string>{"LOC_DEAL_INVALID_PLAYER"}, "success register with a rejection");
    c.players.at(1).alive = true;
    out.clear();
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.resources = PlotRows::resources({{0x12345678, 0xa9f06a65, ""}, {0x81234567, 0xc163880a, ""}, {12, 17, ""}});
    c.definitions = &defs;
    g.stock0.ChangeResourceAmount(0, Kind::Owned, 6);
    g.stock0.ChangeReservedResourceAmount(0, 2);
    g.stock0.ChangeResourceAmount(1, Kind::Owned, 16);
    g.stock0.ChangeResourceAmount(2, Kind::Owned, 3);
    g.stock1.ChangeResourceAmount(1, Kind::Owned, 10);
    GameCore::Diplomacy::Deal::Instance offer{c, 0, 1};
    DealTermSetup::AppendResource(offer, 0, 1, 30, 2, 0);
    GameCore::Diplomacy::Deal::Item::Resources::CreatePossible(m, &offer, 0, 1, 0, out);
    Check(out.empty(), "resource enumeration requires duration trading even for stockpiles");
    c.resource_duration = true;
    m.GetPossibleDealItems(&offer, 0, 1, GameCore::Diplomacy::Deal::Item::Resources::type, 81, out);
    Check(out.size() == 2 && out[0]->GetAmount() == 4 && out[0]->duration == 30 &&
          !out[0]->IsValid(&offer) && out[1]->GetAmount() == 10 && !out[1]->duration,
          "ordered tradable resources ignore proposal and receiver when listing");
    auto& resource = static_cast<GameCore::Diplomacy::Deal::Item::Resources&>(*out[0]);
    resource.SetResource(Int(0x81234567));
    Check(resource.GetResource() == 1 && m.GetItemValueType(GameCore::Diplomacy::Deal::Item::Resources::type, 0, 0x12345678) == 0,
          "resource lookup by hash");
    PossibleTable stock;
    defs.resources[1].name = "LOC_IRON";
    std::vector<std::string_view> keys;
    stock.set_field = [&](std::string_view key, PossibleTable::Field value) {
        keys.push_back(key);
        if (key == "ForTypeName" && stock.for_type == 1)
            Check(std::get<std::string_view>(value) == "LOC_IRON", "raw resource name");
    };
    out[1]->SetPossibleTableItems(stock);
    Check(stock.for_type_name == "LOC_IRON" && keys.at(7) == "ForType" && keys.at(8) == "ForTypeName",
          "resource writes follow common fields");
    Check(stock.for_type == 1 && stock.max_amount == 10 && !stock.valid && !stock.validation_result &&
          !stock.reason && !stock.desirability, "full receiver invalid without output reason");
    GameCore::Diplomacy::Deal::Item::Resources unresolved{c};
    DealTermSetup::ConfigureResource(unresolved, 0, 1, 0, 0, -1);
    unresolved.parent_id = 7; // Bypass validation of stock positions.
    unresolved.SetPossibleTableItems(stock);
    Check(stock.for_type == UINT32_MAX && !stock.for_type_name, "missing resource clears name");
    unresolved.resource = Int(0x81234567);
    unresolved.SetPossibleTableItems(stock);
    Check(stock.for_type == 0x81234567 && stock.for_type_name == "LOC_IRON",
          "second index lookup only affects the resource name");
    unresolved.resource = 0;
    unresolved.SetPossibleTableItems(stock);
    Check(stock.for_type_name == "", "empty definition name is still a string");
    resource.SetResource(0);
    auto* live = m.GetWorkingDeal(outgoing, 0, 1);
    live->AddItem(out[0]);
    Check(live->Validate() == 1 && m.EnactWorkingDeal(0, 1) == 1 &&
          g.stock1.GetResourceAmount(0, Kind::Imported) == 4, "candidate ownership to active export");
}

void TestCandidateFields() {
    Game g;
    auto& c = g.context;
    const auto check = [](const GameCore::Diplomacy::Deal::Item::Instance& item, bool values, bool durations, bool amounts) {
        Check(item.HasPossibleValues() == values && item.HasPossibleDurations() == durations &&
              item.HasPossibleAmounts() == amounts, "candidate editing permissions");
    };
    check(GameCore::Diplomacy::Deal::Item::Gold{c}, false, true, true);
    check(GameCore::Diplomacy::Deal::Item::Favor{c}, false, false, true);
    check(GameCore::Diplomacy::Deal::Item::Resources{c}, false, false, true);
    check(GameCore::Diplomacy::Deal::Item::GreatWork{c}, false, false, true);
    check(GameCore::Diplomacy::Deal::Item::Cities{c}, true, false, false);
    check(GameCore::Diplomacy::Deal::Item::Captive{c}, true, false, false);
    for (Id kind : {GameCore::Diplomacy::Deal::Item::Agreements::research, GameCore::Diplomacy::Deal::Item::Agreements::joint_war, GameCore::Diplomacy::Deal::Item::Agreements::third_party_war, GameCore::Diplomacy::Deal::Item::Agreements::alliance}) {
        GameCore::Diplomacy::Deal::Item::Agreements item{c};
        DealTermSetup::ConfigureAgreement(item, 0, 1, 3, kind);
        check(item, true, false, false);
    }
    GameCore::Diplomacy::Deal::Item::Agreements borders{c};
    DealTermSetup::ConfigureAgreement(borders, 0, 1, 3, GameCore::Diplomacy::Deal::Item::Agreements::open_borders);
    check(borders, false, false, false);
}

struct LifetimeProbe : GameCore::Diplomacy::Deal::Item::Instance {
    std::vector<Int>& destroyed;
    LifetimeProbe(Context& c, std::vector<Int>& log, Int player)
        : GameCore::Diplomacy::Deal::Item::Instance(c), destroyed(log) { SetPlayers(player, 0); }
    void DoTurn(Id) override {}
    ~LifetimeProbe() override { destroyed.push_back(from); }
};

void TestDealRegistration() {
    Game g;
    auto& m = g.manager;
    auto& c = g.context;
    GameCore::Diplomacy::Manager sessions;
    sessions.local_player = 0;
    sessions.players[0].active = true;
    sessions.players[1].ai = true;
    c.sessions = &sessions;
    ItemCreator entry{nullptr, GameCore::Diplomacy::Deal::Item::Gold::CreatePossible, GameCore::Diplomacy::Deal::Item::Agreements::TranslateValueType};
    Check(!entry.create && entry.generate == GameCore::Diplomacy::Deal::Item::Gold::CreatePossible &&
          entry.translate == GameCore::Diplomacy::Deal::Item::Agreements::TranslateValueType, "creator function bindings");
    Check(m.GetParameterManager().names.size() == 2 && m.GetParameterManager().names.at(GameCore::Diplomacy::Deal::Item::Instance::value_key) == "Value" &&
          m.GetParameterManager().names.at(GameCore::Diplomacy::Deal::Item::Agreements::war_type_key) == "WarType", "parameter registration");
    Check(m.GetItemValueType(0, 1, 33) == 33 && m.GetItemValueType(GameCore::Diplomacy::Deal::Item::Favor::type, 0, 7) == 7 &&
          GameCore::Diplomacy::Deal::Item::Gold::TranslateValueType(1, 15) == 15 && GameCore::Diplomacy::Deal::Item::Favor::TranslateValueType(2, 18) == 18,
          "identity translations");
    auto& deal = *m.GetWorkingDeal(outgoing, 0, 1);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(deal, 0, 1, 0, 1);
    Int reports = 0;
    c.report_session = [&](Id type, Int a, Int b, Int action) {
        Check(type == 0x34ef1bb7 && !a && b == 1 && action == 4, "rejected session report");
        ++reports;
    };
    Check(m.CreateDiplomacySession(4, deal, 0, 1, sessions) == 9 && !reports &&
          sessions.HasOpenSession(0, 1), "issue proposal");
    Check(m.CreateDiplomacySession(4, deal, 0, 1, sessions) == 9 && reports == 1, "duplicate session");
    sessions.pending_deals.emplace_back(0, 1);
    m.AddDeal(m.CreateDeal(0, 1));
    m.next_id = 99;
    m.Uninitialize();
    Check(m.next_id == 1000 && !GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, GameCore::Diplomacy::Deal::Item::Gold::type) &&
          !m.GetDealByID(0) && m.GetPlayerDeals(0).empty() && sessions.pending_deals.empty() &&
          !m.RemoveWorkingDeal(outgoing, 0, 1), "reset all views, pending and owned lists");
    m.Initialize();
    Check(GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, GameCore::Diplomacy::Deal::Item::Gold::type) && m.GetParameterManager().names.size() == 2,
          "restore registration");
    std::vector<Int> destroyed;
    destroyed.reserve(2);
    {
        PlayerWorkingDeals owner;
        auto& pair = owner.proposals.emplace_back();
        pair.outgoing = m.CreateDeal(1, 7);
        pair.incoming = m.CreateDeal(7, 1);
        pair.incoming->Append<LifetimeProbe>(destroyed, 7);
        pair.outgoing->Append<LifetimeProbe>(destroyed, 1);
        {
            PlayerDeals view;
            view.active.push_back(pair.incoming.get());
        }
        Check(destroyed.empty(), "player list only borrows items");
    }
    Check(destroyed == std::vector<Int>{7, 1}, "destroy incoming before outgoing");
    PlayerDeals list;
    PlayerWorkingDeals working;
    WorkingDeal slots;
    Check(list.player == -1 && working.player == -1 && slots.other == -1 &&
          !slots.outgoing && !slots.incoming, "empty lists and slots");
    slots.other = 7;
    slots.incoming = m.CreateDeal(7, 1);
    slots.outgoing = m.CreateDeal(1, 7);
    WorkingDeal moved{std::move(slots)};
    Check(!slots.outgoing && !slots.incoming && moved.other == 7, "move both slots");
    slots = std::move(moved);
    list.player = working.player = 1;
    list.active.push_back(slots.outgoing.get());
    working.proposals.push_back(std::move(slots));
    PlayerDeals active{std::move(list)};
    PlayerWorkingDeals copy{std::move(working)};
    list = std::move(active);
    working = std::move(copy);
    Check(list.player == 1 && working.player == 1 &&
          list.active[0] == working.proposals[0].outgoing.get() &&
          working.proposals[0].incoming->first == 7, "ownership preserved through list moves");
}

void TestProposalEditing() {
    Game g;
    auto& c = g.context;
    std::vector<Int> destroyed;
    destroyed.reserve(1);
    {
        GameCore::Diplomacy::Deal::Instance temporary{c, 8, 1};
        temporary.Append<LifetimeProbe>(destroyed, 8);
    }
    Check(destroyed == std::vector<Int>{8}, "proposal owns item lifetime");
    GameCore::Diplomacy::Deal::Instance offer{c, 0, 1};
    Items terms;
    terms.push_back(GameCore::Diplomacy::Deal::Item::Gold::Create(c));
    terms.push_back(GameCore::Diplomacy::Deal::Item::Resources::Create(c));
    for (auto& item : terms) item->SetPlayers(0, 1);
    offer.AddItems(terms);
    auto* cash = offer.EditItemByID(2);
    auto* ore = offer.EditItemByType(0, 1, GameCore::Diplomacy::Deal::Item::Resources::type, 0);
    Check(terms.empty() && &offer.EditItems() == &offer.items && cash && ore &&
          cash->from == 0 && cash->to == 1 && cash->deal == &offer && !offer.EditItemByID(77) &&
          !offer.EditItemByType(1, 0, GameCore::Diplomacy::Deal::Item::Resources::type, 0), "bulk ownership and directed edits");
    std::vector<Id> ids{90};
    Check(offer.GetItemIDs(ids) == 2 && ids == std::vector<Id>{2, 3}, "replace IDs in order");
    ore->SetParent(cash);
    Check(ore->IsChild() && ore->EditParent() == cash && offer.GetItemParent(ore) == cash &&
          offer.EditItemParent(ore) == cash && !offer.EditItemParent(nullptr) &&
          !offer.GetItemParent(cash), "mutable and const parent resolution");
    ore->SetParent(nullptr);
    Check(!ore->IsChild() && !ore->EditParent() && !offer.GetItemParent(ore), "clear parent");
    ore->SetParent(cash);
    Check(!offer.HasUnacceptableItems(), "initial acceptance");
    offer.SetUnacceptableItem(-1);
    offer.SetUnacceptableItem(2);
    offer.SetUnacceptableItemByID(9);
    Check(!offer.HasUnacceptableItems(), "unresolved positions ignored");
    offer.SetUnacceptableItem(1);
    Check(!cash->unacceptable && ore->unacceptable && offer.HasUnacceptableItems(), "position flag");
    offer.SetUnacceptableItemByID(2);
    Check(cash->unacceptable && !offer.RemoveItemIndex(UINT32_MAX) &&
          offer.RemoveItemIndex(0) && offer.items.empty(), "ID flag and recursive index removal");

    auto& a = DealTermSetup::AppendAgreement(offer, 1, 0, 4, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    a.EditParameters()[GameCore::Diplomacy::Deal::Item::Instance::value_key] = {3, 32};
    Check(a.GetParameters().at(GameCore::Diplomacy::Deal::Item::Instance::value_key) == Parameter{3, 32} &&
          offer.EditItemByValue(0, 1, GameCore::Diplomacy::Deal::Item::Agreements::type, 0, 32) == &a &&
          offer.FindItemByValue(0, 1, GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Agreements::peace, 32) == &a &&
          !offer.EditItemByValue(0, 1, GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Agreements::peace, 31) &&
          !offer.FindItemByValue(0, 1, GameCore::Diplomacy::Deal::Instance::any_type, 0, 32) &&
          !offer.FindEnactedItemByValue(0, 1, GameCore::Diplomacy::Deal::Item::Agreements::type, 0, 32), "reverse and exact value");
    a.enacted_turn = c.turn;
    Check(offer.FindEnactedItemByValue(0, 1, GameCore::Diplomacy::Deal::Item::Agreements::type, 0, 32) == &a, "active value");
    c.turn += 4;
    Check(!offer.FindEnactedItemByValue(0, 1, GameCore::Diplomacy::Deal::Item::Agreements::type, 0, 32), "expired value excluded");
    offer.ClearItemsByValue(0, 1, GameCore::Diplomacy::Deal::Instance::any_type, 0, 32);
    Check(offer.items.empty(), "wildcard clearing");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 0, 1);
    auto& keep = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 0, 2);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 0, 3);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 30, 4);
    Check(offer.RemoveMutuallyExclusiveItems(keep) && offer.items.size() == 2 &&
          offer.items.front().get() == &keep && !offer.RemoveMutuallyExclusiveItems(keep),
          "exclude self and retain timed gold");
    GameCore::Diplomacy::Deal::Item::Instance* exclude[]{&keep};
    Check(offer.RemoveInvalidItems(exclude) && offer.items.size() == 1 &&
          !offer.RemoveInvalidItems(exclude) && offer.Validate() == 0, "standalone invalid retained");
    Check(offer.RemoveInvalidItems() && offer.items.empty(), "unprotected invalid removed");
    auto& treaty = DealTermSetup::AppendAgreement(offer, 0, 1, 6, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    treaty.locked = true;
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 0, 19);
    Check(offer.Validate() == 1 && offer.items.size() == 2 && offer.items.back()->from == 1 &&
          offer.items.back()->locked, "generate counterpart, discard invalid and restart");
    treaty.duration = 18;
    Check(offer.Validate() == 1 && offer.items.back()->duration == 18, "update existing counterpart");
}

void TestProposalTerms() {
    Game g;
    auto& c = g.context;
    GameCore::AI::ValueManager definitions{};
    definitions.resources.resize(3);
    c.definitions = &definitions;
    struct Custom : GameCore::Diplomacy::Deal::Item::Instance {
        explicit Custom(Context& context) : GameCore::Diplomacy::Deal::Item::Instance(context) {}
        void DoTurn(Id) override {}
        bool IsBidirectional() const override { return true; }
    };
    Custom custom{c};
    Check(custom.from == -1 && custom.to == -1 && !custom.duration && !custom.GetAmount() &&
          custom.enacted_turn == -1 && !custom.deal, "base item defaults");
    GameCore::Diplomacy::Deal::Instance both{c, 0, 1};
    auto term = std::make_unique<Custom>(c);
    term->from = 0;
    term->to = 1;
    both.AddItem(std::move(term));
    Check(both.GetItemCount(1, 0, GameCore::Diplomacy::Deal::Instance::any_type, UINT32_MAX) == 1,
          "bidirectional item included in reverse");
    GameCore::Diplomacy::Deal::Item::Gold gold{c};
    GameCore::Diplomacy::Deal::Item::Resources resource{c};
    Check(!gold.id && !gold.parent_id && !gold.deal && !gold.stored_type && !gold.subtype &&
          gold.enacted_turn == -1 && !gold.duration && gold.from == -1 && gold.to == -1 &&
          !gold.locked && !gold.unacceptable && !gold.from_renewed && !gold.to_renewed &&
          !gold.GetAmount() && gold.parameters.empty() && gold.GetType() == 0x05eb0df7 &&
          resource.GetType() == 0xc03f9783 && resource.resource == -1 && !resource.GetAmount(),
          "default terms, class hash distinct from stored type");
    GameCore::Diplomacy::Deal::Instance owner{c};
    Check(owner.first == -1 && owner.second == -1 && !owner.enacted && !owner.demand &&
          !owner.gift && !owner.id && owner.items.empty(), "detached proposal defaults");
    GameCore::Diplomacy::Deal::Item::Gold other{c};
    DealTermSetup::ConfigureAmount(other, 0, 1, 2, 6);
    other.id = 40;
    other.parent_id = 10;
    other.stored_type = 11;
    other.subtype = 12;
    other.from_renewed = other.to_renewed = other.unacceptable = other.locked = true;
    other.parameters[4] = {3, 99};
    gold.deal = &owner;
    Check(&gold.Instance::Assign(other) == &gold && gold.Instance::IsEquivalent(other) &&
          !gold.IsEquivalent(other) && !gold.GetAmount() && gold.deal == &owner &&
          gold.id == 40 && gold.parent_id == 10 && gold.from_renewed && gold.to_renewed &&
          gold.locked && gold.unacceptable && gold.parameters == other.parameters,
          "base assignment preserves owner, skips derived amount");
    Check(!gold.IsBidirectional() && gold.GetOtherPlayer(0) == 1 && gold.GetOtherPlayer(4) == 0,
          "one-way term and other party fallback");
    Check(&gold.Assign(resource) == &gold && gold.id == 40 && !gold.GetAmount() &&
          &gold.Assign(other) == &gold && gold.IsEquivalent(other), "gold class dispatch");
    other.parent_id = 55;
    other.locked = false;
    other.parameters.clear();
    Check(gold.IsEquivalent(other) && gold.parameters.size() == 1 && gold.locked,
          "equivalence ignores flags and parameters");
    other.subtype = 44;
    Check(!gold.Instance::IsEquivalent(other) && !resource.IsEquivalent(other), "subtype and class mismatch");
    GameCore::Diplomacy::Deal::Item::Resources ore{c};
    DealTermSetup::ConfigureResource(ore, 1, 0, 3, 1, 2);
    ore.id = 10;
    Check(gold.IsAssociatedWith(ore) && ore.IsAssociatedWith(gold) &&
          !ore.IsAssociatedWith(other), "either parent direction");
    resource.Assign(ore);
    resource.Assign(gold);
    Check(resource.GetAmount() == 1 && resource.resource == 2 && resource.IsEquivalent(ore),
          "cross-type resource assignment ignored");
    ore.SetAmount(7);
    ore.parent_id = 5;
    Check(resource.IsEquivalent(ore), "timed resource ignores parent and amount");
    resource.duration = ore.duration = 0;
    Check(!resource.IsEquivalent(ore), "immediate resource requires same parent");
    resource.parent_id = 5;
    Check(resource.IsEquivalent(ore), "immediate amount ignored");
    ore.resource = 1;
    Check(!resource.IsEquivalent(ore), "resource identity matters");
}

void TestProposalOwnership() {
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Instance source{c, 0, 1};
    auto gold = GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, GameCore::Diplomacy::Deal::Item::Gold::type);
    auto ore = GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, GameCore::Diplomacy::Deal::Item::Resources::type);
    auto unknown = GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, 0);
    Check(dynamic_cast<GameCore::Diplomacy::Deal::Item::Gold*>(gold.get()) && dynamic_cast<GameCore::Diplomacy::Deal::Item::Resources*>(ore.get()) &&
          !unknown && !source.AddItem(unknown) && !source.AddItem(std::move(unknown)),
          "creator lookup and null terms");
    GameCore::Diplomacy::Deal::Item::Gold gold_source{c};
    DealTermSetup::ConfigureAmount(gold_source, 0, 1, 0, 4);
    gold->Assign(gold_source);
    auto* first = source.AddItem(gold);
    Check(!gold && first->deal == &source && first->id == 2, "transferred ownership and new id");
    GameCore::Diplomacy::Deal::Item::Resources resource_source{c};
    DealTermSetup::ConfigureResource(resource_source, 1, 0, 3, 1, 2);
    ore->Assign(resource_source);
    ore->id = 12;
    ore->parent_id = first->id;
    auto* second = source.AddItem(std::move(ore));
    auto& child = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(source, 1, 0, 2, 9);
    child.parent_id = second->id;
    const GameCore::Diplomacy::Deal::Item::Instance* excluded[]{first};
    Check(!ore && second->id == 12 && child.id == 13 && source.FindEquivalent(*first) == first &&
          !source.FindEquivalent(*first, excluded), "lookup exclusion and preserved IDs");
    std::vector<GameCore::Diplomacy::Deal::Item::Instance*> linked{nullptr};
    Check(source.FindAssociatedItems(*second, linked) && linked == std::vector<GameCore::Diplomacy::Deal::Item::Instance*>{first, &child},
          "associated terms in deal order");
    Check(source.GetItemCount(1, 0, GameCore::Diplomacy::Deal::Instance::any_type, UINT32_MAX) == 2 &&
          source.GetItemCount(1, 0, GameCore::Diplomacy::Deal::Item::Resources::type, 2) == 1 &&
          !source.GetItemCount(1, 0, GameCore::Diplomacy::Deal::Item::Resources::type, 3) &&
          !source.GetItemCount(0, 1, GameCore::Diplomacy::Deal::Item::Resources::type, 2), "direction, type and value filters");
    source.id = 7;
    source.gift = true;
    child.locked = true;
    child.parameters[123] = {2, 456};
    GameCore::Diplomacy::Deal::Instance copied{source};
    Check(&copied.Assign(copied) == &copied && copied.id == 7 && copied.gift &&
          copied.items.at(2).get() != &child && copied.items.at(2)->parameters == child.parameters &&
          copied.items[2]->locked && copied.items[2]->deal == &copied, "deep copy to detached proposal");
    Check(!source.RemoveItemByID(99) && source.RemoveItemByID(2) && source.items.empty(),
          "remove ID and recursively linked terms");
    source.Assign(copied);
    Check(!source.RemoveItemByPointer(copied.items[1].get()) &&
          source.RemoveItemByPointer(source.items[1].get()) && source.items.empty(),
          "pointer identity and removal of parent and child");
    source.Assign(copied);
    auto replacement = std::make_unique<GameCore::Diplomacy::Deal::Item::Gold>(c);
    DealTermSetup::ConfigureAmount(*replacement, 0, 1, 0, 4);
    replacement->id = 27;
    Check(source.AddItem(std::move(replacement))->id == 27 && source.items.size() == 1 &&
          !source.FindAssociatedItems(*source.items.front(), linked) && linked.empty(),
          "equivalent term replaces old family");
    source.enacted = true;
    source.items.front()->enacted_turn = 4;
    GameCore::Diplomacy::Deal::Instance active{c};
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(active, 1, 0, 2, 6);
    Check(&active.Assign(source) == &active && active.enacted && active.items.size() == 1 &&
          active.items.front()->enacted_turn == 4 && active.items.front()->deal == &active &&
          active.items.front().get() != source.items.front().get() && active.IsEquivalent(source),
          "active copy preserves stamps and rebinds the item without enacting");
    active.Enact();
    Check(active.items.front()->enacted_turn == 4, "active copy skips repeated enactment");

    auto& m = g.manager;
    m.CopyIncomingToOutgoingWorkingDeal(-1, 0);
    auto* in = m.GetWorkingDeal(incoming, 1, 0);
    in->Assign(copied);
    m.CopyIncomingToOutgoingWorkingDeal(1, 0);
    auto* out = m.GetWorkingDeal(outgoing, 1, 0);
    Check(out->first == 0 && out->second == 1 && out->items[2]->locked &&
          out->items[1].get() != in->items[1].get() && out->items[1]->deal == out,
          "copy incoming preserves ordering of original parties");
    std::swap(out->items[0], out->items[1]);
    Check(!m.AreWorkingDealsEqual(-1, 0) && m.AreWorkingDealsEqual(1, 0) &&
          in->IsEquivalent(*in) && in->IsEquivalent(*out), "distinct unordered matches");
    out->items[0]->SetAmount(out->items[0]->GetAmount() + 1);
    Check(in->IsEquivalent(*out), "amount ignored for equivalent resources");
    out->items[1]->SetAmount(out->items[1]->GetAmount() + 1);
    Check(!m.AreWorkingDealsEqual(1, 0), "gold amount differs");
    GameCore::Diplomacy::Deal::Instance pair{c}, others{c};
    Check(!pair.AddItem(0u) && pair.AddItem(GameCore::Diplomacy::Deal::Item::Gold::type)->id == 2 &&
          !pair.IsEquivalent(others), "type factory and unequal count");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(pair, -1, -1, 0, 0);
    others.AddItem(GameCore::Diplomacy::Deal::Item::Gold::type);
    others.AddItem(GameCore::Diplomacy::Deal::Item::Resources::type);
    Check(!pair.IsEquivalent(others), "cannot reuse a single matching term");
}

void TestItem() {
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Item::Gold item{c};
    DealTermSetup::ConfigureAmount(item, 0, 1, 3, 4);
    GameCore::Diplomacy::Deal::Instance deal{c, 0, 1};
    Check(!item.IsEnacted() && item.GetEndTurn() == 2, "initial enacted turn -1");
    Check(item.Instance::IsValid(nullptr) == 1, "living pair");
    item.to = 0;
    Check(item.Instance::IsValid(nullptr) == 0, "self trade");
    item.to = 1;
    c.players.at(0).alive = false;
    Check(!item.Instance::IsValid(nullptr), "dead sender");
    c.players.at(0).alive = true;
    c.players.at(1).alive = false;
    Check(!item.Instance::IsValid(nullptr), "dead receiver");
    c.players.at(1).alive = true;
    item.Instance::Enact(99);
    item.PostEnact(99);
    item.OnRemoveFromDeal(deal);
    Check(item.IsEnacted() && item.enacted_turn == 7 && item.GetEndTurn() == 10,
          "stamp and default no-op hooks");
    Check(!item.IsExpired(), "normal term");
    c.turn = 8;
    c.treaties->relations.war_types.at(c.treaties->relations.index(0, 1)) = 0;
    Check(item.IsExpired(), "live war state expires the term");
    c.turn = 10;
    Check(item.IsExpired(), "end turn inclusive");
    item.enacted_turn = std::numeric_limits<Int>::max();
    Check(item.GetEndTurn() == std::numeric_limits<Int>::min() + 2, "wrapped signed end");
}

void TestGold() {
    Game g;
    auto& c = g.context;
    std::vector<Reason> reasons;
    c.reject = [&](Reason r) { reasons.push_back(r); };
    GameCore::Diplomacy::Deal::Item::Gold gold{c};
    DealTermSetup::ConfigureAmount(gold, 0, 1, 0, 5);
    auto& a = g.treasury0;
    auto& b = g.treasury1;
    a.SetGoldBalance(5 * q - 1);
    Check(gold.GetMaxAmount() == 4 && !gold.IsValid(nullptr) && reasons.back() == Reason::gold,
          "lump limit floors balance");
    c.players.at(0).alive = false;
    gold.DoTransfer();
    Check(gold.IsValid(nullptr) == 1 && reasons.back() == Reason::players,
          "gold override returns success on base failure");
    c.players.at(0).alive = true;
    c.players.at(1).alive = false;
    gold.DoTransfer();
    Check(a.GetGoldBalance() == 5 * q - 1 && b.GetGoldBalance() == 0, "both must live to transfer");
    c.players.at(1).alive = true;
    gold.DoTransfer();
    Check(a.GetGoldBalance() == q - 1 && b.GetGoldBalance() == 4 * q, "payment capped at whole balance");
    a.SetGoldBalance(6 * q);
    gold.Enact(8);
    Check(a.GetGoldBalance() == q && b.GetGoldBalance() == 9 * q && gold.IsExpired(),
          "one-time payment in full");
    gold.DoTurn(8);
    Check(g.gold0.deal_items.empty() && g.gold1.deal_items.empty(), "never registered");

    const Simulation::UnitUpkeep units[]{{2, 1, 0, 0}};
    g.gold0.units = units;
    g.gold0.beliefs_q8 = 7 * q - 1;
    GameCore::Diplomacy::Deal::Item::Gold timed{c};
    DealTermSetup::ConfigureAmount(timed, 0, 1, 2, 5);
    timed.id = 42;
    Check(timed.GetMaxAmount() == 4 && !timed.IsValid(nullptr) &&
          reasons.back() == Reason::gold_per_turn, "net yield, not balance");
    c.players.at(0).valid = false;
    Check(timed.GetMaxAmount() == 0, "invalid sender");
    c.players.at(0).valid = true;
    g.gold0.beliefs_q8++;
    Check(timed.IsValid(nullptr) == 1, "exact income accepted");
    timed.Enact(9);
    Check(a.GetGoldBalance() == q && b.GetGoldBalance() == 9 * q, "no up-front payment");
    Check(g.gold0.deal_items.at({9, 42}).gold == 5 && g.gold1.deal_items.at({9, 42}).from_player == 0,
          "full amount despite low balance");
    Check(a.GetTotalMaintenance(g.gold0) == 7 * q && b.GetGoldYield(g.gold1) == 5 * q &&
          a.GetLastIncomeExcludingTrade() == 12 * q, "both keys registered and cache refreshed");
    c.turn = 8;
    g.gold0.current_turn = c.turn;
    Simulation::MaintenanceSteps steps;
    Check(a.CalculateTotalMaintenance(g.gold0, &steps).Value() == 7 * q && steps.size() == 2 &&
          steps.back().details.size() == 1 && steps.back().details.front().turns_left == 1,
          "outgoing item carries duration and enactment turn into maintenance");
    timed.DoTurn(9);
    Check(b.GetGoldYield(g.gold1) == 5 * q, "early upkeep leaves recurring transfer");
    c.turn = 9;
    timed.DoTurn(9);
    Check(a.GetTotalMaintenance(g.gold0) == 2 * q && b.GetGoldYield(g.gold1) == 0 &&
          a.GetLastIncomeExcludingTrade() == 7 * q, "sender deregisters both keys");
}

void TestImports() {
    using Event = std::tuple<Int, Kind, Int>;
    std::vector<Event> events;
    Game g;
    auto& a = g.context.players.at(0);
    auto& b = g.context.players.at(1);
    a.effects.amount_changed = [&](Int r, Kind k, Int d) { events.emplace_back(r, k, d); };
    b.effects.amount_changed = a.effects.amount_changed;
    b.import_started = [&](Int r, Int n) {
        events.emplace_back(-1, Kind::Imported, n);
        Check(b.resources.GetResourceAmount(r, Kind::Imported) == 0, "signal precedes import");
    };
    a.resources.ChangeResourceAmount(0, Kind::Owned, 3);
    a.BeginExportResource(0, 2);
    b.BeginImportResource(0, 2);
    Check(a.resources.GetAvailableResourceAmount(0) == 1 && b.resources.GetAvailableResourceAmount(0) == 2,
          "temporary transfer");
    a.EndExportResource(0, 2);
    b.EndImportResource(0, 2);
    Check(events == std::vector<Event>{{0, Kind::Owned, -2}, {0, Kind::Exported, 2},
                                      {-1, Kind::Imported, 2}, {0, Kind::Imported, 2},
                                      {0, Kind::Exported, -2}, {0, Kind::Owned, 2},
                                      {0, Kind::Imported, -2}}, "stock mutation order");
    Check(a.resources.GetAvailableResourceAmount(0) == 3 && !b.resources.HasResource(0, Kind::Imported),
          "temporary transfer reversed");
}

void TestResourceQuotes() {
    Game g;
    auto& c = g.context;
    g.stock0.ChangeResourceAmount(0, Kind::Owned, 6);
    g.stock0.ChangeReservedResourceAmount(0, 2);
    g.stock0.ChangeResourceAmount(0, Kind::Imported, 5);
    g.stock0.ChangeResourceAmount(1, Kind::Owned, 20);
    g.stock1.ChangeResourceAmount(1, Kind::Owned, 8);
    GameCore::Diplomacy::Deal::Instance proposal{c, 0, 1};
    auto& item = DealTermSetup::AppendResource(proposal, 0, 1, 3, 2, 0);
    DealTermSetup::AppendResource(proposal, 1, 0, 2, 8, 0);
    DealTermSetup::AppendResource(proposal, 0, 1, 5, 1, 0);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(proposal, 0, 1, 3, 100);
    Check(GameCore::Diplomacy::Deal::Item::Resources::GetRemainingResourceAmount(c, 0, 0, &proposal) == 1 &&
          GameCore::Diplomacy::Deal::Item::Resources::GetRemainingResourceAmount(c, 0, 1, &proposal) == 10 &&
          GameCore::Diplomacy::Deal::Item::Resources::GetRemainingResourceAmount(c, 4, 0, nullptr) == 0,
          "owned net of reservations, capped before matching proposals");
    Check(item.GetMaxAmount() == 3 && item.IsValid(&proposal), "own term added back");
    GameCore::Diplomacy::Deal::Item::Resources extra{c};
    DealTermSetup::ConfigureResource(extra, 0, 1, 4, 2, 0);
    Check(extra.IsValid(nullptr) && !extra.IsValid(&proposal), "another offer uses remaining stock");
    extra.parent_id = 4;
    Check(extra.IsValid(&proposal), "child bypass");
    extra.parent_id = 0;
    extra.enacted_turn = 1;
    Check(extra.IsValid(&proposal), "enacted bypass");
    extra.to = 0;
    Check(!extra.IsValid(&proposal), "base failure takes precedence");
    GameCore::Diplomacy::Deal::Item::Resources instant{c};
    DealTermSetup::ConfigureResource(instant, 0, 1, 0, 7, 1);
    Check(instant.GetMaxAmount() == 2 && instant.IsValid(nullptr),
          "instant validation checks only positive recipient space");
    g.stock1.ChangeResourceAmount(1, Kind::Owned, 2);
    Check(!instant.IsValid(nullptr), "recipient full");
    g.stock1.ChangeReservedResourceAmount(1, 1);
    Check(instant.GetMaxAmount() == 1 && instant.IsValid(nullptr), "receiver reservations counted");
}

void TestResources() {
    Game g;
    auto& c = g.context;
    g.stock0.ChangeResourceAmount(0, Kind::Owned, 3);
    g.stock0.ChangeResourceAmount(1, Kind::Owned, 2);
    {
        GameCore::Diplomacy::Deal::Item::Resources item{c};
        DealTermSetup::ConfigureResource(item, 0, 1, 0, 5, 1);
        item.Enact(123);
        Check(g.stock0.GetAvailableResourceAmount(1) == 0 && g.stock1.GetAvailableResourceAmount(1) == 5,
              "stockpile delta is not limited to sender balance");
        item.Revoke();
        Check(!item.IsEnacted() && g.stock1.GetAvailableResourceAmount(1) == 5, "instant grant permanent");
        GameCore::Diplomacy::Deal::Item::Resources other{c};
        DealTermSetup::ConfigureResource(other, 0, 1, 0, 2, 2);
        other.Enact(123);
        Check(g.stock0.GetAvailableResourceAmount(2) == 0 && g.stock1.GetAvailableResourceAmount(2) == 0,
              "non-accumulating instant ignored");
    }
    {
        GameCore::Diplomacy::Deal::Item::Resources item{c};
        DealTermSetup::ConfigureResource(item, 0, 1, 2, 1, 0);
        item.Enact(5);
        item.DoTurn(5);
        Check(item.enacted_turn == 7 && g.stock1.GetAvailableResourceAmount(0) == 1, "live import");
        c.turn = 9;
        c.initialized = false;
        item.Revoke();
        Check(item.IsEnacted(), "uninitialized game preserves stamp");
        c.initialized = true;
        c.players.at(1).alive = false;
        item.DoTurn(5);
        item.Revoke();
        Check(!item.IsEnacted() && g.stock0.GetAvailableResourceAmount(0) == 3 &&
              g.stock1.GetAvailableResourceAmount(0) == 0, "valid dead participant still revoked once");
    }
    c.players.at(1).alive = true;
    {
        std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance> item =
            GameCore::Diplomacy::Deal::Item::Resources::Create(c);
        DealTermSetup::ConfigureResource(static_cast<GameCore::Diplomacy::Deal::Item::Resources&>(*item),
                                         0, 1, 2, 2, 0);
        Check(item->GetAmount() == 2, "polymorphic resource amount belongs to concrete term");
        item->Enact(5);
        Check(g.stock0.GetAvailableResourceAmount(0) == 1, "export applied");
    }
    Check(g.stock0.GetAvailableResourceAmount(0) == 3 && g.stock1.GetAvailableResourceAmount(0) == 0,
          "resource destruction revokes live term");
    GameCore::Diplomacy::Deal::Item::Resources invalid{c};
    DealTermSetup::ConfigureResource(invalid, 0, 1, 2, 2, -1);
    invalid.Enact(8);
    invalid.Revoke();
    Check(!invalid.IsEnacted(), "invalid resource clears stamp");
    c.players.at(1).alive = false;
    c.players.at(1).valid = false;
    GameCore::Diplomacy::Deal::Item::Resources skipped{c};
    DealTermSetup::ConfigureResource(skipped, 0, 1, 2, 2, 0);
    skipped.Enact(8);
    Check(skipped.IsEnacted() && g.stock0.GetAvailableResourceAmount(0) == 3, "stamp before alive gate");
    skipped.Revoke();
    Check(!skipped.IsEnacted() && g.stock0.GetAvailableResourceAmount(0) == 3, "invalid player skips reversal");
}

// An injected item exercises the virtual call boundaries and non-Boolean failures.
struct Probe final : GameCore::Diplomacy::Deal::Item::Instance {
    std::vector<Int>& events;
    Int code;
    Int status = 1;
    Probe(Context& c, Int sender, Int duration, std::vector<Int>& events, Int code)
        : GameCore::Diplomacy::Deal::Item::Instance(c), events(events), code(code) {
        SetPlayers(sender, 1 - sender);
        SetDuration(duration);
    }
    Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap*) const override {
        Check(proposal == deal, "owner passed to validation");
        events.push_back(code);
        return status;
    }
    void Enact(Id owner) override {
        Check(owner == deal->id && deal->enacted, "enact after flag");
        GameCore::Diplomacy::Deal::Item::Instance::Enact(owner);
        events.push_back(10 + code);
    }
    void PostEnact(Id owner) override {
        Check(owner == deal->id, "post-enact owner");
        events.push_back(20 + code);
    }
    void DoTurn(Id owner) override {
        Check(owner == deal->id, "turn owner");
        events.push_back(30 + code);
    }
    void OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance& old) override {
        Check(!deal && !old.GetItemByID(id), "remove after erasure and unlink");
        events.push_back(40 + code);
    }
};

void TestBaseItemIDs() {
    Context context;
    struct Term : GameCore::Diplomacy::Deal::Item::Instance {
        using GameCore::Diplomacy::Deal::Item::Instance::Instance;
        void DoTurn(Id) override {}
    } item(context);
    item.SetSubType(0xff000007);
    item.SetValueType({3, 44});
    auto check_empty_id = [&item](auto method) {
        Check((item.*method)(nullptr, 1) == nullptr, "null ID destination");
        for (size_t size : {0u, 1u, 2u}) {
            char buffer[] = {'X', 'Y'};
            Check((item.*method)(buffer, size) == buffer && !buffer[0] && buffer[1] == 'Y',
                  "base item clears just the first byte regardless of size");
        }
    };
    check_empty_id(&GameCore::Diplomacy::Deal::Item::Instance::GetSubTypeID);
    check_empty_id(&GameCore::Diplomacy::Deal::Item::Instance::GetSubTypeNameID);
    check_empty_id(&GameCore::Diplomacy::Deal::Item::Instance::GetValueTypeID);
    check_empty_id(&GameCore::Diplomacy::Deal::Item::Instance::GetValueTypeNameID);
}

void TestDealFields() {
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Instance deal{c, 1, 0};
    Check(deal.GetPlayer1() == 1 && deal.GetPlayer2() == 0 && !deal.IsDemand() && !deal.IsGift() &&
          deal.GetItems().empty() && deal.GetItemCount() == 0, "empty proposal");
    deal.SetID(0xfffffffe);
    deal.SetIsDemand(true);
    deal.SetIsGift(true);
    Check(deal.GetID() == 0xfffffffe && deal.IsDemand() && deal.IsGift(), "independent flags");
    deal.SetIsGift(false);
    Check(deal.IsDemand() && !deal.IsGift(), "gift cleared");

    struct Term : GameCore::Diplomacy::Deal::Item::Instance {
        using GameCore::Diplomacy::Deal::Item::Instance::Instance;
        void DoTurn(Id) override {}
        bool IsBidirectional() const override { return true; }
    } item(c);
    item.SetPlayers(0, 1);
    item.SetDuration(4);
    item.SetDeal(&deal);
    item.SetID(6);
    item.SetParentID(5);
    item.SetFromPlayer(3);
    item.SetToPlayer(2);
    item.SetSubType(0xff000007);
    item.SetDuration(-3);
    item.SetLocked(true);
    item.SetUnacceptable(true);
    Check(item.GetDeal() == &deal && item.GetID() == 6 && item.GetParentID() == 5 &&
          item.GetFromPlayer() == 3 && item.GetToPlayer() == 2 && item.GetSubType() == 0xff000007 &&
          item.GetDuration() == -3 && item.GetEnactedTurn() == -1 && item.IsLocked() &&
          item.IsUnacceptable(), "base fields");
    item.SetUnacceptable(false);
    Check(!item.IsUnacceptable() && item.IsLocked(), "lock unaffected");
    item.SetAmount(100);
    item.SetValueType({3, 44});
    Check(item.GetAmount() == 0 && item.GetMaxAmount() == 0 && item.GetMinAmount() == 0 &&
          item.GetValueType() == Parameter{3, 44} && item.GetValueCategory() == 0 &&
          !item.IsMutuallyExclusiveWith(item) && item.ValidateAssociated(item), "base defaults");
    std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>> result;
    result.push_back(GameCore::Diplomacy::Deal::Item::Gold::Create(c));
    item.MakeAssociated(result);
    Check(result.empty(), "base association clears output");
    struct Validator final : Term {
        using Term::Term;
        mutable std::vector<Id> visited;
        bool ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance& term) const override {
            visited.push_back(term.GetID());
            return term.GetID() != 6;
        }
    } validator(c);
    GameCore::Diplomacy::Deal::Item::Instance* children[]{&item, nullptr, &validator};
    Check(static_cast<GameCore::Diplomacy::Deal::Item::Instance&>(validator).ValidateAssociated(std::span<GameCore::Diplomacy::Deal::Item::Instance* const>{}) &&
          !static_cast<GameCore::Diplomacy::Deal::Item::Instance&>(validator).ValidateAssociated(children) &&
          validator.visited == std::vector<Id>{6, 0}, "skip null and keep checking after failure");

    std::vector<Int> events;
    auto& one = deal.Append<Probe>(0, 2, events, 1);
    auto& two = deal.Append<Probe>(0, 3, events, 2);
    auto& three = deal.Append<Term>();
    three.SetPlayers(0, 1);
    three.SetDuration(4);
    auto& four = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(deal, 0, 1, 0, 4);
    one.SetSubType(7);
    two.SetSubType(7);
    three.SetSubType(8);
    Check(deal.GetItemCount() == 4 && deal.GetItems().front().get() == &one, "live ordered items");
    deal.SetUnacceptableItems(std::array<Int, 5>{-1, 4, 1, 1, 2});
    deal.SetUnacceptableItems({});
    Check(!one.IsUnacceptable() && two.IsUnacceptable() && three.IsUnacceptable() &&
          !four.IsUnacceptable(), "valid zero-based positions only and no reset");
    deal.ClearItemsByType(1, 0, GameCore::Diplomacy::Deal::Instance::any_type, 7);
    Check(deal.GetItemCount() == 4, "one way");
    deal.ClearItemsByType(0, 1, 0, 7);
    Check(events == std::vector<Int>{41, 42} && deal.GetItemCount() == 2,
          "adjacent erases run hooks in order");
    deal.ClearItemsByType(1, 0, GameCore::Diplomacy::Deal::Instance::any_type, 0);
    Check(deal.GetItemCount() == 1 && deal.GetItems()[0].get() == &four, "bidirectional match");
    deal.ClearItemsByType(0, 1, GameCore::Diplomacy::Deal::Item::Gold::type, 0);
    Check(deal.GetItems().empty() && deal.IsDemand(), "filter preserves deal state");
}

void TestSpecificTerms() {
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Item::Gold gold{c}, other{c};
    DealTermSetup::ConfigureAmount(gold, 0, 1, 0, 5);
    DealTermSetup::ConfigureAmount(other, 0, 1, 0, 1);
    GameCore::Diplomacy::Deal::Item::Resources ore{c}, luxury{c};
    DealTermSetup::ConfigureResource(ore, 0, 1, 0, 3, 1);
    DealTermSetup::ConfigureResource(luxury, 0, 1, 12, 3, 2);
    GameCore::Diplomacy::Deal::Item::Favor favor{c}, reverse{c};
    DealTermSetup::ConfigureAmount(favor, 0, 1, 0, 4);
    DealTermSetup::ConfigureAmount(reverse, 1, 0, 0, 5);
    GameCore::Diplomacy::Deal::Item::Instance* amounts[]{&gold, &ore, &favor};
    for (GameCore::Diplomacy::Deal::Item::Instance* entry : amounts) {
        entry->SetAmount(-3);
        Check(entry->GetAmount() == -3 && entry->GetValueCategory() == entry->GetType(),
              "signed amount and category");
    }
    Check(gold.IsMutuallyExclusiveWith(other) && !gold.IsMutuallyExclusiveWith(favor),
          "immediate gold and different class");
    other.SetDuration(2);
    Check(!gold.IsMutuallyExclusiveWith(other), "immediate versus ongoing");
    gold.SetDuration(9);
    Check(gold.IsMutuallyExclusiveWith(other), "both ongoing");
    other.SetToPlayer(0);
    Check(!gold.IsMutuallyExclusiveWith(other), "gold direction");
    Check(favor.IsMutuallyExclusiveWith(reverse), "immediate favor regardless of direction");
    reverse.SetDuration(1);
    Check(!favor.IsMutuallyExclusiveWith(reverse), "ongoing favor");
    Check(ore.IsMutuallyExclusiveWith(luxury), "resource checks endpoints and subtype");
    luxury.SetSubType(10);
    Check(!ore.IsMutuallyExclusiveWith(luxury), "different resource subtype");
    luxury.SetSubType(ore.GetSubType());
    luxury.SetFromPlayer(1);
    Check(!ore.IsMutuallyExclusiveWith(luxury), "different resource sender");
    GameCore::AI::ValueManager defs{};
    defs.resources = PlotRows::resources({{0x81456789u, 0, "ore"}, {0x82345678u, 0, "salt"}});
    c.definitions = &defs;
    ore.SetValueType({3, 0x82345678u});
    Check(ore.resource == 1 && ore.GetValueType() == Parameter{2, 1} &&
          GameCore::Diplomacy::Deal::Item::Resources::TranslateValueType(defs, 3, 0) == 0, "resource hash and index");
    ore.SetValueType({2, UINT32_MAX});
    Check(ore.resource == -1, "invalid resource");
    GameCore::Diplomacy::Deal::Item::Captive spy(c), another(c);
    GameCore::Diplomacy::Deal::Item::GreatWork art(c), copy(c);
    GameCore::Diplomacy::Deal::Item::Cities city(c), same(c);
    Parameter converted;
    converted.Set(1.75f);
    for (GameCore::Diplomacy::Deal::Item::Instance* term : std::array<GameCore::Diplomacy::Deal::Item::Instance*, 4>{&spy, &art, &city, &ore}) {
        term->SetValueType(converted);
        Check(term->GetValueType() == Parameter{std::uint16_t(term == &city ? 3 : 2), 0},
              "non-integral variants convert to zero before translation");
    }
    converted.Clear();
    converted.Set(true);
    ore.SetValueType(converted);
    Check(ore.resource == 1, "boolean through resource index conversion");
    city.SetValueType({2, 43});
    same.SetValueType({2, 45});
    Check(city.IsMutuallyExclusiveWith(same), "unresolved owners yield the same invalid city component");
    city.SetFromPlayer(0);
    same.SetFromPlayer(0);
    city.SetSubType(0);
    same.SetSubType(0);
    GameCore::Diplomacy::Deal::Item::Agreements research(c);
    DealTermSetup::ConfigureAgreement(research, 0, 1, 1, GameCore::Diplomacy::Deal::Item::Agreements::research);
    Check(research.GetValueCategory() == 0x58ff9801u, "research agreements");
    research.SetAgreementType(GameCore::Diplomacy::Deal::Item::Agreements::peace);
    Check(!research.GetValueCategory(), "peace has no value category");
    Check(GameCore::Diplomacy::Deal::Item::Captive::TranslateValueType(1, 4) == 4 && GameCore::Diplomacy::Deal::Item::GreatWork::TranslateValueType(7, 6) == 6 &&
          GameCore::Diplomacy::Deal::Item::Cities::TranslateValueType(0, UINT32_MAX) == UINT32_MAX, "pass-through translations");
    for (const auto& [a, b] : std::array<std::pair<GameCore::Diplomacy::Deal::Item::Instance*, GameCore::Diplomacy::Deal::Item::Instance*>, 3>{
             {{&spy, &another}, {&art, &copy}, {&city, &same}}}) {
        a->SetValueType({3, 43});
        b->SetValueType({2, 43});
        Check(a->GetValueCategory() == a->GetType() && a->IsMutuallyExclusiveWith(*b),
              "equivalent items excluded");
        b->SetValueType({2, 45});
        Check(!a->IsMutuallyExclusiveWith(*b), "different values");
    }
    Check(spy.GetValueType() == Parameter{2, 43} && art.GetValueType() == Parameter{2, 43} &&
          city.GetValueType() == Parameter{3, 43}, "city uses unsigned tag");
}

void TestInstance() {
    std::vector<Int> events;
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Instance deal{c, 0, 1};
    Data::TypedVariantMap results;
    constexpr Id failures = 0x87150719;
    Check(deal.IsValid(&results) == 1 && results.empty(), "success has no diagnostics");
    {
        GameCore::Diplomacy::Deal::Instance offer{c, 0, 1};
        auto& payment = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 0, 1);
        DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 30, 1);
        c.validation_text.emplace("LOC_DEAL_GOLD_NOT_ENOUGH_YIELD", "Insufficient income");
        results.SetVariant(4, true);
        Check(!offer.IsValid(&results) && results.GetSize() == 2 && bool(results.at(4)),
              "unrelated output keys survive");
        const auto& reports = results.at(failures);
        Check(reports.GetType() == Data::VariantValueType::dvt_TypedVariantVector &&
              reports.flags == 0x11000000 && reports.entries && reports.entries->GetSize() == 2 &&
              std::string_view(reports.entries->at(0).AsString()) == "LOC_DEAL_GOLD_NOT_ENOUGH_IN_TREASURY" &&
              std::string_view(reports.entries->at(1).AsString()) == "Insufficient income",
              "reports append in proposal order");
        payment.SetPlayers(0, 0);
        Check(payment.IsValid(&offer, &results) == 1 && reports.entries->GetSize() == 3 &&
              std::string_view(reports.entries->at(2).AsString()) == "LOC_DEAL_INVALID_PLAYER",
              "gold keeps the base rejection on success");
        results.SetVariant(failures, 42);
        Check(!offer.IsValid(&results) && results.at(failures).AsInt() == 42,
              "existing non-vector blocks additions");
        results.clear();
        c.validation_text.clear();
    }
    Check(deal.IsExpired() && deal.GetNextItemID() == 1 && deal.IsValid() == 1, "empty proposal");
    Check(deal.GetOtherPlayer(0) == 1 && deal.GetOtherPlayer(1) == 0 && deal.GetOtherPlayer(9) == 0,
          "non-first maps to first");
    deal.id = 31;
    deal.demand = deal.gift = true;
    auto& one = deal.Append<Probe>(0, 2, events, 1);
    auto& two = deal.Append<Probe>(1, 0, events, 2);
    auto& three = deal.Append<Probe>(1, 3, events, 3);
    Check(one.id == 2 && two.id == 3 && deal.GetNextItemID() == 5 &&
          deal.GetItemByID(4) == &three && !deal.GetItemByID(1), "new IDs scan after append");
    one.status = 0;
    two.status = 7;
    Check(deal.IsValid() == 7 && events == std::vector<Int>{1, 2, 3}, "last failure, all visited");
    events.clear();
    c.players.at(1).alive = false;
    Check(!deal.IsValid(&results) && events.empty() && results.at(failures).entries->GetSize() == 1 &&
          std::string_view(results.at(failures).entries->at(0).AsString()) == "LOC_DEAL_INVALID_PLAYER",
          "invalid participants skip item checks");
    c.players.at(1).alive = true;
    deal.DoTurn(0);
    Check(events.empty() && deal.items.size() == 3, "inactive guard");
    c.enacted = [&](Int a, Int b, const GameCore::Diplomacy::Deal::Instance& d) {
        Check(a == 0 && b == 1 && d.items.size() == 3, "enact signal before cleanup");
        events.push_back(50);
    };
    c.demand = [&](Int a, Int b) {
        Check(a == 0 && b == 1 && deal.items.size() == 2, "demand after cleanup");
        events.push_back(51);
    };
    deal.Enact();
    deal.Enact();
    Check(events == std::vector<Int>{11, 12, 13, 21, 22, 23, 50, 42, 51}, "two passes and repeat guard");
    events.clear();
    c.turn = 9;
    Check(!deal.IsExpired(), "partially expired");
    deal.DoTurn(1);
    Check(events == std::vector<Int>{33, 41}, "only active sender ticks, all terms swept");
    Check(deal.RemoveItem(0) == 0 && events.back() == 43 && deal.IsExpired(), "explicit remove");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(deal, 0, 1, 1, 1);
    deal.ClearItems();
    Check(deal.items.empty() && !deal.enacted && !deal.gift && !deal.demand && !deal.id &&
          deal.first == 0 && deal.second == 1, "clear preserves participants");
}

void TestWar() {
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Instance deal{c, 0, 1};
    int reports = 0;
    const auto slot = c.treaties->relations.index(0, 1);
    c.treaties->relations.war_types.at(slot) = 0;
    c.treaties->relations.pairs.at(slot).aggressor = 1;
    c.war_expiration = [&](Int a, Int b, const GameCore::Diplomacy::Deal::Item::Instance& item) {
        Check(a == 1 && b == 0 && &item == deal.items.front().get(), "initiator first, item still linked");
        ++reports;
    };
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(deal, 0, 1, 30, 1);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(deal, 1, 0, 30, 1);
    deal.RemoveExpiredItems();
    Check(reports == 1 && deal.items.empty(), "live war state expires both terms with one initiator report");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(deal, 1, 0, 30, 1);
    deal.RemoveExpiredItems();
    Check(reports == 2, "sender initiated second cancellation");
}

void TestRegistry() {
    Game g;
    auto& m = g.manager;
    Check(!m.EditPlayerDeals(-1) && m.GetPlayerDeals(0).empty(), "missing lists");
    auto* list = m.EditPlayerDeals(0);
    Check(list && list == m.EditPlayerDeals(0), "reuse player list");
    auto deal = m.CreateDeal(0, 1);
    Check(deal->first == 0 && deal->second == 1 && !deal->id && !deal->enacted, "new deal");
    deal->id = 81;
    auto* entry = deal.get();
    auto& term = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*deal, 0, 1, 20, 4);
    m.AddDeal(nullptr);
    m.AddDeal(std::move(deal));
    Check(!deal && m.GetDealByID(81) == entry && !m.GetDealByID(80), "manager ownership");
    Check(m.GetDealItemByID(81, 2) == &term && !m.GetDealItemByID(81, 99) &&
          !m.GetDealItemByID(82, 2), "compound keys");
    Check(m.PlayersHaveDeal(1, 0) && !m.PlayersHaveDeal(0, 2) && m.GetPlayerDeals(0).front() == entry,
          "both indexed");
    m.EditPlayerDeals(2)->push_back(entry);
    m.RemoveDealFromPlayers(entry);
    Check(!m.PlayersHaveDeal(1, 0) && m.GetPlayerDeals(2).empty() && m.GetDealByID(81),
          "unlink all indexes without destroying");
    m.AddDeal(m.CreateDeal(1, 2));
    Check(m.RemoveDeal(0) == 0 && !m.GetDealByID(81) && m.PlayersHaveDeal(2, 1), "stable erase");
    m.AddDeal(m.CreateDeal(-1, 2));
    Check(m.GetPlayerDeals(2).size() == 2, "negative party skipped");
    m.RemoveExpiredDeals();
    Check(m.GetPlayerDeals(2).empty() && !m.GetDealByID(0), "adjacent expirations");
}

void TestCancellation() {
    Game g;
    g.stock0.ChangeResourceAmount(0, Kind::Owned, 4);
    auto& manager = g.manager;
    auto* deal = manager.GetWorkingDeal(outgoing, 0, 1);
    DealTermSetup::AppendResource(*deal, 0, 1, 4, 2, 0);
    Check(manager.EnactWorkingDeal(0, 1) == 1 && g.stock1.GetAvailableResourceAmount(0) == 2,
          "active resource contract");
    bool expired = false;
    g.context.report_expired = [&](Int, Int, Id) { expired = true; };
    manager.RemoveDealFromPlayers(deal);
    manager.RemoveDealByPointer(deal);
    Check(!expired && !manager.PlayersHaveDeal(0, 1) && !manager.GetDealByID(1000) &&
          g.stock0.GetAvailableResourceAmount(0) == 4 && !g.stock1.GetAvailableResourceAmount(0),
          "early cancellation revokes exports without expiration report");
}

void TestWorking() {
    std::vector<Int> events;
    Game g;
    auto& m = g.manager;
    auto& c = g.context;
    Check(!m.EditPlayerWorkingDeals(-1) && !m.EditPlayerWorkingDeals(-1, 1) &&
          !m.GetWorkingDeal(outgoing, 4, 0) && !m.RemoveWorkingDeal(incoming, -1, 0), "invalid slots");
    auto* pairs = m.EditPlayerWorkingDeals(0);
    auto* pair = m.EditPlayerWorkingDeals(0, 1);
    Check(pairs->size() == 1 && pair == m.EditPlayerWorkingDeals(0, 1), "pair reuse");
    auto* offer = m.GetWorkingDeal(outgoing, 0, 1);
    auto* opposite = m.GetWorkingDeal(incoming, 0, 1);
    Check(offer == m.GetWorkingDeal(outgoing, 0, 1) && offer != opposite, "directional slots");
    auto saved = m.RemoveWorkingDeal(incoming, 0, 1);
    Check(saved.get() == opposite && !pair->incoming && pair->outgoing.get() == offer, "ownership transfer");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*offer, 0, 1, 0, 5);
    m.ClearWorkingDeal(outgoing, 0, 1);
    Check(offer->items.empty(), "clear retains working slot");
    m.ClearWorkingDeal(outgoing, 0, -1);
    auto& term = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*offer, 0, 1, 0, 5);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*m.GetWorkingDeal(incoming, 1, 0), 1, 0, 0, 1);
    Check(!m.EnactWorkingDeal(0, 9) && !m.EnactWorkingDeal(0, 1) && m.next_id == 1000 &&
          !m.GetDealByID(1000) && m.EditPlayerWorkingDeals(1, 0)->incoming &&
          &term == offer->items.front().get(), "failed validation preserves both proposals");
    g.treasury0.SetGoldBalance(6 * q);
    c.evaluate_q8 = [&](Int player, const GameCore::Diplomacy::Deal::Instance& d) {
        Check(m.GetDealByID(1000) == &d && !d.enacted &&
              !m.EditPlayerWorkingDeals(1, 0)->incoming, "registered and counterpart removed before AI");
        events.push_back(10 + player);
        return 0;
    };
    c.enacted = [&](Int, Int, const GameCore::Diplomacy::Deal::Instance& d) {
        Check(m.GetDealItemByID(d.id, 2) == &term && g.treasury1.GetGoldBalance() == 5 * q,
              "payment precedes signal");
        events.push_back(20);
    };
    c.recheck_visibility = [&](Int a, Int b) { events.push_back(30 + a * 2 + b); };
    c.report_enacted = [&](Int a, Int b) { events.push_back(40 + a * 2 + b); };
    c.report_expired = [&](Int a, Int b, Id id) {
        Check(a == 0 && b == 1 && id == 1000 && m.GetDealByID(id) == offer, "report before erase");
        events.push_back(50);
    };
    Check(m.EnactWorkingDeal(0, 1) == 1 && m.next_id == 1001 && !m.GetDealByID(1000) &&
          !m.PlayersHaveDeal(0, 1), "instant deal expired immediately");
    Check(events == std::vector<Int>{10, 11, 20, 31, 32, 41, 50}, "acceptance order");
}

void TestModifiers() {
    Game g;
    auto& c = g.context;
    GameCore::Diplomacy::Deal::Instance d{c, 0, 1};
    std::vector<Int> events;
    DealTermSetup::AppendAgreement(d, 0, 1, 0, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    c.evaluate_q8 = [&](Int player, const GameCore::Diplomacy::Deal::Instance&) {
        events.push_back(player);
        return player == 0 ? 11 * q : 11 * q - 1;
    };
    c.change_one_sided_value = [&](Int a, Int b, Int value) {
        Check(a == 1 - b, "counterparty blackboard");
        events.push_back(a * 100 + value);
    };
    g.manager.UpdateDiploModifiers(d, 0, 1);
    Check(events.empty(), "exempt item bypass");
    d.ClearItems();
    g.manager.UpdateDiploModifiers(d, 0, 1);
    Check(events == std::vector<Int>{0, 1, 111}, "both valuations first, strict threshold");
    c.lopsided_threshold = 9;
    events.clear();
    g.manager.UpdateDiploModifiers(d, 0, 1);
    Check(events == std::vector<Int>{0, 1, 111, 10}, "floor and cross-apply both valuations");
}

void TestUpkeep() {
    for (Int active : {0, 1, 2, -1}) {
        Game g;
        auto& m = g.manager;
        auto& c = g.context;
        g.stock0.ChangeResourceAmount(0, Kind::Owned, 2);
        g.gold0.beliefs_q8 = 6 * q;
        auto* d = m.GetWorkingDeal(outgoing, 0, 1);
        DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*d, 0, 1, 2, 4);
        DealTermSetup::AppendResource(*d, 0, 1, 2, 1, 0);
        Check(m.EnactWorkingDeal(0, 1) == 1 && g.stock1.GetAvailableResourceAmount(0) == 1 &&
              m.PlayersHaveDeal(1, 0), "live mixed deal");
        c.turn = 8;
        m.DoTurn(0);
        Check(m.GetDealByID(1000) && g.gold1.deal_items.size() == 1, "not yet expired");
        c.turn = 9;
        (void)g.treasury0.DoTaxForGold(g.gold0);
        (void)g.treasury1.DoTaxForGold(g.gold1);
        Check(g.treasury0.GetGoldBalance() == 2 * q && g.treasury1.GetGoldBalance() == 4 * q,
              "tax sees face value before deal tick");
        int reports = 0;
        c.report_expired = [&](Int, Int, Id id) {
            Check(id == 1000 && m.PlayersHaveDeal(0, 1), "still linked at report");
            Check(m.GetDealByID(id)->items.size() == (active == 0 || active == 1 ? 0u : 2u),
                  "nonparticipants skip instance cleanup");
            ++reports;
        };
        m.DoTurn(active);
        Check(reports == 1 && !m.PlayersHaveDeal(0, 1) && !m.GetDealByID(1000), "global sweep");
        Check(g.stock0.GetAvailableResourceAmount(0) == 2 && g.stock1.GetAvailableResourceAmount(0) == 0,
              "resource restored once on every path");
        Check(g.gold0.deal_items.empty() && g.gold1.deal_items.empty() &&
              g.treasury1.GetGoldYield(g.gold1) == 0 && g.treasury0.GetTotalMaintenance(g.gold0) == 0,
              "removed items cannot pay");
        Check(g.treasury0.GetLastIncomeExcludingTrade() == (active == 0 ? 6 : 10) * q,
              "only sender tick refreshes treasury cache");
        (void)g.treasury0.DoTaxForGold(g.gold0);
        Check(g.treasury0.GetGoldBalance() == 8 * q, "next collection omits expired transfer");
    }
}
}  // namespace

int main() {
    try {
        TestProposalEditing();
        TestDealRegistration();
        TestCandidateAmounts();
        TestCandidateFields();
        TestProposalTerms();
        TestProposalOwnership();
        TestItem();
        TestGold();
        TestImports();
        TestResourceQuotes();
        TestResources();
        TestBaseItemIDs();
        TestDealFields();
        TestSpecificTerms();
        TestInstance();
        TestWar();
        TestRegistry();
        TestCancellation();
        TestWorking();
        TestModifiers();
        TestUpkeep();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c70bf0 Gold::GetValueTypeID
// XP2 test 0x2c70c20 Gold::GetValueTypeNameID
// XP2 test 0x2c70e10 Gold::ItemDescription
// XP2 test 0x2c726a0 Instance::MakeLoggingDescription

// XP2 test 0x2c72f50 Resources::ItemDescription
// XP2 test 0x2c73780 Resources::GetValueTypeID
// XP2 test 0x2c737c0 Resources::GetValueTypeNameID

// XP2 test 0x2c75ae0 Manager::Log
// XP2 test 0x2c75b30 Manager::IsLoggingEnabledA
// XP2 test 0x2c75b60 Manager::GetLogFile

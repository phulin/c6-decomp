#pragma once

#include "c6/stockpile.hpp"
#include "c6/treasury.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace c6::deals {

using Int = std::int32_t;
using Id = std::uint32_t;

struct Player {
    Treasury& treasury;
    TreasuryInputs& gold;
    PlayerResources& resources;
    ResourceEffects effects{};
    std::function<void(Int, Int)> import_started{};
    bool valid = true;
    bool alive = true;

    void BeginExportResource(Int resource, Int amount);
    void EndExportResource(Int resource, Int amount);
    void BeginImportResource(Int resource, Int amount);
    void EndImportResource(Int resource, Int amount);
};

struct Item;
struct Instance;
enum class Reason { players, gold, gold_per_turn, resources };

// Keep the context, players and all borrowed inputs live through item destruction.
// Callbacks are synchronous and must preserve the containers being visited.
struct Context {
    Int turn = 0;
    bool initialized = true;
    std::map<Int, Player> players;
    std::span<const std::optional<ResourceConsumption>> consumption{};
    std::function<bool(Int, Int)> at_war{};
    std::function<bool(Int, Int)> started_war{};
    std::function<void(Reason)> reject{};
    std::function<void(Int, Int, const Item&)> war_expiration{};
    std::function<void(Int, Int, const Instance&)> enacted{};
    std::function<void(Int, Int)> demand{};
    std::function<void(Int, Int, Id)> report_expired{};
    std::function<void(Int, Int)> report_enacted{};
    std::function<void(Int, Int)> recheck_visibility{};

    Int lopsided_threshold = 10;
    std::function<bool(const Instance&, Int, Int, Id, Id)> find_item_by_type{};
    std::function<Int(Int, const Instance&)> evaluate_q8{};
    std::function<void(Int, Int, Int)> change_one_sided_value{};

    [[nodiscard]] bool Valid(Int player) const;
    [[nodiscard]] bool Alive(Int player) const;
    [[nodiscard]] bool Accumulates(Int resource) const;
};

struct Item {
    Context& context;
    Id id = 0;
    Id parent_id = 0;
    Instance* deal = nullptr;
    Int enacted_turn = -1;
    Int from, to, duration, amount;

    Item(Context& context, Int from, Int to, Int duration, Int amount)
        : context(context), from(from), to(to), duration(duration), amount(amount) {}
    Item(const Item&) = delete;
    virtual ~Item() = default;

    [[nodiscard]] Int GetEndTurn() const;
    [[nodiscard]] bool IsEnacted() const;
    [[nodiscard]] virtual bool IsExpired() const;
    [[nodiscard]] virtual Int IsValid(const Instance* proposal) const;
    virtual void Enact(Id deal_id);
    virtual void PostEnact(Id deal_id);
    virtual void OnRemoveFromDeal(Instance& old_deal);
    virtual void DoTurn(Id deal_id) = 0;
};

struct Gold final : Item {
    using Item::Item;
    ~Gold() override;
    [[nodiscard]] Int GetMaxAmount() const;
    [[nodiscard]] Int IsValid(const Instance* proposal) const override;
    void Enact(Id deal_id) override;
    void DoTransfer();
    void DoTurn(Id deal_id) override;

private:
    // Mirrors the manager lookup in each participant's TreasuryInputs.
    std::optional<GoldDealKey> lookup_;
};

struct Resources final : Item {
    Int resource;
    Resources(Context& context, Int from, Int to, Int duration, Int amount, Int resource)
        : Item(context, from, to, duration, amount), resource(resource) {}
    ~Resources() override;
    [[nodiscard]] static Int GetRemainingResourceAmount(const Context& context, Int player,
                                                        Int resource, const Instance* proposal);
    [[nodiscard]] Int GetMaxAmount() const;
    [[nodiscard]] Int IsValid(const Instance* proposal) const override;
    void Enact(Id deal_id) override;
    void DoTurn(Id deal_id) override;
    void Revoke();
};

struct Instance {
    Context& context;
    Id id = 0;
    Int first, second;
    bool enacted = false;
    bool demand = false;
    bool gift = false;
    std::vector<std::unique_ptr<Item>> items;

    Instance(Context& context, Int first, Int second)
        : context(context), first(first), second(second) {}
    Instance(const Instance&) = delete;

    // Local setup for already selected, non-equivalent proposal terms.
    template<class T, class... Args>
    T& Append(Args&&... args) {
        auto item = std::make_unique<T>(context, std::forward<Args>(args)...);
        T& result = *item;
        items.push_back(std::move(item));
        result.deal = this;
        if (!result.id) result.id = GetNextItemID();
        return result;
    }

    [[nodiscard]] Id GetNextItemID() const;
    [[nodiscard]] const Item* GetItemByID(Id item_id) const;
    [[nodiscard]] Int GetOtherPlayer(Int player) const;
    [[nodiscard]] Int IsValid() const;
    [[nodiscard]] bool IsExpired() const;
    void ClearItems();
    std::size_t RemoveItem(std::size_t index);
    void RemoveExpiredItems();
    void Enact();
    void DoTurn(Int player);
};

enum class Direction { outgoing, incoming };

struct WorkingDeal {
    Int other;
    std::unique_ptr<Instance> outgoing{}, incoming{};
};

class Manager {
public:
    explicit Manager(Context& context) : context_(context) {}
    Id next_id = 1000;

    [[nodiscard]] std::unique_ptr<Instance> CreateDeal(Int first, Int second) const;
    [[nodiscard]] std::vector<WorkingDeal>* EditPlayerWorkingDeals(Int player);
    [[nodiscard]] WorkingDeal* EditPlayerWorkingDeals(Int first, Int second);
    [[nodiscard]] Instance* GetWorkingDeal(Direction direction, Int first, Int second);
    std::unique_ptr<Instance> RemoveWorkingDeal(Direction direction, Int first, Int second);
    void ClearWorkingDeal(Direction direction, Int first, Int second);
    Int EnactWorkingDeal(Int first, Int second);
    void UpdateDiploModifiers(const Instance& deal, Int first, Int second);

    [[nodiscard]] Instance* GetDealByID(Id deal_id) const;
    [[nodiscard]] const Item* GetDealItemByID(Id deal_id, Id item_id) const;
    [[nodiscard]] const std::vector<Instance*>& GetPlayerDeals(Int player) const;
    [[nodiscard]] std::vector<Instance*>* EditPlayerDeals(Int player);
    [[nodiscard]] bool PlayersHaveDeal(Int first, Int second) const;
    void AddDeal(std::unique_ptr<Instance> deal);
    void RemoveDealFromPlayers(const Instance* deal);
    std::size_t RemoveDeal(std::size_t index);
    void RemoveExpiredDeals();
    void DoTurn(Int player);

private:
    Context& context_;
    std::vector<std::unique_ptr<Instance>> deals_;
    std::vector<std::pair<Int, std::vector<Instance*>>> players_;
    std::vector<std::pair<Int, std::vector<WorkingDeal>>> working_;
};

}  // namespace c6::deals

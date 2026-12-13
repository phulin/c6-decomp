#pragma once

#include "c6/stockpile.hpp"
#include "c6/treasury.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace c6 { struct PlayerEspionage; struct WorkerCityID; }
namespace c6::diplomacy { struct Manager; }
namespace c6::congress { struct Player; }
namespace c6::elimination { struct Captivity; }
namespace c6::relics { struct Player; struct Culture; }
namespace c6::plot_yield { struct Definitions; }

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
    bool major = true;
    Int team = -1, suzerain = -1;

    congress::Player* congress = nullptr;
    Int traded_favor = 0;
    elimination::Captivity* captivity = nullptr;
    PlayerEspionage* espionage = nullptr;
    relics::Player* culture = nullptr;

    void BeginExportResource(Int resource, Int amount);
    void EndExportResource(Int resource, Int amount);
    void BeginImportResource(Int resource, Int amount);
    void EndImportResource(Int resource, Int amount);
};

struct Treaties;
struct CityTrade;
struct Item;
struct Instance;
class Manager;
using Items = std::vector<std::unique_ptr<Item>>;
enum class Reason {
    players, gold, gold_per_turn, resources, favor, captive, city, duplicate_city, great_work, slots
};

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

    // Borrow the game-level treaty bindings through destruction of all deals.
    Treaties* treaties = nullptr;
    CityTrade* city_trade = nullptr;
    [[nodiscard]] bool AtWar(Int first, Int second) const;

    // Supply loaded resource rows for the proposal stream.
    const plot_yield::Definitions* definitions = nullptr;

    // IsAllowDurationTrade. A missing definition is equivalent to false.
    bool gold_duration = false, resource_duration = false;
    diplomacy::Manager* sessions = nullptr;
    bool registered = true; // Standalone proposal streams use the initialized factories.
    std::function<void(Id event, Int from, Int to, Int action)> report_session{};
    std::function<Int(Int viewer, const Item&)> desirability{};

    [[nodiscard]] bool Valid(Int player) const;
    [[nodiscard]] bool Alive(Int player) const;
    [[nodiscard]] bool Accumulates(Int resource) const;
};

struct Parameter {
    Id bits = 0;
    std::uint16_t tag = 2; // Host inline int32 or uint32 (3).
    bool operator==(const Parameter&) const = default;
};

using Parameters = std::map<Id, Parameter>;

// Mirrors the table and optionally forwards each Lua write to a synchronous sink.
struct PossibleTable {
    Id type = 0, subtype = 0;
    Int duration = 0, max_amount = 0;
    bool valid = false;
    Int validation_result = 0;
    std::optional<Reason> reason{};
    std::optional<Int> desirability{};
    std::optional<Id> for_type{};
    std::optional<Int> description_id{};
    Parameters parameters{};
    using Text = std::optional<std::string>;
    std::vector<std::string> validation_messages{}; // Local diagnostics, separate from the Lua field.
    Text subtype_name{}, for_type_name{}, display_name{}, tooltip{};

    // Views and parameter references are borrowed for the duration of set_field.
    struct ParameterTable { const Parameters& values; bool flag; };
    using Field = std::variant<std::monostate, Int, bool, std::string_view, ParameterTable>;
    std::function<void(std::string_view, Field)> set_field{};
    std::function<std::string(std::string_view, std::span<const std::string_view>)> localize{};
    std::function<Text(Id action)> action_name{};
    std::function<const char*(const Item&, std::span<char>)> value_id{}, value_name_id{};
    std::function<Text(Int owner, Int name)> citizen_name{};
    std::function<std::string(Int player)> leader_name{};
    const relics::Culture* culture = nullptr;
    std::function<Text(Int definition)> work_name{};

    void Write(std::string_view key, Field value) const {
        if (set_field) set_field(key, value);
    }
    void WriteText(std::string_view key, const Text& value) const {
        Write(key, value ? Field{std::string_view{*value}} : Field{});
    }
    void SetForType(Id value) {
        for_type = value;
        Write("ForType", Int(value));
    }
};

struct Item {
    [[nodiscard]] bool IsChild() const;
    void SetParent(const Item*);
    [[nodiscard]] Item* EditParent();
    void SetPlayers(Int sender, Int recipient);
    [[nodiscard]] const Parameters& GetParameters() const;
    [[nodiscard]] Parameters& EditParameters();
    [[nodiscard]] virtual bool HasPossibleValues() const { return false; }
    [[nodiscard]] virtual bool HasPossibleDurations() const { return false; }
    [[nodiscard]] virtual bool HasPossibleAmounts() const { return false; }
    virtual void SetPossibleTableItems(PossibleTable&, Int viewer = -1) const;

    [[nodiscard]] Id GetID() const;
    void SetID(Id value);
    [[nodiscard]] Id GetParentID() const;
    void SetParentID(Id value);
    [[nodiscard]] Instance* GetDeal() const;
    void SetDeal(Instance* value);
    [[nodiscard]] Int GetFromPlayer() const;
    void SetFromPlayer(Int value);
    [[nodiscard]] Int GetToPlayer() const;
    void SetToPlayer(Int value);
    [[nodiscard]] Int GetDuration() const;
    void SetDuration(Int value);
    [[nodiscard]] Int GetEnactedTurn() const;
    [[nodiscard]] Id GetSubType() const;
    void SetSubType(Id value);
    [[nodiscard]] bool IsLocked() const;
    void SetLocked(bool value);
    [[nodiscard]] bool IsUnacceptable() const;
    void SetUnacceptable(bool value);
    [[nodiscard]] virtual Int GetAmount() const;
    [[nodiscard]] virtual Int GetMaxAmount() const;
    [[nodiscard]] virtual Int GetMinAmount() const;
    virtual void SetAmount(Int);
    virtual void SetValueType(const Parameter& value);
    [[nodiscard]] virtual Id GetValueCategory() const;
    [[nodiscard]] virtual bool IsMutuallyExclusiveWith(const Item&) const;
    virtual void MakeAssociated(std::vector<std::unique_ptr<Item>>& out) const;
    [[nodiscard]] virtual bool ValidateAssociated(Item&) const;
    [[nodiscard]] bool ValidateAssociated(std::span<Item* const> associated) const;

    Context& context;
    Id id = 0;
    Id parent_id = 0;
    Instance* deal = nullptr;
    Id stored_type = 0, subtype = 0;
    Int enacted_turn = -1;
    bool from_renewed = false, to_renewed = false, locked = false, unacceptable = false;
    Parameters parameters{};
    static constexpr Id value_key = 0x234988cf;
    Int from, to, duration, amount;

    explicit Item(Context& context);
    Item(Context& context, Int from, Int to, Int duration, Int amount)
        : context(context), from(from), to(to), duration(duration), amount(amount) {}
    Item(const Item&) = delete;
    virtual ~Item() = default;

    [[nodiscard]] virtual Id GetType() const { return 0; } // Local custom items.
    [[nodiscard]] virtual bool IsBidirectional() const;
    [[nodiscard]] Int GetOtherPlayer(Int player) const;
    [[nodiscard]] virtual bool IsEquivalent(const Item&) const;
    [[nodiscard]] virtual bool IsAssociatedWith(const Item&) const;
    virtual Item& Assign(const Item&);
    virtual void Read(std::istream&);
    virtual void Write(std::ostream&) const;
    virtual void ReadParameters(std::istream&);
    virtual void WriteParameters(std::ostream&) const;
    [[nodiscard]] Parameter GetValueType() const;
    [[nodiscard]] const Item* GetParent() const;
    [[nodiscard]] Id GetParentType() const;
    [[nodiscard]] Int GetEndTurn() const;
    [[nodiscard]] bool IsEnacted() const;
    [[nodiscard]] virtual bool IsExpired() const;
    [[nodiscard]] virtual Int IsValid(const Instance* proposal) const;
    virtual void Enact(Id deal_id);
    virtual void PostEnact(Id deal_id);
    virtual void OnRemoveFromDeal(Instance& old_deal);
    virtual void DoTurn(Id deal_id) = 0;

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::Item::Instance
public:
    // XP2 declaration 0x2c71d80
    // XP2 declaration 0x2c71da0
    virtual ~Item();  // virtual slot 0
    // No separate body
    virtual uint GetType() const = 0;  // virtual slot 2
    // XP2 declaration 0x2c72520
    virtual const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 5
    // XP2 declaration 0x2c72530
    virtual const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 6
    // No separate body
    GameCore::Diplomacy::Deal::Instance * EditDeal();
    // XP2 declaration 0x2c72540
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c72550
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
    // No separate body
    virtual void DoTurn(uint) = 0;  // virtual slot 19
    // No separate body
    virtual const char * ItemDescription(char *, size_t) const = 0;  // virtual slot 22
    // XP2 declaration 0x2c726a0
    virtual void MakeLoggingDescription(char * pszBuffer, uint uiBufferSize);  // virtual slot 23
    // No separate body
    virtual bool HasPossibleValues() const = 0;  // virtual slot 29
    // No separate body
    virtual bool HasPossibleDurations() const = 0;  // virtual slot 30
    // No separate body
    virtual bool HasPossibleAmounts() const = 0;  // virtual slot 31
#endif // XP2 scaffold
};

struct Gold final : Item {
    static void CreatePossible(const Manager&, const Instance*, Int from, Int to, Id subtype, Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    [[nodiscard]] static Id TranslateValueType(Id subtype, Id value);
    [[nodiscard]] Int GetAmount() const override;
    void SetAmount(Int value) override;
    [[nodiscard]] Id GetValueCategory() const override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Item& other) const override;

    using Item::Item;
    static constexpr Id type = 0x05eb0df7;
    explicit Gold(Context&);
    static std::unique_ptr<Gold> Create(Context&);
    ~Gold() override;
    [[nodiscard]] Id GetType() const override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    Gold& Assign(const Item&) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;
    [[nodiscard]] Int GetMaxAmount() const override;
    [[nodiscard]] Int IsValid(const Instance* proposal) const override;
    void Enact(Id deal_id) override;
    void DoTransfer();
    void DoTurn(Id deal_id) override;

private:
    friend class Manager;
    void BindLookup(Id deal_id);
    // Mirrors the manager lookup in each participant's TreasuryInputs.
    std::optional<GoldDealKey> lookup_;

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::Item::Gold
public:
    // XP2 declaration 0x2c70ec0
    virtual ~Gold();  // virtual slot 0
    // XP2 declaration 0x2c70e10
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c70bf0
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c70c20
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

struct Resources final : Item {
    static void CreatePossible(const Manager&, const Instance*, Int from, Int to, Id subtype, Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(PossibleTable&, Int viewer = -1) const override;
    [[nodiscard]] Int GetResource() const;
    void SetResource(Int index);
    [[nodiscard]] Int GetAmount() const override;
    void SetAmount(Int value) override;
    [[nodiscard]] Id GetValueCategory() const override;
    [[nodiscard]] static Int TranslateValueType(const plot_yield::Definitions& defs, Id, Id value);
    void SetValueType(const Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Item& other) const override;

    static constexpr Id type = 0xc03f9783;
    Int resource; // Live index, the value_key parameter of a resource item.
    explicit Resources(Context&);
    static std::unique_ptr<Resources> Create(Context&);
    static bool CanTrade(const plot_yield::Definitions&, Id resource);
    [[nodiscard]] Id GetType() const override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    Resources& Assign(const Item&) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;
    void ReadParameters(std::istream&) override;
    void WriteParameters(std::ostream&) const override;
    Resources(Context& context, Int from, Int to, Int duration, Int amount, Int resource)
        : Item(context, from, to, duration, amount), resource(resource) {}
    ~Resources() override;
    [[nodiscard]] static Int GetRemainingResourceAmount(const Context& context, Int player,
                                                        Int resource, const Instance* proposal);
    [[nodiscard]] Int GetMaxAmount() const override;
    [[nodiscard]] Int IsValid(const Instance* proposal) const override;
    void Enact(Id deal_id) override;
    void DoTurn(Id deal_id) override;
    void Revoke();

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::Item::Resources
public:
    // XP2 declaration 0x2c72d70
    virtual ~Resources();  // virtual slot 0
    // XP2 declaration 0x2c72f50
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c73780
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c737c0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

struct Instance {
    ~Instance();
    [[nodiscard]] Items& EditItems();
    [[nodiscard]] Int GetItemIDs(std::vector<Id>& out) const;
    [[nodiscard]] Item* EditItemByID(Id id);
    [[nodiscard]] Item* EditItemParent(Item* item);
    [[nodiscard]] const Item* GetItemParent(const Item* item) const;
    [[nodiscard]] Item* EditItemByType(Int from, Int to, Id type, Id subtype);
    [[nodiscard]] Item* EditItemByValue(Int from, Int to, Id type, Id subtype, Id value);
    [[nodiscard]] const Item* FindItemByValue(Int from, Int to, Id type, Id subtype, Id value) const;
    [[nodiscard]] const Item* FindEnactedItemByValue(Int from, Int to, Id type, Id subtype, Id value) const;
    void ClearItemsByValue(Int from, Int to, Id type, Id subtype, Id value);
    void AddItems(Items& terms);
    bool RemoveMutuallyExclusiveItems(const Item& keep);
    bool RemoveItemIndex(Id index);
    bool RemoveInvalidItems(std::span<Item* const> exclude = {});
    Int Validate();
    void SetUnacceptableItem(Int index);
    void SetUnacceptableItemByID(Id id);
    [[nodiscard]] bool HasUnacceptableItems() const;

    [[nodiscard]] Id GetID() const;
    void SetID(Id value);
    [[nodiscard]] Int GetPlayer1() const;
    [[nodiscard]] Int GetPlayer2() const;
    [[nodiscard]] bool IsDemand() const;
    void SetIsDemand(bool value);
    [[nodiscard]] bool IsGift() const;
    void SetIsGift(bool value);
    [[nodiscard]] Int GetItemCount() const;
    [[nodiscard]] auto GetItems() const -> const std::vector<std::unique_ptr<Item>>&;
    void SetUnacceptableItems(std::span<const Int> indices);
    void ClearItemsByType(Int from, Int to, Id type, Id subtype);

    Context& context;
    Id id = 0;
    Int first, second;
    bool enacted = false;
    bool demand = false;
    bool gift = false;
    std::vector<std::unique_ptr<Item>> items;

    explicit Instance(Context& context);
    Instance(Context& context, Int first, Int second)
        : context(context), first(first), second(second) {}
    Instance(const Instance&);
    Instance& Assign(const Instance&);
    [[nodiscard]] bool IsEquivalent(const Instance&) const;
    static constexpr Id any_type = 0xc4facbf2;
    [[nodiscard]] Int GetItemCount(Int from, Int to, Id type, Id value) const;
    [[nodiscard]] const Item* FindItemByType(Int from, Int to, Id type, Id subtype = 0) const;
    [[nodiscard]] const Item* FindEnactedItemByType(Int from, Int to, Id type, Id subtype = 0) const;
    [[nodiscard]] const Item* FindEquivalent(const Item&, std::span<const Item* const> exclude = {}) const;
    bool FindAssociatedItems(const Item&, std::vector<Item*>&) const;
    bool RemoveItemByID(Id);
    bool RemoveItemByPointer(Item*);
    Item* AddItem(Id type);
    Item* AddItem(std::unique_ptr<Item>&);
    Item* AddItem(std::unique_ptr<Item>&&);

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

struct ItemCreator {
    using Create = std::unique_ptr<Item> (*)(Context&);
    using Generate = void (*)(const Manager&, const Instance*, Int, Int, Id, Items&);
    using Translate = Id (*)(const Context&, Id, Id);
    Create create;
    Generate generate;
    Translate translate;
    ItemCreator(Create, Generate, Translate);

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::ItemCreator
public:
    // No separate body
    ItemCreator();
#endif // XP2 scaffold
};

struct PlayerDeals {
    Int player = -1;
    std::vector<Instance*> active{};
    PlayerDeals();
    ~PlayerDeals();
    PlayerDeals(PlayerDeals&&) noexcept;
    PlayerDeals& operator=(PlayerDeals&&) noexcept;
};

struct WorkingDeal {
    WorkingDeal();
    ~WorkingDeal();
    WorkingDeal(WorkingDeal&&) noexcept;
    WorkingDeal& operator=(WorkingDeal&&) noexcept;
    Int other;
    std::unique_ptr<Instance> outgoing{}, incoming{};

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::WorkingDeal
public:
    // No separate body
    WorkingDeal(const GameCore::Diplomacy::Deal::WorkingDeal &);
    // No separate body
    GameCore::Diplomacy::Deal::WorkingDeal & operator=(const GameCore::Diplomacy::Deal::WorkingDeal &);
#endif // XP2 scaffold
};

struct PlayerWorkingDeals {
    Int player = -1;
    std::vector<WorkingDeal> proposals{};
    PlayerWorkingDeals();
    ~PlayerWorkingDeals();
    PlayerWorkingDeals(PlayerWorkingDeals&&) noexcept;
    PlayerWorkingDeals& operator=(PlayerWorkingDeals&&) noexcept;
};

class Manager {
public:
    explicit Manager(Context& context) : context_(context) { Initialize(); }
    void Initialize();
    void Uninitialize();
    using ParameterManager = std::map<Id, std::string_view>;
    [[nodiscard]] const ParameterManager& GetParameterManager() const;
    [[nodiscard]] Id GetItemValueType(Id type, Id subtype, Id value) const;
    void CreatePossibleDealItems(const Instance*, Int from, Int to, Id type, Id subtype, Items&) const;
    void GetPossibleDealItems(const Instance*, Int from, Int to, Id type, Id subtype, Items&) const;
    void GetPossibleDealItems(const Instance*, Int from, Int to, Id type, Items&) const;
    Int CreateDiplomacySession(Int action, const Instance&, Int from, Int to, diplomacy::Manager&) const;
    Id next_id = 1000;

    [[nodiscard]] Context& GetContext() const { return context_; }
    [[nodiscard]] static std::unique_ptr<Item> CreateDealItem(Context&, Id type);
    [[nodiscard]] bool AreWorkingDealsEqual(Int first, Int second);
    void CopyIncomingToOutgoingWorkingDeal(Int first, Int second);
    [[nodiscard]] std::unique_ptr<Instance> CreateDeal(Int first, Int second) const;
    [[nodiscard]] std::vector<WorkingDeal>* EditPlayerWorkingDeals(Int player);
    [[nodiscard]] WorkingDeal* EditPlayerWorkingDeals(Int first, Int second);
    [[nodiscard]] Instance* GetWorkingDeal(Direction direction, Int first, Int second);
    std::unique_ptr<Instance> RemoveWorkingDeal(Direction direction, Int first, Int second);
    void ClearWorkingDeal(Direction direction, Int first, Int second);
    Int EnactWorkingDeal(Int first, Int second);
    void UpdateDiploModifiers(const Instance& deal, Int first, Int second);

    [[nodiscard]] const Item* FindDealItemByType(Int from, Int to, Id type, Id subtype = 0) const;
    [[nodiscard]] Instance* GetDealByID(Id deal_id) const;
    [[nodiscard]] const Item* GetDealItemByID(Id deal_id, Id item_id) const;
    [[nodiscard]] const std::vector<Instance*>& GetPlayerDeals(Int player) const;
    [[nodiscard]] std::vector<Instance*>* EditPlayerDeals(Int player);
    [[nodiscard]] bool PlayersHaveDeal(Int first, Int second) const;
    void AddDeal(std::unique_ptr<Instance> deal);
    void RemoveDealFromPlayers(const Instance* deal);
    std::size_t RemoveDeal(std::size_t index);
    // The native pointer overload erases ownership only. Unlink the player views first.
    std::size_t EraseOwnedDeal(const Instance*);
    void RemoveDealByPointer(const Instance*);
    void RemoveExpiredDeals();
    bool Read(std::istream&);
    bool Write(std::ostream&) const;
    void DoTurn(Int player);

private:
    Context& context_;
    std::vector<std::unique_ptr<Instance>> deals_;
    std::vector<PlayerDeals> players_;
    std::vector<PlayerWorkingDeals> working_;
    ParameterManager parameters_;
    std::vector<Id> candidate_order_;

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Deal::Manager
public:
    // XP2 declaration 0x2c75ae0
    static void Log(const char * pszMessage);
    // XP2 declaration 0x2c75b30
    static bool IsLoggingEnabledA();
    // XP2 declaration 0x2c75b60
    static c6::deals::Manager::ILogFile * GetLogFile();
#endif // XP2 scaffold
};

}  // namespace c6::deals

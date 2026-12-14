#pragma once

#include "XP2/Types.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/PropertyManagerAccessor.hpp"

#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"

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

namespace GameCore::Player { struct Espionage; }
namespace Simulation { struct WorkerCityID; }
namespace GameCore::Diplomacy { struct Manager; }
namespace GameCore::Player { struct Congress; }
namespace Simulation::Elimination { struct Captivity; }
namespace Simulation::Relics { struct Player; struct Culture; }
namespace GameCore::AI { struct ValueManager; }

namespace Simulation::Deals {

using Int = std::int32_t;
using Id = std::uint32_t;

struct Player {
    GameCore::Player::Treasury& treasury;
    TreasuryInputs& gold;
    GameCore::Player::Resources& resources;
    ResourceEffects effects{};
    std::function<void(Int, Int)> import_started{};
    bool valid = true;
    bool alive = true;
    bool major = true;
    Int team = -1, suzerain = -1;

    GameCore::Player::Congress* congress = nullptr;
    Int traded_favor = 0;
    Elimination::Captivity* captivity = nullptr;
    GameCore::Player::Espionage* espionage = nullptr;
    Relics::Player* culture = nullptr;

    void BeginExportResource(Int resource, Int amount);
    void EndExportResource(Int resource, Int amount);
    void BeginImportResource(Int resource, Int amount);
    void EndImportResource(Int resource, Int amount);
};

struct Treaties;
struct CityTrade;
}

namespace GameCore::Diplomacy::Deal::Item { struct Instance; }

namespace GameCore::Diplomacy::Deal {

struct Instance;

class Manager;

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::Deals {
using Items = std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>>;
enum class Reason {
    players, gold, gold_per_turn, resources, favor, captive, city, duplicate_city, great_work, slots
};

// Keep the context, players and all borrowed inputs live through item destruction.
// Callbacks are synchronous and must preserve the containers being visited.
struct Context {
    Int turn = 0;
    bool initialized = true;
    std::map<Int, Player> players;
    std::span<const std::optional<GameCore::Definition::Resource_Consumption>> consumption{};
    std::function<void(Reason)> reject{};
    std::function<void(Int, Int, const GameCore::Diplomacy::Deal::Item::Instance&)> war_expiration{};
    std::function<void(Int, Int, const GameCore::Diplomacy::Deal::Instance&)> enacted{};
    std::function<void(Int, Int)> demand{};
    std::function<void(Int, Int, Id)> report_expired{};
    std::function<void(Int, Int)> report_enacted{};
    std::function<void(Int, Int)> recheck_visibility{};

    Int lopsided_threshold = 10;
    std::function<Int(Int, const GameCore::Diplomacy::Deal::Instance&)> evaluate_q8{};
    std::function<void(Int, Int, Int)> change_one_sided_value{};

    // Borrow the game-level treaty bindings through destruction of all deals.
    Treaties* treaties = nullptr;
    CityTrade* city_trade = nullptr;
    [[nodiscard]] bool AtWar(Int first, Int second) const;

    // Supply loaded resource rows for the proposal stream.
    const GameCore::AI::ValueManager* definitions = nullptr;

    // IsAllowDurationTrade. A missing definition is equivalent to false.
    bool gold_duration = false, resource_duration = false;
    GameCore::Diplomacy::Manager* sessions = nullptr;
    GameCore::Exports::Context* messages = nullptr; // Borrowed from DealMessages::Bind.
    bool registered = true; // Standalone proposal streams use the initialized factories.
    std::function<void(Id event, Int from, Int to, Int action)> report_session{};
    std::function<Int(Int viewer, const GameCore::Diplomacy::Deal::Item::Instance&)> desirability{};

    // Standalone proposals also share the game context's parameter names.
    GameCore::Definition::PropertyManager parameter_manager{};

    // Optional UTF-8 text from the host language catalog. Missing entries retain their LOC keys.
    std::map<std::string, std::string, std::less<>> validation_text{};
    Int Reject(Data::TypedVariantMap* results, Reason reason, Int status = 0) const;

    [[nodiscard]] bool Valid(Int player) const;
    [[nodiscard]] bool Alive(Int player) const;
    [[nodiscard]] bool Accumulates(Int resource) const;
};

using Parameter = Data::TypedVariant;
using Parameters = Data::TypedVariantMap;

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
    std::function<const char*(const GameCore::Diplomacy::Deal::Item::Instance&, std::span<char>)> value_id{}, value_name_id{};
    std::function<Text(Int owner, Int name)> citizen_name{};
    std::function<std::string(Int player)> leader_name{};
    const Relics::Culture* culture = nullptr;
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

}

namespace GameCore::Diplomacy::Deal::Item {

struct Instance {
    [[nodiscard]] bool IsChild() const;
    void SetParent(const Instance*);
    [[nodiscard]] Instance* EditParent();
    void SetPlayers(Simulation::Deals::Int sender, Simulation::Deals::Int recipient);
    [[nodiscard]] const Simulation::Deals::Parameters& GetParameters() const;
    [[nodiscard]] Simulation::Deals::Parameters& EditParameters();
    [[nodiscard]] virtual bool HasPossibleValues() const { return false; }
    [[nodiscard]] virtual bool HasPossibleDurations() const { return false; }
    [[nodiscard]] virtual bool HasPossibleAmounts() const { return false; }
    virtual void SetPossibleTableItems(Simulation::Deals::PossibleTable&, Simulation::Deals::Int viewer = -1) const;

    [[nodiscard]] Simulation::Deals::Id GetID() const;
    void SetID(Simulation::Deals::Id value);
    [[nodiscard]] Simulation::Deals::Id GetParentID() const;
    void SetParentID(Simulation::Deals::Id value);
    [[nodiscard]] GameCore::Diplomacy::Deal::Instance* GetDeal() const;
    void SetDeal(GameCore::Diplomacy::Deal::Instance* value);
    [[nodiscard]] Simulation::Deals::Int GetFromPlayer() const;
    void SetFromPlayer(Simulation::Deals::Int value);
    [[nodiscard]] Simulation::Deals::Int GetToPlayer() const;
    void SetToPlayer(Simulation::Deals::Int value);
    [[nodiscard]] Simulation::Deals::Int GetDuration() const;
    void SetDuration(Simulation::Deals::Int value);
    [[nodiscard]] Simulation::Deals::Int GetEnactedTurn() const;
    [[nodiscard]] Simulation::Deals::Id GetSubType() const;
    void SetSubType(Simulation::Deals::Id value);
    [[nodiscard]] bool IsLocked() const;
    void SetLocked(bool value);
    [[nodiscard]] bool IsUnacceptable() const;
    void SetUnacceptable(bool value);
    [[nodiscard]] virtual Simulation::Deals::Int GetAmount() const;
    [[nodiscard]] virtual Simulation::Deals::Int GetMaxAmount() const;
    [[nodiscard]] virtual Simulation::Deals::Int GetMinAmount() const;
    virtual void SetAmount(Simulation::Deals::Int);
    virtual void SetValueType(const Simulation::Deals::Parameter& value);
    [[nodiscard]] virtual Simulation::Deals::Id GetValueCategory() const;
    [[nodiscard]] virtual bool IsMutuallyExclusiveWith(const Instance&) const;
    virtual void MakeAssociated(std::vector<std::unique_ptr<Instance>>& out) const;
    [[nodiscard]] virtual bool ValidateAssociated(Instance&) const;
    [[nodiscard]] bool ValidateAssociated(std::span<Instance* const> associated) const;

    Simulation::Deals::Context& context;
    Simulation::Deals::Id id = 0;
    Simulation::Deals::Id parent_id = 0;
    GameCore::Diplomacy::Deal::Instance* deal = nullptr;
    Simulation::Deals::Id stored_type = 0, subtype = 0;
    Simulation::Deals::Int enacted_turn = -1;
    bool from_renewed = false, to_renewed = false, locked = false, unacceptable = false;
    Simulation::Deals::Parameters parameters{};
    static constexpr Simulation::Deals::Id value_key = 0x234988cf;
    Simulation::Deals::Int from, to, duration, amount;

    explicit Instance(Simulation::Deals::Context& context);
    Instance(Simulation::Deals::Context& context, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Int duration, Simulation::Deals::Int amount)
        : context(context), from(from), to(to), duration(duration), amount(amount) {}
    Instance(const Instance&) = delete;
    virtual ~Instance() = default;

    [[nodiscard]] virtual Simulation::Deals::Id GetType() const { return 0; } // Local custom items.
    [[nodiscard]] virtual bool IsBidirectional() const;
    [[nodiscard]] Simulation::Deals::Int GetOtherPlayer(Simulation::Deals::Int player) const;
    [[nodiscard]] virtual bool IsEquivalent(const Instance&) const;
    [[nodiscard]] virtual bool IsAssociatedWith(const Instance&) const;
    virtual Instance& Assign(const Instance&);
    virtual void Read(std::istream&);
    virtual void Write(std::ostream&) const;
    virtual void ReadParameters(std::istream&);
    virtual void WriteParameters(std::ostream&) const;
    [[nodiscard]] Simulation::Deals::Parameter GetValueType() const;
    [[nodiscard]] const Instance* GetParent() const;
    [[nodiscard]] Simulation::Deals::Id GetParentType() const;
    [[nodiscard]] Simulation::Deals::Int GetEndTurn() const;
    [[nodiscard]] bool IsEnacted() const;
    [[nodiscard]] virtual bool IsExpired() const;
    [[nodiscard]] virtual Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const;
    virtual void Enact(Simulation::Deals::Id deal_id);
    virtual void PostEnact(Simulation::Deals::Id deal_id);
    virtual void OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance& old_deal);
    virtual void DoTurn(Simulation::Deals::Id deal_id) = 0;

public:
    // XP2 declaration 0x2c71d80
    // XP2 declaration 0x2c71da0
    void Destruct();
    const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;
    const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c726a0
    void MakeLoggingDescription(char * pszBuffer, unsigned int uiBufferSize);
};

struct Gold final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    [[nodiscard]] static Simulation::Deals::Id TranslateValueType(Simulation::Deals::Id subtype, Simulation::Deals::Id value);
    [[nodiscard]] Simulation::Deals::Int GetAmount() const override;
    void SetAmount(Simulation::Deals::Int value) override;
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance& other) const override;

    using Instance::Instance;
    static constexpr Simulation::Deals::Id type = 0x05eb0df7;
    explicit Gold(Simulation::Deals::Context&);
    static std::unique_ptr<Gold> Create(Simulation::Deals::Context&);
    ~Gold() override;
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    Gold& Assign(const Instance&) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;
    [[nodiscard]] Simulation::Deals::Int GetMaxAmount() const override;
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    void Enact(Simulation::Deals::Id deal_id) override;
    void DoTransfer();
    void DoTurn(Simulation::Deals::Id deal_id) override;

private:
    friend class GameCore::Diplomacy::Deal::Manager;
    void BindLookup(Simulation::Deals::Id deal_id);
    // Mirrors the manager lookup in each participant's TreasuryInputs.
    std::optional<Simulation::GoldDealKey> lookup_;

public:
    // XP2 declaration 0x2c70bf0
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70c20
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70e10
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c70ec0
    void Destruct();
};

struct Resources final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(Simulation::Deals::PossibleTable&, Simulation::Deals::Int viewer = -1) const override;
    [[nodiscard]] Simulation::Deals::Int GetResource() const;
    void SetResource(Simulation::Deals::Int index);
    [[nodiscard]] Simulation::Deals::Int GetAmount() const override;
    void SetAmount(Simulation::Deals::Int value) override;
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;
    [[nodiscard]] static Simulation::Deals::Int TranslateValueType(const GameCore::AI::ValueManager& defs, Simulation::Deals::Id, Simulation::Deals::Id value);
    void SetValueType(const Simulation::Deals::Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance& other) const override;

    static constexpr Simulation::Deals::Id type = 0xc03f9783;
    Simulation::Deals::Int resource; // Live index, the value_key parameter of a resource item.
    explicit Resources(Simulation::Deals::Context&);
    static std::unique_ptr<Resources> Create(Simulation::Deals::Context&);
    static bool CanTrade(const GameCore::AI::ValueManager&, Simulation::Deals::Id resource);
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    Resources& Assign(const Instance&) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;
    void ReadParameters(std::istream&) override;
    void WriteParameters(std::ostream&) const override;
    Resources(Simulation::Deals::Context& context, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Int duration, Simulation::Deals::Int amount, Simulation::Deals::Int resource)
        : Instance(context, from, to, duration, amount), resource(resource) {}
    ~Resources() override;
    [[nodiscard]] static Simulation::Deals::Int GetRemainingResourceAmount(const Simulation::Deals::Context& context, Simulation::Deals::Int player,
                                                        Simulation::Deals::Int resource, const GameCore::Diplomacy::Deal::Instance* proposal);
    [[nodiscard]] Simulation::Deals::Int GetMaxAmount() const override;
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    void Enact(Simulation::Deals::Id deal_id) override;
    void DoTurn(Simulation::Deals::Id deal_id) override;
    void Revoke();

public:
    // XP2 declaration 0x2c72d70
    void Destruct();
    // XP2 declaration 0x2c72f50
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c73780
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c737c0
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
};

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

struct Instance {
    ~Instance();
    [[nodiscard]] Simulation::Deals::Items& EditItems();
    [[nodiscard]] Simulation::Deals::Int GetItemIDs(std::vector<Simulation::Deals::Id>& out) const;
    [[nodiscard]] GameCore::Diplomacy::Deal::Item::Instance* EditItemByID(Simulation::Deals::Id id);
    [[nodiscard]] GameCore::Diplomacy::Deal::Item::Instance* EditItemParent(GameCore::Diplomacy::Deal::Item::Instance* item);
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* GetItemParent(const GameCore::Diplomacy::Deal::Item::Instance* item) const;
    [[nodiscard]] GameCore::Diplomacy::Deal::Item::Instance* EditItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype);
    [[nodiscard]] GameCore::Diplomacy::Deal::Item::Instance* EditItemByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value);
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* FindItemByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) const;
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* FindEnactedItemByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) const;
    void ClearItemsByValue(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value);
    void AddItems(Simulation::Deals::Items& terms);
    bool RemoveMutuallyExclusiveItems(const GameCore::Diplomacy::Deal::Item::Instance& keep);
    bool RemoveItemIndex(Simulation::Deals::Id index);
    bool RemoveInvalidItems(std::span<GameCore::Diplomacy::Deal::Item::Instance* const> exclude = {});
    Simulation::Deals::Int Validate();
    void SetUnacceptableItem(Simulation::Deals::Int index);
    void SetUnacceptableItemByID(Simulation::Deals::Id id);
    [[nodiscard]] bool HasUnacceptableItems() const;

    [[nodiscard]] Simulation::Deals::Id GetID() const;
    void SetID(Simulation::Deals::Id value);
    [[nodiscard]] Simulation::Deals::Int GetPlayer1() const;
    [[nodiscard]] Simulation::Deals::Int GetPlayer2() const;
    [[nodiscard]] bool IsDemand() const;
    void SetIsDemand(bool value);
    [[nodiscard]] bool IsGift() const;
    void SetIsGift(bool value);
    [[nodiscard]] Simulation::Deals::Int GetItemCount() const;
    [[nodiscard]] auto GetItems() const -> const std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>>&;
    void SetUnacceptableItems(std::span<const Simulation::Deals::Int> indices);
    void ClearItemsByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype);

    Simulation::Deals::Context& context;
    Simulation::Deals::Id id = 0;
    Simulation::Deals::Int first, second;
    bool enacted = false;
    bool demand = false;
    bool gift = false;
    std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>> items;

    explicit Instance(Simulation::Deals::Context& context);
    Instance(Simulation::Deals::Context& context, Simulation::Deals::Int first, Simulation::Deals::Int second)
        : context(context), first(first), second(second) {}
    Instance(const Instance&);
    Instance& Assign(const Instance&);
    [[nodiscard]] bool IsEquivalent(const Instance&) const;
    static constexpr Simulation::Deals::Id any_type = 0xc4facbf2;
    [[nodiscard]] Simulation::Deals::Int GetItemCount(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id value) const;
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* FindItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype = 0) const;
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* FindEnactedItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype = 0) const;
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* FindEquivalent(const GameCore::Diplomacy::Deal::Item::Instance&, std::span<const GameCore::Diplomacy::Deal::Item::Instance* const> exclude = {}) const;
    bool FindAssociatedItems(const GameCore::Diplomacy::Deal::Item::Instance&, std::vector<GameCore::Diplomacy::Deal::Item::Instance*>&) const;
    bool RemoveItemByID(Simulation::Deals::Id);
    bool RemoveItemByPointer(GameCore::Diplomacy::Deal::Item::Instance*);
    GameCore::Diplomacy::Deal::Item::Instance* AddItem(Simulation::Deals::Id type);
    GameCore::Diplomacy::Deal::Item::Instance* AddItem(std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>&);
    GameCore::Diplomacy::Deal::Item::Instance* AddItem(std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>&&);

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

    [[nodiscard]] Simulation::Deals::Id GetNextItemID() const;
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* GetItemByID(Simulation::Deals::Id item_id) const;
    [[nodiscard]] Simulation::Deals::Int GetOtherPlayer(Simulation::Deals::Int player) const;
    [[nodiscard]] Simulation::Deals::Int IsValid(Data::TypedVariantMap* results = nullptr) const;
    [[nodiscard]] bool IsExpired() const;
    void ClearItems();
    std::size_t RemoveItem(std::size_t index);
    void RemoveExpiredItems();
    void Enact();
    void DoTurn(Simulation::Deals::Int player);
};

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::Deals {

enum class Direction { outgoing, incoming };

struct ItemCreator {
    using Create = std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance> (*)(Context&);
    using Generate = void (*)(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Int, Int, Id, Items&);
    using Translate = Id (*)(const Context&, Id, Id);
    Create create;
    Generate generate;
    Translate translate;
    ItemCreator(Create, Generate, Translate);

};

struct PlayerDeals {
    Int player = -1;
    std::vector<GameCore::Diplomacy::Deal::Instance*> active{};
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
    std::unique_ptr<GameCore::Diplomacy::Deal::Instance> outgoing{}, incoming{};

};

struct PlayerWorkingDeals {
    Int player = -1;
    std::vector<WorkingDeal> proposals{};
    PlayerWorkingDeals();
    ~PlayerWorkingDeals();
    PlayerWorkingDeals(PlayerWorkingDeals&&) noexcept;
    PlayerWorkingDeals& operator=(PlayerWorkingDeals&&) noexcept;
};

}

namespace GameCore::Diplomacy::Deal {

class Manager {
public:
    explicit Manager(Simulation::Deals::Context& context) : context_(context) { Initialize(); }
    void Initialize();
    void Uninitialize();
    using ILogFile = GameCore::Interfaces::ILogFile1;
    using ParameterManager = GameCore::Definition::PropertyManager;
    [[nodiscard]] const ParameterManager& GetParameterManager() const;
    [[nodiscard]] static Simulation::Deals::Id GetItemValueType(const Simulation::Deals::Context&, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value);
    [[nodiscard]] Simulation::Deals::Id GetItemValueType(Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Id value) const {
        return GetItemValueType(context_, type, subtype, value);
    }
    void CreatePossibleDealItems(const Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Items&) const;
    void GetPossibleDealItems(const Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype, Simulation::Deals::Items&) const;
    void GetPossibleDealItems(const Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Items&) const;
    Simulation::Deals::Int CreateDiplomacySession(Simulation::Deals::Int action, const Instance&, Simulation::Deals::Int from, Simulation::Deals::Int to, GameCore::Diplomacy::Manager&) const;
    Simulation::Deals::Id next_id = 1000;

    [[nodiscard]] Simulation::Deals::Context& GetContext() const { return context_; }
    [[nodiscard]] static std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance> CreateDealItem(Simulation::Deals::Context&, Simulation::Deals::Id type);
    [[nodiscard]] bool AreWorkingDealsEqual(Simulation::Deals::Int first, Simulation::Deals::Int second);
    void CopyIncomingToOutgoingWorkingDeal(Simulation::Deals::Int first, Simulation::Deals::Int second);
    [[nodiscard]] std::unique_ptr<Instance> CreateDeal(Simulation::Deals::Int first, Simulation::Deals::Int second) const;
    [[nodiscard]] std::vector<Simulation::Deals::WorkingDeal>* EditPlayerWorkingDeals(Simulation::Deals::Int player);
    [[nodiscard]] Simulation::Deals::WorkingDeal* EditPlayerWorkingDeals(Simulation::Deals::Int first, Simulation::Deals::Int second);
    [[nodiscard]] Instance* GetWorkingDeal(Simulation::Deals::Direction direction, Simulation::Deals::Int first, Simulation::Deals::Int second);
    std::unique_ptr<Instance> RemoveWorkingDeal(Simulation::Deals::Direction direction, Simulation::Deals::Int first, Simulation::Deals::Int second);
    void ClearWorkingDeal(Simulation::Deals::Direction direction, Simulation::Deals::Int first, Simulation::Deals::Int second);
    Simulation::Deals::Int EnactWorkingDeal(Simulation::Deals::Int first, Simulation::Deals::Int second);
    void UpdateDiploModifiers(const Instance& deal, Simulation::Deals::Int first, Simulation::Deals::Int second);

    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* FindDealItemByType(Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id type, Simulation::Deals::Id subtype = 0) const;
    [[nodiscard]] Instance* GetDealByID(Simulation::Deals::Id deal_id) const;
    [[nodiscard]] const GameCore::Diplomacy::Deal::Item::Instance* GetDealItemByID(Simulation::Deals::Id deal_id, Simulation::Deals::Id item_id) const;
    [[nodiscard]] const std::vector<Instance*>& GetPlayerDeals(Simulation::Deals::Int player) const;
    [[nodiscard]] std::vector<Instance*>* EditPlayerDeals(Simulation::Deals::Int player);
    [[nodiscard]] bool PlayersHaveDeal(Simulation::Deals::Int first, Simulation::Deals::Int second) const;
    void AddDeal(std::unique_ptr<Instance> deal);
    void RemoveDealFromPlayers(const Instance* deal);
    std::size_t RemoveDeal(std::size_t index);
    // The native pointer overload erases ownership only. Unlink the player views first.
    std::size_t EraseOwnedDeal(const Instance*);
    void RemoveDealByPointer(const Instance*);
    void RemoveExpiredDeals();
    bool Read(std::istream&);
    bool Write(std::ostream&) const;
    void DoTurn(Simulation::Deals::Int player);

private:
    Simulation::Deals::Context& context_;
    std::vector<std::unique_ptr<Instance>> deals_;
    std::vector<Simulation::Deals::PlayerDeals> players_;
    std::vector<Simulation::Deals::PlayerWorkingDeals> working_;
    std::vector<Simulation::Deals::Id> candidate_order_;

public:
    // XP2 declaration 0x2c75ae0
    static void Log(const char * pszMessage);
    // XP2 declaration 0x2c75b30
    static bool IsLoggingEnabledA();
    // XP2 declaration 0x2c75b60
    // DWARF: static GameCore::Diplomacy::Deal::Manager::ILogFile * GetLogFile();
    static ILogFile * GetLogFile();
};

} // namespace GameCore::Diplomacy::Deal

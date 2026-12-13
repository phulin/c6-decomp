#pragma once

#include "c6/deals.hpp"

namespace c6 { struct OffMapSpy; }
namespace c6::city_transfer { struct World; }
namespace c6::found_city { struct Record; }
namespace c6::relics { struct Buildings; }

namespace c6::deals {

struct Favor final : Item {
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
    static constexpr Id type = 0x89431d84;
    explicit Favor(Context&);
    static std::unique_ptr<Favor> Create(Context&);
    [[nodiscard]] Id GetType() const override;
    Favor& Assign(const Item&) override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    [[nodiscard]] Int GetMaxAmount() const override;
    [[nodiscard]] Int IsValid(const Instance*) const override;
    void DoTransfer();
    void Enact(Id) override;
    void DoTurn(Id) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Deal::Item::Favor
public:
    // XP2 declaration 0x2c70450
    virtual ~Favor();  // virtual slot 0
    // XP2 declaration 0x2c70400
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c702b0
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c702e0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

void RemoveOffMapSpy(PlayerEspionage&, const OffMapSpy&);

struct Captive final : Item {
    static void CreatePossible(const Manager&, const Instance*, Int from, Int to, Id subtype, Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(PossibleTable&, Int viewer = -1) const override;
    [[nodiscard]] Id GetValueCategory() const override;
    [[nodiscard]] static Id TranslateValueType(Id, Id value);
    void SetValueType(const Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Item& other) const override;

    static constexpr Id type = 0x9cadb110;
    explicit Captive(Context&);
    static std::unique_ptr<Captive> Create(Context&);
    [[nodiscard]] Id GetType() const override;
    [[nodiscard]] Int GetCapturedSpyIndex() const;
    void SetCapturedSpyIndex(Int name);
    Captive& Assign(const Item&) override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    [[nodiscard]] Int IsValid(const Instance*) const override;
    void Enact(Id) override;
    void DoTurn(Id) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Deal::Item::Captive
public:
    // XP2 declaration 0x2c6dc50
    // XP2 declaration 0x2c6dc60
    virtual ~Captive();  // virtual slot 0
    // XP2 declaration 0x2c6e460
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c6e390
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c6e450
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

[[nodiscard]] bool IsInCity(const relics::Buildings&, Int work);
[[nodiscard]] bool HasSlotsForGreatWorks(const relics::Player&, std::span<const Int> incoming,
                                         std::span<const Int> outgoing, Int candidate);
bool ReceiveGreatWork(relics::Player&, Int work);

struct GreatWork final : Item {
    static void CreatePossible(const Manager&, const Instance*, Int from, Int to, Id subtype, Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(PossibleTable&, Int viewer = -1) const override;
    [[nodiscard]] Id GetValueCategory() const override;
    [[nodiscard]] static Id TranslateValueType(Id, Id value);
    void SetValueType(const Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Item& other) const override;

    static constexpr Id type = 0x7b595c2d;
    Int retry = -1;
    explicit GreatWork(Context&);
    static std::unique_ptr<GreatWork> Create(Context&);
    [[nodiscard]] Id GetType() const override;
    [[nodiscard]] Int GetGreatWorkIndex() const;
    void SetGreatWorkIndex(Int work);
    GreatWork& Assign(const Item&) override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    [[nodiscard]] Int IsValid(const Instance*) const override;
    void Enact(Id) override;
    void PostEnact(Id) override;
    void DoTurn(Id) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Deal::Item::GreatWork
public:
    // XP2 declaration 0x2c71110
    // XP2 declaration 0x2c71120
    virtual ~GreatWork();  // virtual slot 0
    // XP2 declaration 0x2c71c30
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c71b40
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c71bc0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

struct CityTrade {
    using Record = found_city::Record;
    city_transfer::World& world;
    std::function<bool(const Record&)> delayed_death{};
    std::function<void(Int from, Record&)> ceded{}, transferred{};
    std::function<Int(const Record&, Int major)> penalty{};
    std::function<void(Record&, Int major, Int amount)> set_penalty{};
    // Collection order from GetResourcesExtractedByCity and GetGreatWorksInCity.
    std::function<std::vector<std::pair<Int, Int>>(WorkerCityID)> extraction{};
    std::function<std::vector<Int>(WorkerCityID)> works{};
};

struct Cities final : Item {
    static void CreatePossible(const Manager&, const Instance*, Int from, Int to, Id subtype, Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(PossibleTable&, Int viewer = -1) const override;
    [[nodiscard]] Id GetValueCategory() const override;
    [[nodiscard]] static Id TranslateValueType(Id, Id value);
    void SetValueType(const Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Item& other) const override;

    static constexpr Id type = 0xd384eeb7;
    static constexpr Id cede = 1;
    explicit Cities(Context&);
    static std::unique_ptr<Cities> Create(Context&);
    [[nodiscard]] Id GetType() const override;
    [[nodiscard]] Id GetCityID() const;
    void SetCityID(Id city);
    [[nodiscard]] WorkerCityID GetCityComponentID() const;
    [[nodiscard]] const found_city::Record* GetCity() const;
    found_city::Record* EditCity();
    Cities& Assign(const Item&) override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    [[nodiscard]] Int IsValid(const Instance*) const override;
    void Enact(Id) override;
    void DoTurn(Id) override;
    void OnRemoveFromDeal(Instance&) override;
    void MakeAssociated(std::vector<std::unique_ptr<Item>>&) const override;
    using Item::ValidateAssociated;
    bool ValidateAssociated(Item&) const override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Deal::Item::Cities
public:
    // XP2 declaration 0x2c6e5c0
    // XP2 declaration 0x2c6e5d0
    virtual ~Cities();  // virtual slot 0
    // XP2 declaration 0x2c6e970
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c6f800
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c6f830
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

} // namespace c6::deals

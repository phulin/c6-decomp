#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Deal/Instance.hpp"

namespace GameCore::Player { struct OffMapSpy; }
namespace Simulation::CityTransfer { struct World; }
namespace GameCore::City { struct Instance; }
namespace Simulation::Relics { struct Buildings; }

namespace GameCore::Diplomacy::Deal::Item {

struct Favor final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    [[nodiscard]] static Simulation::Deals::Id TranslateValueType(Simulation::Deals::Id subtype, Simulation::Deals::Id value);
    [[nodiscard]] Simulation::Deals::Int GetAmount() const override;
    void SetAmount(Simulation::Deals::Int value) override;
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance& other) const override;

    static constexpr Simulation::Deals::Id type = 0x89431d84;
    explicit Favor(Simulation::Deals::Context&);
    static std::unique_ptr<Favor> Create(Simulation::Deals::Context&);
    // Linux XP2 RVA 0x2c70450
    ~Favor() override = default;
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    Favor& Assign(const Instance&) override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    [[nodiscard]] Simulation::Deals::Int GetMaxAmount() const override;
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    void DoTransfer();
    void Enact(Simulation::Deals::Id) override;
    void DoTurn(Simulation::Deals::Id) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

public:
    // XP2 declaration 0x2c702b0
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c702e0
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70400
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
private:
    Simulation::Deals::Int amount = 0;
};

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

void RemoveOffMapSpy(GameCore::Player::Espionage&, const GameCore::Player::OffMapSpy&);

}

namespace GameCore::Diplomacy::Deal::Item {

struct Captive final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(Simulation::Deals::PossibleTable&, Simulation::Deals::Int viewer = -1) const override;
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;
    [[nodiscard]] static Simulation::Deals::Id TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value);
    void SetValueType(const Simulation::Deals::Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance& other) const override;

    static constexpr Simulation::Deals::Id type = 0x9cadb110;
    explicit Captive(Simulation::Deals::Context&);
    static std::unique_ptr<Captive> Create(Simulation::Deals::Context&);
    // Linux XP2 RVA 0x2c6dc50
    // Linux XP2 RVA 0x2c6dc60
    ~Captive() override = default;
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    [[nodiscard]] Simulation::Deals::Int GetCapturedSpyIndex() const;
    void SetCapturedSpyIndex(Simulation::Deals::Int name);
    Captive& Assign(const Instance&) override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    void Enact(Simulation::Deals::Id) override;
    void DoTurn(Simulation::Deals::Id) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

public:
    // XP2 declaration 0x2c6e390
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6e450
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6e460
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
};

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

[[nodiscard]] bool IsInCity(const Relics::Buildings&, Int work);
[[nodiscard]] bool HasSlotsForGreatWorks(const Relics::Player&, std::span<const Int> incoming,
                                         std::span<const Int> outgoing, Int candidate);
bool ReceiveGreatWork(Relics::Player&, Int work);

}

namespace GameCore::Diplomacy::Deal::Item {

struct GreatWork final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(Simulation::Deals::PossibleTable&, Simulation::Deals::Int viewer = -1) const override;
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;
    [[nodiscard]] static Simulation::Deals::Id TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value);
    void SetValueType(const Simulation::Deals::Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance& other) const override;

    static constexpr Simulation::Deals::Id type = 0x7b595c2d;
private:
    GameCore::GreatWorkListIndex held_work = static_cast<GameCore::GreatWorkListIndex>(-1);

public:
    explicit GreatWork(Simulation::Deals::Context&);
    static std::unique_ptr<GreatWork> Create(Simulation::Deals::Context&);
    // Linux XP2 RVA 0x2c71110
    // Linux XP2 RVA 0x2c71120
    ~GreatWork() override = default;
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    [[nodiscard]] Simulation::Deals::Int GetGreatWorkIndex() const;
    void SetGreatWorkIndex(Simulation::Deals::Int work);
    GreatWork& Assign(const Instance&) override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    void Enact(Simulation::Deals::Id) override;
    void PostEnact(Simulation::Deals::Id) override;
    void DoTurn(Simulation::Deals::Id) override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

public:
    // XP2 declaration 0x2c71b40
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c71bc0
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c71c30
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
};

} // namespace GameCore::Diplomacy::Deal::Item

namespace Simulation::Deals {

struct CityTrade {
    using Record = GameCore::City::Instance;
    CityTransfer::World& world;
    std::function<bool(const Record&)> delayed_death{};
    std::function<void(Int from, Record&)> ceded{}, transferred{};
    std::function<Int(const Record&, Int major)> penalty{};
    std::function<void(Record&, Int major, Int amount)> set_penalty{};
    // Collection order from GetResourcesExtractedByCity and GetGreatWorksInCity.
    std::function<std::vector<std::pair<Int, Int>>(WorkerCityID)> extraction{};
    std::function<std::vector<Int>(WorkerCityID)> works{};
};

}

namespace GameCore::Diplomacy::Deal::Item {

struct Cities final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(Simulation::Deals::PossibleTable&, Simulation::Deals::Int viewer = -1) const override;
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;
    [[nodiscard]] static Simulation::Deals::Id TranslateValueType(Simulation::Deals::Id, Simulation::Deals::Id value);
    void SetValueType(const Simulation::Deals::Parameter& value) override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance& other) const override;

    static constexpr Simulation::Deals::Id type = 0xd384eeb7;
    static constexpr Simulation::Deals::Id cede = 1;
    explicit Cities(Simulation::Deals::Context&);
    static std::unique_ptr<Cities> Create(Simulation::Deals::Context&);
    // Linux XP2 RVA 0x2c6e5c0
    // Linux XP2 RVA 0x2c6e5d0
    ~Cities() override = default;
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    [[nodiscard]] Simulation::Deals::Id GetCityID() const;
    void SetCityID(Simulation::Deals::Id city);
    [[nodiscard]] Simulation::WorkerCityID GetCityComponentID() const;
    [[nodiscard]] const GameCore::City::Instance* GetCity() const;
    GameCore::City::Instance* EditCity();
    Cities& Assign(const Instance&) override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    void Enact(Simulation::Deals::Id) override;
    void DoTurn(Simulation::Deals::Id) override;
    void OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance&) override;
    void MakeAssociated(std::vector<std::unique_ptr<Instance>>&) const override;
    using Instance::ValidateAssociated;
    bool ValidateAssociated(Instance&) const override;
    void Read(std::istream&) override;
    void Write(std::ostream&) const override;

public:
    // XP2 declaration 0x2c6e970
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6f800
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6f830
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
};

} // namespace GameCore::Diplomacy::Deal::Item

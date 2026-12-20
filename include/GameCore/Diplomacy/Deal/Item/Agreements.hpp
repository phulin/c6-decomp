#pragma once

#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"

namespace Simulation::CityTransfer { struct World; }
namespace GameCore::Diplomacy::Deal::Item { struct Agreements; }

namespace Simulation::Deals {

// Bind the diplomacy and research managers used by turn upkeep. The two
// definition lists map collection indices to hashes in the loaded rules.
struct Treaties {
    GameCore::Game::DiplomaticRelations& relations;
    std::span<const Id> technologies{}, alliances{};
    std::span<const Int> alive{}; // Manager iteration order, including minors.
    Int beaker_percentage = 10, min_war_turns = 10, peace_decay = 2000;
    bool permanent_war = false;
    std::function<Int(Int player)> science_q8{};
    std::function<void(Int player, Int target, Id war, bool)> send_war_action{};
    std::function<void(Int a, Int b)> meet{}, reset_occupied{}, unblock_influence{};
    std::function<bool(Int player)> can_receive_influence{};
    std::function<void(Int a, Int b, Int reason)> expel{};
    std::function<void(Int a, Int b, bool blocked)> visibility_blocker{};
    std::function<void(Id type, Int recipient, Int a, Int b)> notify_peace{};

    CityTransfer::World* transfers = nullptr; // When bound, replaces reset_occupied.

    // Ordered IsAgreement rows, their duration/legality bindings, and ordered war hashes.
    std::span<const Id> agreement_actions{}, wars{};
    const Diplomacy::WarContext* actions = nullptr;

    [[nodiscard]] Int TechIndex(Id value) const;
    [[nodiscard]] Id TechHash(Id value) const;
    [[nodiscard]] Int AllianceIndex(Id value) const;
    [[nodiscard]] Int GetPlayerWithAllianceType(Int player, Int type) const;
    [[nodiscard]] Int ComputeResearchAgreementTurns(Int a, Int b, Int tech) const;
    [[nodiscard]] bool IsDealItemValid(Int actor, const GameCore::Diplomacy::Deal::Item::Instance&) const;
    void SetAtWar(Context&, Int a, Int b, Int war_type);
    [[nodiscard]] bool CanMakePeaceWith(const Context&, Int a, Int b, bool ignore_duration,
                                        const char** failure = nullptr) const;
    void IndividualMakePeaceWith(Context&, Int a, Int b, bool ignore_duration);
    void MakePeaceWith(Context&, Int a, Int b, bool ignore_duration);
};

[[nodiscard]] bool IsActionTypeAlliance(Id action);

}

namespace GameCore::Diplomacy::Deal::Item {

struct Agreements final : Instance {
    static void CreatePossible(const GameCore::Diplomacy::Deal::Manager&, const GameCore::Diplomacy::Deal::Instance*, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Id subtype, Simulation::Deals::Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(Simulation::Deals::PossibleTable&, Simulation::Deals::Int viewer = -1) const override;
    [[nodiscard]] static Simulation::Deals::Id TranslateValueType(const Simulation::Deals::Context&, Simulation::Deals::Id subtype, Simulation::Deals::Id value);
    [[nodiscard]] Simulation::Deals::Id GetValueCategory() const override;

    static constexpr Simulation::Deals::Id type = 0x8bbf84cc;
    static constexpr Simulation::Deals::Id open_borders = 0xf18dfd9a, defensive_pact = 0x580f9d64;
    static constexpr Simulation::Deals::Id alliance = 0x6932036b, research = 0x607fb415, peace = 0x209afa81;
    static constexpr Simulation::Deals::Id joint_war = 0x236dda8a, third_party_war = 0xb4f62da2;
    static constexpr Simulation::Deals::Id war_type_key = 0xc9f3bfe3;

    explicit Agreements(Simulation::Deals::Context&);
    Agreements(Simulation::Deals::Context&, Simulation::Deals::Int from, Simulation::Deals::Int to, Simulation::Deals::Int duration, Simulation::Deals::Id action);
    ~Agreements() override;
    [[nodiscard]] static std::unique_ptr<Agreements> Create(Simulation::Deals::Context&);
    [[nodiscard]] Simulation::Deals::Id GetType() const override;
    [[nodiscard]] Simulation::Deals::Id GetAgreementType() const;
    void SetAgreementType(Simulation::Deals::Id action);
    [[nodiscard]] bool IsBidirectional() const override;
    [[nodiscard]] bool IsEquivalent(const Instance&) const override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Instance&) const override;
    [[nodiscard]] bool IsAssociatedWith(const Instance&) const override;
    using Instance::ValidateAssociated;
    bool ValidateAssociated(Instance&) const override;
    void MakeAssociated(std::vector<std::unique_ptr<Instance>>&) const override;
    Agreements& Assign(const Instance&) override;
    [[nodiscard]] static const Agreements* Find(const GameCore::Diplomacy::Deal::Manager&, Simulation::Deals::Int a, Simulation::Deals::Int b, Simulation::Deals::Id action);
    [[nodiscard]] Simulation::Deals::Int IsValid(const GameCore::Diplomacy::Deal::Instance* proposal, Data::TypedVariantMap* results = nullptr) const override;
    [[nodiscard]] bool IsStillValid() const;
    void Enact(Simulation::Deals::Id deal_id) override;
    void Revoke();
    void DoTurn(Simulation::Deals::Id deal_id) override;
    void WriteParameters(std::ostream&) const override;
    void ReadParameters(std::istream&) override;
    void Write(std::ostream&) const override;
    void Read(std::istream&) override;

private:
    friend struct Simulation::Deals::Treaties;
    [[nodiscard]] Simulation::Deals::Id Value() const;
    [[nodiscard]] Simulation::Deals::Treaties& State() const;

public:
    // XP2 declaration 0x2c6b6e0
    const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6d1b0
    const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;
    const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6d230
    const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6d2d0
    const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
};

} // namespace GameCore::Diplomacy::Deal::Item

#pragma once

#include "c6/relations.hpp"

namespace c6::deals {

struct Agreements;

// Bind the diplomacy and research managers used by turn upkeep. The two
// definition lists map collection indices to hashes in the loaded rules.
struct Treaties {
    diplomacy::DiplomaticRelations& relations;
    std::span<const Id> technologies{}, alliances{};
    std::span<const Int> alive{}; // Manager iteration order, including minors.
    Int beaker_percentage = 10, min_war_turns = 10, peace_decay = 2000;
    bool permanent_war = false;
    std::function<Int(Int player)> science_q8{};
    std::function<bool(Int actor, bool joint, Id war, Int other, Int target)> war_type_allowed{};
    std::function<bool(Int actor, Int target, Id war, bool, bool, Int)> can_declare{};
    std::function<void(Int player, Int target, Id war, bool)> send_war_action{};
    std::function<void(Int a, Int b)> meet{}, reset_occupied{}, unblock_influence{};
    std::function<bool(Int player)> can_receive_influence{};
    std::function<void(Int a, Int b, Int reason)> expel{};
    std::function<void(Int a, Int b, bool blocked)> visibility_blocker{};
    std::function<void(Id type, Int recipient, Int a, Int b)> notify_peace{};

    city_transfer::World* transfers = nullptr; // When bound, replaces reset_occupied.

    // Ordered IsAgreement rows, their duration/legality bindings, and ordered war hashes.
    std::span<const Id> agreement_actions{}, wars{};
    const diplomacy::WarContext* actions = nullptr;

    [[nodiscard]] Int TechIndex(Id value) const;
    [[nodiscard]] Id TechHash(Id value) const;
    [[nodiscard]] Int AllianceIndex(Id value) const;
    [[nodiscard]] Int GetPlayerWithAllianceType(Int player, Int type) const;
    [[nodiscard]] Int ComputeResearchAgreementTurns(Int a, Int b, Int tech) const;
    [[nodiscard]] bool IsDealItemValid(Int actor, const Item&) const;
    void SetAtWar(Context&, Int a, Int b, Int war_type);
    [[nodiscard]] bool CanMakePeaceWith(const Context&, Int a, Int b, bool ignore_duration,
                                        const char** failure = nullptr) const;
    void IndividualMakePeaceWith(Context&, Int a, Int b, bool ignore_duration);
    void MakePeaceWith(Context&, Int a, Int b, bool ignore_duration);
};

[[nodiscard]] bool IsActionTypeAlliance(Id action);

struct Agreements final : Item {
    static void CreatePossible(const Manager&, const Instance*, Int from, Int to, Id subtype, Items&);
    [[nodiscard]] bool HasPossibleValues() const override;
    [[nodiscard]] bool HasPossibleDurations() const override;
    [[nodiscard]] bool HasPossibleAmounts() const override;
    void SetPossibleTableItems(PossibleTable&, Int viewer = -1) const override;
    [[nodiscard]] static Id TranslateValueType(const Context&, Id subtype, Id value);
    [[nodiscard]] Id GetValueCategory() const override;

    static constexpr Id type = 0x8bbf84cc;
    static constexpr Id open_borders = 0xf18dfd9a, defensive_pact = 0x580f9d64;
    static constexpr Id alliance = 0x6932036b, research = 0x607fb415, peace = 0x209afa81;
    static constexpr Id joint_war = 0x236dda8a, third_party_war = 0xb4f62da2;
    static constexpr Id war_type_key = 0xc9f3bfe3;

    explicit Agreements(Context&);
    Agreements(Context&, Int from, Int to, Int duration, Id action);
    ~Agreements() override;
    [[nodiscard]] static std::unique_ptr<Agreements> Create(Context&);
    [[nodiscard]] Id GetType() const override;
    [[nodiscard]] Id GetAgreementType() const;
    void SetAgreementType(Id action);
    [[nodiscard]] bool IsBidirectional() const override;
    [[nodiscard]] bool IsEquivalent(const Item&) const override;
    [[nodiscard]] bool IsMutuallyExclusiveWith(const Item&) const override;
    [[nodiscard]] bool IsAssociatedWith(const Item&) const override;
    using Item::ValidateAssociated;
    bool ValidateAssociated(Item&) const override;
    void MakeAssociated(std::vector<std::unique_ptr<Item>>&) const override;
    Agreements& Assign(const Item&) override;
    [[nodiscard]] static const Agreements* Find(const Manager&, Int a, Int b, Id action);
    [[nodiscard]] Int IsValid(const Instance*) const override;
    [[nodiscard]] bool IsStillValid() const;
    void Enact(Id deal_id) override;
    void Revoke();
    void DoTurn(Id deal_id) override;
    void WriteParameters(std::ostream&) const override;
    void ReadParameters(std::istream&) override;
    void Write(std::ostream&) const override;
    void Read(std::istream&) override;

private:
    friend struct Treaties;
    [[nodiscard]] Id Value() const;
    [[nodiscard]] Treaties& State() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Deal::Item::Agreements
public:
    // XP2 declaration 0x2c6b260
    virtual ~Agreements();  // virtual slot 0
    // XP2 declaration 0x2c6d1b0
    virtual const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 5
    // XP2 declaration 0x2c6d1f0
    virtual const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 6
    // XP2 declaration 0x2c6b6e0
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;  // virtual slot 22
    // XP2 declaration 0x2c6d230
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 13
    // XP2 declaration 0x2c6d2d0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);  // virtual slot 14
#endif // XP2 scaffold
};

} // namespace c6::deals

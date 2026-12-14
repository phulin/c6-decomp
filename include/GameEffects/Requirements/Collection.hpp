#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/RequirementSystem.hpp"

namespace GameEffects::Requirements {

struct AlwaysMet final : ConstRequirement {
    AlwaysMet();
    ~AlwaysMet() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct NeverMet final : ConstRequirement {
    NeverMet();
    ~NeverMet() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

struct CollectionArguments {
    std::string collection_type{}, requirement_set{};
    std::int32_t minimum_count_q8 = 0, count_q8 = 0;
};

struct CollectionRules {
    GameEffects::RequirementSystem& system;
    std::vector<Modifiers::CollectionFactory> factories{};
    std::function<CollectionArguments(const Parameters&)> arguments{};
    std::function<Modifiers::Object(const Object&)> object{};
    bool Register(std::uint32_t type, std::string_view name);
};

}

namespace GameEffects::Requirements {

struct RequirementSetIsMet final : SimpleRequirement {
    // Linux XP2 RVA 0x254eea0
    explicit RequirementSetIsMet(Simulation::Requirements::CollectionRules& rules) : rules_(rules) {}
    ~RequirementSetIsMet() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool References(const Object&) const override;
private:
    Simulation::Requirements::CollectionRules& rules_;
    Simulation::Modifiers::Set set_{};
    Simulation::Requirements::Unsubscribe disconnect_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

class CollectionRequirement : public SimpleRequirement {
public:
    struct Item {
        Simulation::Modifiers::Object object;
        Simulation::Modifiers::Set set;
        GameCore::Message::Handle handle;
    };
    // Linux XP2 RVA 0x2451050
    explicit CollectionRequirement(Simulation::Requirements::CollectionRules& rules) : rules_(rules) {}
    ~CollectionRequirement() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    virtual bool CollectionRequirement_OnInitialize(const Simulation::Requirements::Parameters&);
    void UpdateRequirements();
    void OnCollectionUpdated();
    void OnRequirementStateChanged();
    const std::vector<Item>& GetRequirements() const;
    std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> GetInnerRequirementSets() const override;
    bool References(const Object&) const override;
private:
    GameCore::Message::Handle changed_, membership_;
    Simulation::Requirements::CollectionRules& rules_;
protected:
    using Int = std::int32_t;
    Simulation::Requirements::CollectionArguments args_{};
    Int CountMet() const;
private:
    std::shared_ptr<GameEffects::Collections::SimpleCollection> collection_{};
    std::vector<Item> items_{};
    void Disconnect();
};

struct CollectionAllMet final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    ~CollectionAllMet() override;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    std::uint32_t minimum_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2451030
    static void Construct();
};

struct CollectionAnyMet final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    ~CollectionAnyMet() override;
    static std::string_view GetTypeName();
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24518d0
    static void Construct();
};

struct CollectionCountAtLeast final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    ~CollectionCountAtLeast() override;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Int count_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24520d0
    static void Construct();
};

struct CollectionCountEquals final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    ~CollectionCountEquals() override;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    Int count_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24528d0
    static void Construct();
};

struct CollectionCountGreaterThan final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    ~CollectionCountGreaterThan() override;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Int count_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24530d0
    static void Construct();
};

} // namespace GameEffects::Requirements

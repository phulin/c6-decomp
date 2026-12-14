#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirement_system.hpp"

namespace c6::requirements {

struct AlwaysMetRequirement final : ConstRequirement {
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x2338ca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ae0
    void Destruct();
    // XP2 declaration 0x2450830
    static void Construct();
};

struct NeverMetRequirement final : ConstRequirement {
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    // XP2 declaration 0x233aa70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430be0
    void Destruct();
    // XP2 declaration 0x2454cb0
    static void Construct();
};

struct CollectionArguments {
    std::string collection_type{}, requirement_set{};
    std::int32_t minimum_count_q8 = 0, count_q8 = 0;
};

struct CollectionRules {
    modifiers::RequirementSystem& system;
    std::vector<modifiers::CollectionFactory> factories{};
    std::function<CollectionArguments(const Parameters&)> arguments{};
    std::function<modifiers::Object(const Object&)> object{};
    bool Register(std::uint32_t type, std::string_view name);
};

struct RequirementSetIsMet final : SimpleRequirement {
    // Linux XP2 RVA 0x254eea0
    explicit RequirementSetIsMet(CollectionRules& rules) : rules_(rules) {}
    ~RequirementSetIsMet() override;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool References(const Object&) const override;
private:
    CollectionRules& rules_;
    modifiers::Set set_{};
    Unsubscribe disconnect_{};

public:
    // XP2 declaration 0x23911e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23913a0
    // XP2 declaration 0x2391430
    void Destruct();
};

class CollectionRequirement : public SimpleRequirement {
public:
    struct Item {
        modifiers::Object object;
        modifiers::Set set;
        Unsubscribe disconnect;
    };
    // Linux XP2 RVA 0x2451050
    explicit CollectionRequirement(CollectionRules& rules) : rules_(rules) {}
    ~CollectionRequirement() override;
    bool OnInitialize(const Parameters&) override;
    virtual bool CollectionRequirement_OnInitialize(const Parameters&);
    void UpdateRequirements();
    void OnCollectionUpdated();
    void OnRequirementStateChanged();
    const std::vector<Item>& GetRequirements() const;
    std::vector<std::shared_ptr<RequirementSet>> GetInnerRequirementSets() const override;
    bool References(const Object&) const override;
protected:
    using Int = std::int32_t;
    CollectionArguments args_{};
    Int CountMet() const;
private:
    CollectionRules& rules_;
    modifiers::Object subject_{};
    std::shared_ptr<modifiers::SimpleCollection> collection_{};
    std::vector<Item> items_{};
    Unsubscribe changed_{}, membership_{};
    void Disconnect();

public:
    // XP2 declaration 0x2339540
    // XP2 declaration 0x23f8980
    void Destruct();
};

struct CollectionAllMet final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    std::uint32_t minimum_ = 0;

public:
    // XP2 declaration 0x2338d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b00
    void Destruct();
    // XP2 declaration 0x2451030
    static void Construct();
};

struct CollectionAnyMet final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    State Test() override;
    bool GetProgress(Int&, Int&) const override;

public:
    // XP2 declaration 0x2338f60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b20
    void Destruct();
    // XP2 declaration 0x24518d0
    static void Construct();
};

struct CollectionCountAtLeast final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
private:
    Int count_ = 0;

public:
    // XP2 declaration 0x2339120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b40
    void Destruct();
    // XP2 declaration 0x24520d0
    static void Construct();
};

struct CollectionCountEquals final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    Int count_ = 0;

public:
    // XP2 declaration 0x2339280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b60
    void Destruct();
    // XP2 declaration 0x24528d0
    static void Construct();
};

struct CollectionCountGreaterThan final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
private:
    Int count_ = 0;

public:
    // XP2 declaration 0x23393f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430b80
    void Destruct();
    // XP2 declaration 0x24530d0
    static void Construct();
};

} // namespace c6::requirements

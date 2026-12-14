#pragma once

#include "c6/requirements/requirement_system.hpp"

namespace c6::requirements {

struct AlwaysMetRequirement final : ConstRequirement {
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct NeverMetRequirement final : ConstRequirement {
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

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

};

struct CollectionAllMet final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    std::uint32_t minimum_ = 0;

};

struct CollectionAnyMet final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    State Test() override;
    bool GetProgress(Int&, Int&) const override;

};

struct CollectionCountAtLeast final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
private:
    Int count_ = 0;

};

struct CollectionCountEquals final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    Int count_ = 0;

};

struct CollectionCountGreaterThan final : CollectionRequirement {
    using CollectionRequirement::CollectionRequirement;
    static std::string_view GetTypeName();
    bool CollectionRequirement_OnInitialize(const Parameters&) override;
    State Test() override;
private:
    Int count_ = 0;

};

} // namespace c6::requirements

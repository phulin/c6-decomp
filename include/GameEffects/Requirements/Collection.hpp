#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/RequirementSystem.hpp"

namespace GameEffects::Requirements {

struct AlwaysMet final : ConstRequirement {
    AlwaysMet();
    ~AlwaysMet() override;
    static const char* GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct NeverMet final : ConstRequirement {
    NeverMet();
    ~NeverMet() override;
    static const char* GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

struct CollectionRules {
    GameEffects::RequirementSystem& system;
    bool Register(std::uint32_t type, std::string_view name);
};

}

namespace GameEffects::Requirements {

struct RequirementSetIsMet final : SimpleRequirement {
    // Linux XP2 RVA 0x254eea0
    RequirementSetIsMet() = default;
    ~RequirementSetIsMet() override;
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
    bool References(const Object&) const override;
private:
    Simulation::Modifiers::Set m_RequirementSet{};
    GameCore::Message::Handle m_OnRequirementSetStateChangedHandle;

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
    CollectionRequirement();
    ~CollectionRequirement() override;
    bool OnInitialize(const RequirementParameters&) override;
    virtual bool CollectionRequirement_OnInitialize(const RequirementParameters&);
    void UpdateRequirements();
    void OnCollectionUpdated();
    void OnRequirementStateChanged();
    const std::vector<Item>& GetRequirements() const;
    std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> GetInnerRequirementSets() const override;
    bool References(const Object&) const override;
private:
    GameCore::Message::Handle changed_, membership_;
    GameEffects::Instance* m_GameEffects;
    CollectionTypeId m_CollectionId;
    RequirementSetId m_RequirementSetId;
protected:
    using Int = std::int32_t;
    Int CountMet() const;
private:
    std::shared_ptr<GameEffects::Collections::SimpleCollection> collection_{};
    std::vector<Item> items_{};
    void Disconnect();
};

struct CollectionAllMet final : CollectionRequirement {
    CollectionAllMet();
    ~CollectionAllMet() override;
    static const char* GetTypeName();
    bool CollectionRequirement_OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    unsigned int m_MinimumCount;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct CollectionAnyMet final : CollectionRequirement {
    CollectionAnyMet();
    ~CollectionAnyMet() override;
    static const char* GetTypeName();
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct CollectionCountAtLeast final : CollectionRequirement {
    CollectionCountAtLeast();
    ~CollectionCountAtLeast() override;
    static const char* GetTypeName();
    bool CollectionRequirement_OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
private:
    int m_Count;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct CollectionCountEquals final : CollectionRequirement {
    CollectionCountEquals();
    ~CollectionCountEquals() override;
    static const char* GetTypeName();
    bool CollectionRequirement_OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;
private:
    int m_Count;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

struct CollectionCountGreaterThan final : CollectionRequirement {
    CollectionCountGreaterThan();
    ~CollectionCountGreaterThan() override;
    static const char* GetTypeName();
    bool CollectionRequirement_OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
private:
    int m_Count;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace c6::requirements {

enum State : std::int32_t { Met, NotMet, AlwaysMet, NeverMet, MetOnce };
using Unsubscribe = std::function<void()>;

// Synchronous local signal adapter. A subscriber may remove itself or another
// pending listener. New subscriptions take effect on the next dispatch.
template <class... Args>
class Signal {
public:
    using Callback = std::function<void(Args...)>;

    Unsubscribe Subscribe(Callback fn) {
        std::erase_if(slots_, [](const auto& slot) { return !*slot; });
        auto slot = std::make_shared<Callback>(std::move(fn));
        slots_.push_back(slot);
        return [weak = std::weak_ptr(slot)] {
            if (auto live = weak.lock()) {
                *live = {};
            }
        };
    }

    [[nodiscard]] bool Empty() const {
        return std::none_of(slots_.begin(), slots_.end(), [](const auto& slot) { return bool(*slot); });
    }

    void Emit(Args... args) const {
        const auto snapshot = slots_;
        for (const auto& slot : snapshot) {
            if (auto invoke = *slot) {
                invoke(args...);
            }
        }
    }

private:
    std::vector<std::shared_ptr<Callback>> slots_;
};

template<class Source>
using StateChanged = Signal<const Source*, State, State>;

struct ModifierObject {
    std::int32_t instance_id;
};
using Object = std::shared_ptr<const ModifierObject>;

struct Definition {
    std::int32_t progress_weight = 1;
    bool inverse = false;
    bool persistent = false;
    bool triggered = false;
    std::string id{};
    std::uint32_t type = 0;

    [[nodiscard]] const std::string& GetId() const;
    [[nodiscard]] std::uint32_t GetTypeId() const;

    [[nodiscard]] std::int32_t GetProgressWeight() const;
    [[nodiscard]] bool IsInverse() const;
    [[nodiscard]] bool IsPersistent() const;
    [[nodiscard]] bool IsTriggered() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::SimpleRequirementDefinition
public:
    // XP2 declaration 0x233b5c0  stock constructor
    Definition(GameEffects::RequirementId && id, GameEffects::RequirementTypeId typeId, int impact, int likeliness, int progressweight, bool inverse, bool persistent, bool reverse, bool triggered, GameEffects::ArgumentList && arguments);
    // No separate body
    Definition(const GameEffects::SimpleRequirementDefinition &);
    // No separate body
    Definition(GameEffects::SimpleRequirementDefinition &&);
    // No separate body
    GameEffects::SimpleRequirementDefinition & operator=(const GameEffects::SimpleRequirementDefinition &);
    // No separate body
    GameEffects::SimpleRequirementDefinition & operator=(GameEffects::SimpleRequirementDefinition &&);
    // XP2 declaration 0x2430c80
    // XP2 declaration 0x2430cb0
    virtual ~Definition();  // virtual slot 0
    // XP2 declaration 0x233b690
    virtual const GameEffects::ArgumentList & GetArguments() const;  // virtual slot 4
    // XP2 declaration 0x233b6a0
    virtual GameEffects::ArgumentList & EditArguments();  // virtual slot 5
    // XP2 declaration 0x233b6b0
    virtual int GetImpact() const;  // virtual slot 6
    // XP2 declaration 0x233b6c0
    virtual int GetLikeliness() const;  // virtual slot 7
    // XP2 declaration 0x233b700
    virtual bool IsReverse() const;  // virtual slot 11
    // XP2 declaration 0x233b720
    virtual bool Matches(GameEffects::IRequirementDefinition * other) const;  // virtual slot 13
#endif // XP2 scaffold
};

struct Parameters {
    std::shared_ptr<const Definition> definition;
    Object context{};
    Object subject{};
};

class RequirementSet {
public:
    virtual ~RequirementSet() = default;
    virtual std::int32_t GetState() = 0;
    virtual bool IsMet() const = 0;
    virtual bool GetProgress(std::int32_t& current, std::int32_t& total) const = 0;
    virtual Unsubscribe Subscribe(std::function<void(const RequirementSet*)> changed) = 0;
};

class SimpleRequirement;
using Leaf = std::shared_ptr<SimpleRequirement>;

class SimpleRequirement : public std::enable_shared_from_this<SimpleRequirement> {
public:
    SimpleRequirement();
    virtual ~SimpleRequirement();
    SimpleRequirement(const SimpleRequirement&) = delete;
    SimpleRequirement& operator=(const SimpleRequirement&) = delete;

    virtual bool Initialize(const Parameters& parameters);
    virtual bool OnInitialize(const Parameters& parameters);
    virtual State Test() = 0;
    virtual void Activate();
    virtual void Deactivate();
    [[nodiscard]] virtual bool IsActive() const;
    [[nodiscard]] virtual bool IsEphemeral() const;
    void Invalidate();
    void SetState(bool notify);
    void SetState(State result, bool notify);
    virtual void ForceState(State state);
    [[nodiscard]] static State Inverse(State state);
    [[nodiscard]] virtual State GetState();
    [[nodiscard]] virtual bool IsMet() const;
    virtual bool GetProgress(std::int32_t& current, std::int32_t& total) const;
    virtual StateChanged<SimpleRequirement>& GetOnStateChanged();

    virtual void SetInstanceId(std::int32_t id);
    [[nodiscard]] virtual std::int32_t GetInstanceId() const;
    [[nodiscard]] virtual const std::shared_ptr<const Definition>& GetDefinition() const;
    [[nodiscard]] virtual const Object& GetContext() const;
    [[nodiscard]] virtual const Object& GetSubject() const;
    [[nodiscard]] virtual std::vector<Leaf> GetInnerRequirements() const;
    [[nodiscard]] virtual std::vector<std::shared_ptr<RequirementSet>> GetInnerRequirementSets() const;
    [[nodiscard]] virtual bool References(const Object& object) const;

private:
    friend class ConstRequirement;
    std::int32_t id_ = -1;
    bool active_ = false;
    Parameters parameters_;
    StateChanged<SimpleRequirement> changed_;
    State state_ = NotMet;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Requirements::SimpleRequirement
public:
    // No separate body
    SimpleRequirement(const GameEffects::Requirements::SimpleRequirement &);
    // No separate body
    SimpleRequirement(GameEffects::Requirements::SimpleRequirement &&);
    // No separate body
    GameEffects::Requirements::SimpleRequirement & operator=(const GameEffects::Requirements::SimpleRequirement &);
    // No separate body
    GameEffects::Requirements::SimpleRequirement & operator=(GameEffects::Requirements::SimpleRequirement &&);
    // XP2 declaration 0x233abb0
    virtual ~SimpleRequirement();  // virtual slot 0
    // XP2 declaration 0x233ae30
    virtual const std::__1::string & ToString() const;  // virtual slot 20
    // XP2 declaration 0x233b050
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
protected:
    // No separate body
    virtual GameEffects::RequirementState Test() = 0;  // virtual slot 23
#endif // XP2 scaffold
};

// Constant leaves bind the same registry objects but never activate listeners.
class ConstRequirement : public SimpleRequirement {
public:
    ConstRequirement();
    bool Initialize(const Parameters&) override;
    bool OnInitialize(const Parameters&) override;
    void Activate() override;
    void Deactivate() override;
    [[nodiscard]] bool IsActive() const override;
    [[nodiscard]] bool IsEphemeral() const override;
    State Test() override { return GetState(); }
    void SetState(State);
    void ForceState(State) override;
    [[nodiscard]] static State Inverse(State);
    [[nodiscard]] State GetState() override;
    [[nodiscard]] bool IsMet() const override;
    bool GetProgress(std::int32_t&, std::int32_t&) const override;
    StateChanged<SimpleRequirement>& GetOnStateChanged() override;
    void SetInstanceId(std::int32_t) override;
    [[nodiscard]] std::int32_t GetInstanceId() const override;
    [[nodiscard]] const std::shared_ptr<const Definition>& GetDefinition() const override;
    [[nodiscard]] const Object& GetContext() const override;
    [[nodiscard]] const Object& GetSubject() const override;
    [[nodiscard]] std::vector<Leaf> GetInnerRequirements() const override;
    [[nodiscard]] std::vector<std::shared_ptr<RequirementSet>> GetInnerRequirementSets() const override;
    [[nodiscard]] bool References(const Object&) const override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::ConstRequirement
public:
    // No separate body
    ConstRequirement(const GameEffects::Requirements::ConstRequirement &);
    // No separate body
    ConstRequirement(GameEffects::Requirements::ConstRequirement &&);
    // No separate body
    GameEffects::Requirements::ConstRequirement & operator=(const GameEffects::Requirements::ConstRequirement &);
    // No separate body
    GameEffects::Requirements::ConstRequirement & operator=(GameEffects::Requirements::ConstRequirement &&);
    // XP2 declaration 0x2430ba0
    // XP2 declaration 0x2436f40
    virtual ~ConstRequirement();  // virtual slot 0
    // XP2 declaration 0x233a7c0
    virtual const std::__1::string & ToString() const;  // virtual slot 20
    // XP2 declaration 0x233a9e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SetDefinition {
    std::vector<std::string> members;
    std::string id{};
    std::uint32_t type = 0;

    [[nodiscard]] const std::string& GetId() const;
    [[nodiscard]] std::uint32_t GetTypeId() const;
    [[nodiscard]] const std::vector<std::string>& GetRequirements() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::SimpleRequirementSetDefinition
public:
    // XP2 declaration 0x233b870  stock constructor
    SetDefinition(GameEffects::RequirementSetId && id, GameEffects::RequirementSetTypeId typeId, std::__1::vector<std::__1::basic_string<char>, GameEffects::Memory::Allocator<std::__1::basic_string<char> > > && requirements);
    // No separate body
    SetDefinition(const GameEffects::SimpleRequirementSetDefinition &);
    // No separate body
    SetDefinition(GameEffects::SimpleRequirementSetDefinition &&);
    // No separate body
    GameEffects::SimpleRequirementSetDefinition & operator=(const GameEffects::SimpleRequirementSetDefinition &);
    // No separate body
    GameEffects::SimpleRequirementSetDefinition & operator=(GameEffects::SimpleRequirementSetDefinition &&);
    // XP2 declaration 0x2430cd0
    // XP2 declaration 0x2430d00
    virtual ~SetDefinition();  // virtual slot 0
#endif // XP2 scaffold
};

// The host resolves a definition ID to an initialized, possibly shared leaf.
using Resolve = std::function<Leaf(const Object&, const Object&, std::string_view)>;
struct SetParameters {
    std::shared_ptr<const SetDefinition> definition;
    Object context{};
    Object subject{};
    Resolve resolve;
};

class SimpleRequirementSet : public RequirementSet,
                             public std::enable_shared_from_this<SimpleRequirementSet> {
public:
    SimpleRequirementSet();
    ~SimpleRequirementSet() override;
    SimpleRequirementSet(const SimpleRequirementSet&) = delete;
    SimpleRequirementSet& operator=(const SimpleRequirementSet&) = delete;

    bool Initialize(const SetParameters& parameters);
    void Attach();
    void Detach();
    virtual State Test() = 0;
    void OnStateInvalid();
    void RequirementChangedState(State result);
    void SetState(State state, bool notify);
    [[nodiscard]] std::int32_t GetState() override;
    [[nodiscard]] bool IsMet() const override;
    [[nodiscard]] bool IsTriggered() const;
    void ResetTrigger();
    bool GetProgress(std::int32_t& current, std::int32_t& total) const override;
    StateChanged<SimpleRequirementSet>& GetOnStateChanged();
    Unsubscribe Subscribe(std::function<void(const RequirementSet*)> changed) override;

    void SetInstanceId(std::int32_t id);
    [[nodiscard]] std::int32_t GetInstanceId() const;
    [[nodiscard]] const std::shared_ptr<const SetDefinition>& GetDefinition() const;
    [[nodiscard]] const Object& GetContext() const;
    [[nodiscard]] const Object& GetSubject() const;
    [[nodiscard]] const std::vector<Leaf>& GetRequirements() const;
    [[nodiscard]] bool Has(const Leaf& member) const;
    [[nodiscard]] bool References(const Object& object) const;
    void RemoveRequirement(const Leaf& member);
    void RemoveAllRequirements();

private:
    std::int32_t id_ = -1;
    std::shared_ptr<const SetDefinition> definition_;
    Object context_, subject_;
    State state_ = NotMet;
    StateChanged<SimpleRequirementSet> changed_;
    std::vector<Leaf> members_;
    std::vector<Unsubscribe> handles_;

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::SimpleRequirementSet
public:
    // No separate body
    SimpleRequirementSet(const GameEffects::RequirementSets::SimpleRequirementSet &);
    // No separate body
    SimpleRequirementSet(GameEffects::RequirementSets::SimpleRequirementSet &&);
    // No separate body
    GameEffects::RequirementSets::SimpleRequirementSet & operator=(const GameEffects::RequirementSets::SimpleRequirementSet &);
    // No separate body
    GameEffects::RequirementSets::SimpleRequirementSet & operator=(GameEffects::RequirementSets::SimpleRequirementSet &&);
    // XP2 declaration 0x2336710
    virtual ~SimpleRequirementSet();  // virtual slot 0
    // XP2 declaration 0x23372b0
    virtual const std::__1::string & ToString() const;  // virtual slot 19
    // XP2 declaration 0x23374e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 20
protected:
    // No separate body
    virtual GameEffects::RequirementState Test() = 0;  // virtual slot 21
#endif // XP2 scaffold
};

class TestAll final : public SimpleRequirementSet {
public:
    State Test() override;
    bool GetProgress(std::int32_t& current, std::int32_t& total) const override;

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAll
public:
    // XP2 declaration 0x244d4a0
    TestAll();
    // XP2 declaration 0x2430aa0
    virtual ~TestAll();  // virtual slot 0
    // XP2 declaration 0x23376c0
    static const char * GetTypeName();
    // XP2 declaration 0x23376d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class TestAny final : public SimpleRequirementSet {
public:
    State Test() override;
    bool GetProgress(std::int32_t& current, std::int32_t& total) const override;

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAny
public:
    // XP2 declaration 0x244dab0
    TestAny();
    // XP2 declaration 0x2430ac0
    virtual ~TestAny();  // virtual slot 0
    // XP2 declaration 0x23379f0
    static const char * GetTypeName();
    // XP2 declaration 0x2337a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements

#pragma once

#include "xp2/types.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "c6/modifiers/argument_definition.hpp"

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

    // A collection or child set stays alive until its handle has been cleared.
    // Alias the callback so both subscription APIs share the same dispatch order.
    GameCore::Message::Handle SubscribeHandle(Callback fn) {
        struct Slot final : GameCore::Message::ISignal {
            Callback callback;
            bool Unsubscribe(GameCore::Message::Handle& handle) override {
                if (!handle.clear()) return false;
                callback = {};
                return true;
            }
        };
        if (!fn) return {};
        auto slot = std::make_shared<Slot>();
        slot->callback = std::move(fn);
        std::erase_if(slots_, [](const auto& current) { return !*current; });
        slots_.emplace_back(slot, &slot->callback);
        return {reinterpret_cast<std::uintptr_t>(slot.get()), slot.get()};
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

// Linux XP2 RVA 0x2430c80
// Linux XP2 RVA 0x2430cb0
struct Definition : GameEffects::IRequirementDefinition {
    Definition() = default;
    Definition(std::int32_t weight, bool inverse = false, bool persistent = false, bool triggered = false)
        : progress_weight(weight), inverse(inverse), persistent(persistent), triggered(triggered) {}
    Definition(std::string name, std::uint32_t type) : id(std::move(name)), type(type) {}

    std::string id{};
    std::uint32_t type = 0;
    GameEffects::ArgumentList arguments{};
    std::int32_t impact = 0, likeliness = 0;
    std::int32_t progress_weight = 1;
    bool inverse = false;
    bool persistent = false;
    bool reverse = false;
    bool triggered = false;

    static Definition Create(std::string&&, std::uint32_t type, std::int32_t impact,
                             std::int32_t likeliness, std::int32_t weight, bool inverse,
                             bool persistent, bool reverse, bool triggered, modifiers::ModifierArguments&&);
    // Linux XP2 RVA 0x233b690
    const GameEffects::ArgumentList& GetArguments() const override { return arguments; }
    // Linux XP2 RVA 0x233b6a0
    GameEffects::ArgumentList& EditArguments() override { return arguments; }
    // Linux XP2 RVA 0x233b6b0
    std::int32_t GetImpact() const override { return impact; }
    // Linux XP2 RVA 0x233b6c0
    std::int32_t GetLikeliness() const override { return likeliness; }
    // Linux XP2 RVA 0x233b700
    bool IsReverse() const override { return reverse; }

    [[nodiscard]] const std::string& GetId() const override;
    [[nodiscard]] std::uint32_t GetTypeId() const override;

    [[nodiscard]] std::int32_t GetProgressWeight() const override;
    [[nodiscard]] bool IsInverse() const override;
    [[nodiscard]] bool IsPersistent() const override;
    [[nodiscard]] bool IsTriggered() const override;
    [[nodiscard]] bool Matches(GameEffects::IRequirementDefinition* other) const override;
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

public:
    // XP2 declaration 0x233ae30
    // DWARF: virtual const std::__1::string & ToString() const;
    const std::string & ToString() const;
    // XP2 declaration 0x233b050
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Constant leaves bind the same registry objects but never activate listeners.
class ConstRequirement : public SimpleRequirement {
public:
    ConstRequirement();
    ~ConstRequirement() override;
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

public:
    // XP2 declaration 0x233a7c0
    // DWARF: virtual const std::__1::string & ToString() const;
    const std::string & ToString() const;
    // XP2 declaration 0x233a9e0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Linux XP2 RVA 0x2430cd0
// Linux XP2 RVA 0x2430d00
struct SetDefinition : GameEffects::IRequirementSetDefinition {
    SetDefinition() = default;
    SetDefinition(std::vector<std::string> members, std::string name = {}, std::uint32_t type = 0)
        : id(std::move(name)), type(type), members(std::move(members)) {}
    static SetDefinition Create(std::string&&, std::uint32_t type, std::vector<std::string>&&);
    std::string id{};
    std::uint32_t type = 0;
    std::vector<std::string> members;

    [[nodiscard]] const std::string& GetId() const override;
    [[nodiscard]] std::uint32_t GetTypeId() const override;
    [[nodiscard]] const std::vector<std::string>& GetRequirements() const override;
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

public:
    // XP2 declaration 0x23372b0
    // DWARF: virtual const std::__1::string & ToString() const;
    const std::string & ToString() const;
    // XP2 declaration 0x23374e0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

class TestAll final : public SimpleRequirementSet {
public:
    TestAll();
    ~TestAll() override;
    State Test() override;
    bool GetProgress(std::int32_t& current, std::int32_t& total) const override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

class TestAny final : public SimpleRequirementSet {
public:
    TestAny();
    ~TestAny() override;
    State Test() override;
    bool GetProgress(std::int32_t& current, std::int32_t& total) const override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements

#include "c6/requirements.hpp"

#include <limits>

namespace c6::requirements {
namespace {

bool Matches(const Object& candidate, const Object& object) {
    return candidate && candidate->instance_id == object->instance_id;
}

// XP2 converts the double with CVTTSD2SI, including on a zero denominator.
std::int32_t Percentage(std::int32_t current, std::int32_t total) {
    constexpr auto invalid = std::numeric_limits<std::int32_t>::min();
    if (total == 0) {
        return invalid;
    }
    const double percent = static_cast<double>(current) / total * 100.0;
    return percent >= 2147483648.0 || percent < -2147483648.0
        ? invalid : static_cast<std::int32_t>(percent);
}

void Prune(SimpleRequirementSet& set, std::vector<Leaf>& removed) {
    for (const auto& member : removed) {
        set.RemoveRequirement(member);
    }
    while (!removed.empty()) {
        removed.pop_back();
    }
}

} // namespace

// Linux XP2 RVA 0x233b6d0
std::int32_t Definition::GetProgressWeight() const { return progress_weight; }

// Linux XP2 RVA 0x233b6e0
bool Definition::IsInverse() const { return inverse; }

// Linux XP2 RVA 0x233b6f0
bool Definition::IsPersistent() const { return persistent; }

// Linux XP2 RVA 0x233b710
bool Definition::IsTriggered() const { return triggered; }

// Linux XP2 RVA 0x233a400
ConstRequirement::ConstRequirement() = default;

// Linux XP2 RVA 0x233a4c0
bool ConstRequirement::Initialize(const Parameters& parameters) {
    parameters_ = parameters;
    return OnInitialize(parameters);
}

// Linux XP2 RVA 0x2338cd0
void ConstRequirement::SetState(State result) {
    state_ = parameters_.definition && parameters_.definition->IsInverse() ? Inverse(result) : result;
}

// Linux XP2 RVA 0x233a640
bool ConstRequirement::GetProgress(std::int32_t& current, std::int32_t& total) const {
    total = IsMet();
    current = IsMet();
    return true;
}

// Linux XP2 RVA 0x233a5c0
std::int32_t ConstRequirement::GetInstanceId() const { return id_; }

// Linux XP2 RVA 0x233a5d0
void ConstRequirement::SetInstanceId(std::int32_t id) { id_ = id; }

// Linux XP2 RVA 0x233a5e0
const std::shared_ptr<const Definition>& ConstRequirement::GetDefinition() const {
    return parameters_.definition;
}

// Linux XP2 RVA 0x233a5f0
const Object& ConstRequirement::GetContext() const { return parameters_.context; }

// Linux XP2 RVA 0x233a600
const Object& ConstRequirement::GetSubject() const { return parameters_.subject; }

// Linux XP2 RVA 0x233a610
State ConstRequirement::GetState() { return state_; }

// Linux XP2 RVA 0x233a620
void ConstRequirement::ForceState(State state) { state_ = state; }

// Linux XP2 RVA 0x233a630
bool ConstRequirement::IsMet() const { return state_ == Met || state_ == AlwaysMet; }

// Linux XP2 RVA 0x233a670
void ConstRequirement::Activate() {}

// Linux XP2 RVA 0x233a680
void ConstRequirement::Deactivate() {}

// Linux XP2 RVA 0x233a690
bool ConstRequirement::IsActive() const { return false; }

// Linux XP2 RVA 0x233a6a0
bool ConstRequirement::IsEphemeral() const { return false; }

// Linux XP2 RVA 0x233a6b0
StateChanged<SimpleRequirement>& ConstRequirement::GetOnStateChanged() { return changed_; }

// Linux XP2 RVA 0x233a6c0
std::vector<Leaf> ConstRequirement::GetInnerRequirements() const { return {}; }

// Linux XP2 RVA 0x233a6d0
std::vector<std::shared_ptr<RequirementSet>> ConstRequirement::GetInnerRequirementSets() const {
    return {};
}

// Linux XP2 RVA 0x233a6e0
bool ConstRequirement::References(const Object& object) const {
    if (!object) {
        return false;
    }
    if (Matches(parameters_.context, object) || Matches(parameters_.subject, object)) {
        return true;
    }
    for (const auto& child : GetInnerRequirements()) {
        if (child->References(object)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x233a9f0
State ConstRequirement::Inverse(State state) {
    switch (state) {
    case NotMet: return Met;
    case AlwaysMet: return NeverMet;
    case NeverMet: return AlwaysMet;
    default: return NotMet;
    }
}

// Linux XP2 RVA 0x233aa10
bool ConstRequirement::OnInitialize(const Parameters&) { return true; }

// Linux XP2 RVA 0x233aae0
SimpleRequirement::SimpleRequirement() = default;

// Linux XP2 RVA 0x23f8ad0
SimpleRequirement::~SimpleRequirement() { Deactivate(); }

// Linux XP2 RVA 0x233abc0
std::int32_t SimpleRequirement::GetInstanceId() const { return id_; }

// Linux XP2 RVA 0x233abd0
void SimpleRequirement::SetInstanceId(std::int32_t id) { id_ = id; }

// Linux XP2 RVA 0x233abe0
bool SimpleRequirement::Initialize(const Parameters& parameters) {
    parameters_ = parameters;
    if (!OnInitialize(parameters)) {
        return false;
    }
    Activate();
    if (parameters_.definition->IsTriggered()) {
        ForceState(NotMet);
    } else {
        SetState(false);
    }
    return true;
}

// Linux XP2 RVA 0x233b140
bool SimpleRequirement::OnInitialize(const Parameters&) { return true; }

// Linux XP2 RVA 0x233ad20
void SimpleRequirement::Activate() { active_ = true; }

// Linux XP2 RVA 0x233aba0
void SimpleRequirement::Deactivate() { active_ = false; }

// Linux XP2 RVA 0x233ade0
bool SimpleRequirement::IsActive() const { return active_; }

// Linux XP2 RVA 0x233adf0
bool SimpleRequirement::IsEphemeral() const { return false; }

// Linux XP2 RVA 0x233a290
void SimpleRequirement::Invalidate() { SetState(true); }

// Linux XP2 RVA 0x233ad30
void SimpleRequirement::ForceState(State state) { state_ = state; }

// Linux XP2 RVA 0x233ad40
void SimpleRequirement::SetState(bool notify) {
    if (active_) {
        SetState(Test(), notify);
    }
}

// Linux XP2 RVA 0x233b060
void SimpleRequirement::SetState(State result, bool notify) {
    if (!active_) {
        return;
    }
    const auto old = state_;
    state_ = parameters_.definition->IsInverse() ? Inverse(result) : result;
    if (parameters_.definition->IsTriggered() && state_ == Met) {
        state_ = MetOnce;
    }
    if (notify && (state_ != old || state_ == MetOnce)) {
        const auto keep_alive = weak_from_this().lock();
        changed_.Emit(this, old, state_);
    }
}

// Linux XP2 RVA 0x233b120
State SimpleRequirement::Inverse(State state) {
    switch (state) {
    case NotMet: return Met;
    case AlwaysMet: return NeverMet;
    case NeverMet: return AlwaysMet;
    default: return NotMet;
    }
}

// Linux XP2 RVA 0x233ad80
const std::shared_ptr<const Definition>& SimpleRequirement::GetDefinition() const {
    return parameters_.definition;
}

// Linux XP2 RVA 0x233ad90
const Object& SimpleRequirement::GetContext() const { return parameters_.context; }

// Linux XP2 RVA 0x2339b70
const Object& SimpleRequirement::GetSubject() const { return parameters_.subject; }

// Linux XP2 RVA 0x233ada0
State SimpleRequirement::GetState() { return state_; }

// Linux XP2 RVA 0x233adb0
bool SimpleRequirement::IsMet() const { return state_ == Met || state_ == AlwaysMet; }

// Linux XP2 RVA 0x233adc0
bool SimpleRequirement::GetProgress(std::int32_t& current, std::int32_t& total) const {
    total = 1;
    current = IsMet();
    return true;
}

// Linux XP2 RVA 0x233ae00
StateChanged<SimpleRequirement>& SimpleRequirement::GetOnStateChanged() { return changed_; }

// Linux XP2 RVA 0x233ae10
std::vector<Leaf> SimpleRequirement::GetInnerRequirements() const { return {}; }

// Linux XP2 RVA 0x233ae20
std::vector<std::shared_ptr<RequirementSet>> SimpleRequirement::GetInnerRequirementSets() const {
    return {};
}

// Linux XP2 RVA 0x23396e0
bool SimpleRequirement::References(const Object& object) const {
    if (!object) {
        return false;
    }
    if (Matches(parameters_.context, object) || Matches(parameters_.subject, object)) {
        return true;
    }
    for (const auto& child : GetInnerRequirements()) {
        if (child->References(object)) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2336430
SimpleRequirementSet::SimpleRequirementSet() = default;

// Linux XP2 RVA 0x23f88b0
SimpleRequirementSet::~SimpleRequirementSet() { RemoveAllRequirements(); }

// Linux XP2 RVA 0x2336720
bool SimpleRequirementSet::Initialize(const SetParameters& parameters) {
    definition_ = parameters.definition;
    context_ = parameters.context;
    subject_ = parameters.subject;
    members_.reserve(definition_->members.size());
    handles_.reserve(definition_->members.size());
    for (const auto& name : definition_->GetRequirements()) {
        auto member = parameters.resolve(context_, subject_, name);
        if (!member) {
            member = parameters.resolve(context_, subject_, "NEVER_MET");
        }
        if (member) {
            members_.push_back(std::move(member));
        }
    }
    Attach();
    SetState(Test(), false);
    return true;
}

// Linux XP2 RVA 0x2336eb0
void SimpleRequirementSet::Attach() {
    // The native handle destructor unsubscribes when the vector is cleared.
    while (!handles_.empty()) {
        handles_.back()();
        handles_.pop_back();
    }
    for (const auto& member : members_) {
        // Linux XP2 RVA 0x23f9990
        auto changed = [this](const SimpleRequirement*, State, State result) {
            RequirementChangedState(result);
        };
        handles_.push_back(member->GetOnStateChanged().Subscribe(changed));
    }
}

// Linux XP2 RVA 0x2337080
void SimpleRequirementSet::Detach() {
    for (const auto& unsubscribe : handles_) {
        unsubscribe();
    }
}

// Linux XP2 RVA 0x2336530
void SimpleRequirementSet::RemoveAllRequirements() {
    auto members = std::exchange(members_, {});
    auto handles = std::exchange(handles_, {});
    for (const auto& unsubscribe : handles) {
        unsubscribe();
    }
    handles.clear();
    while (!members.empty()) {
        members.pop_back();
    }
}

// Linux XP2 RVA 0x23375b0
void SimpleRequirementSet::RemoveRequirement(const Leaf& member) {
    const auto it = std::ranges::find(members_, member);
    if (it == members_.end()) {
        return;
    }
    if (!handles_.empty()) {
        auto& handle = handles_[it - members_.begin()];
        handle();
        handle = std::move(handles_.back());
        handles_.pop_back();
    }
    *it = std::move(members_.back());
    members_.pop_back();
}

// Linux XP2 RVA 0x2337000
void SimpleRequirementSet::SetState(State state, bool notify) {
    const auto old = std::exchange(state_, state);
    if (old != state_ && notify) {
        const auto keep_alive = weak_from_this().lock();
        changed_.Emit(this, old, state_);
    }
}

// Linux XP2 RVA 0x23374f0
void SimpleRequirementSet::OnStateInvalid() { SetState(Test(), true); }

// Linux XP2 RVA 0x2337510
void SimpleRequirementSet::RequirementChangedState(State result) {
    const auto old = state_;
    const auto tested = Test();
    if (result == MetOnce && tested != NotMet && tested != NeverMet) {
        const auto keep_alive = weak_from_this().lock();
        SetState(MetOnce, false);
        changed_.Emit(this, old, state_);
        ResetTrigger();
    } else {
        SetState(tested, true);
    }
}

// Linux XP2 RVA 0x2337100
std::int32_t SimpleRequirementSet::GetInstanceId() const { return id_; }

// Linux XP2 RVA 0x2337110
void SimpleRequirementSet::SetInstanceId(std::int32_t id) { id_ = id; }

// Linux XP2 RVA 0x2337120
const std::shared_ptr<const SetDefinition>& SimpleRequirementSet::GetDefinition() const {
    return definition_;
}

// Linux XP2 RVA 0x2337130
const Object& SimpleRequirementSet::GetContext() const { return context_; }

// Linux XP2 RVA 0x2337140
const Object& SimpleRequirementSet::GetSubject() const { return subject_; }

// Linux XP2 RVA 0x2337150
std::int32_t SimpleRequirementSet::GetState() { return state_; }

// Linux XP2 RVA 0x2337160
bool SimpleRequirementSet::IsMet() const { return state_ == Met || state_ == AlwaysMet; }

// Linux XP2 RVA 0x2337170
bool SimpleRequirementSet::GetProgress(std::int32_t&, std::int32_t&) const { return false; }

// Linux XP2 RVA 0x2337180
bool SimpleRequirementSet::IsTriggered() const { return state_ == MetOnce; }

// Linux XP2 RVA 0x2337190
void SimpleRequirementSet::ResetTrigger() {
    if (state_ == MetOnce) {
        state_ = Met;
    }
}

// Linux XP2 RVA 0x23371a0
StateChanged<SimpleRequirementSet>& SimpleRequirementSet::GetOnStateChanged() { return changed_; }

Unsubscribe SimpleRequirementSet::Subscribe(std::function<void(const RequirementSet*)> changed) {
    return changed_.Subscribe([fn = std::move(changed)](const auto* set, State, State) { fn(set); });
}

// Linux XP2 RVA 0x23371b0
const std::vector<Leaf>& SimpleRequirementSet::GetRequirements() const { return members_; }

// Linux XP2 RVA 0x23371c0
bool SimpleRequirementSet::Has(const Leaf& member) const {
    return std::ranges::find(members_, member) != members_.end();
}

// Linux XP2 RVA 0x2337210
bool SimpleRequirementSet::References(const Object& object) const {
    if (!object) {
        return false;
    }
    if (Matches(context_, object) || Matches(subject_, object)) {
        return true;
    }
    return std::ranges::any_of(members_, [&](const auto& child) { return child->References(object); });
}

// Linux XP2 RVA 0x2337850
State TestAll::Test() {
    const auto& members = GetRequirements();
    State result = Met;
    bool has_always = false;
    for (const auto& member : members) {
        switch (member->GetState()) {
        case NotMet: result = NotMet; break;
        case AlwaysMet: has_always = true; break;
        case NeverMet:
            RemoveAllRequirements();
            return NeverMet;
        default: break;
        }
    }
    if (has_always) {
        std::vector<Leaf> removed;
        removed.reserve(members.size());
        for (const auto& member : members) {
            if (member->GetState() == AlwaysMet && !member->GetDefinition()->IsPersistent()) {
                removed.push_back(member);
            }
        }
        Prune(*this, removed);
        if (members.empty()) {
            return AlwaysMet;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2337720
bool TestAll::GetProgress(std::int32_t& current, std::int32_t& total) const {
    if (IsMet()) {
        current = total = 1;
        return true;
    }
    const auto& members = GetRequirements();
    current = 0;
    if (members.empty()) {
        total = 1;
        return true;
    }
    total = 0;
    if (members.size() == 1) {
        return members.front()->GetProgress(current, total);
    }
    for (const auto& member : members) {
        const auto weight = member->GetDefinition()->GetProgressWeight();
        std::int32_t value = 0, maximum = 0;
        if (weight > 0 && member->GetProgress(value, maximum)) {
            const auto factor = static_cast<std::uint32_t>(weight);
            current += factor * Percentage(value, maximum);
            total += factor * 100;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2337b60
State TestAny::Test() {
    const auto& members = GetRequirements();
    State result = NotMet;
    bool has_never = false;
    for (const auto& member : members) {
        switch (member->GetState()) {
        case Met:
        case MetOnce: result = Met; break;
        case NeverMet: has_never = true; break;
        case AlwaysMet:
            RemoveAllRequirements();
            return AlwaysMet;
        default: break;
        }
    }
    if (has_never) {
        std::vector<Leaf> removed;
        removed.reserve(members.size());
        for (const auto& member : members) {
            if (member->GetState() == NeverMet) {
                removed.push_back(member);
            }
        }
        Prune(*this, removed);
        if (members.empty()) {
            return NeverMet;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2337a20
bool TestAny::GetProgress(std::int32_t& current, std::int32_t& total) const {
    if (IsMet()) {
        current = total = 1;
        return true;
    }
    const auto& members = GetRequirements();
    current = 0;
    total = 1;
    if (members.size() == 1) {
        return members.front()->GetProgress(current, total);
    }
    double best = -1.0;
    for (const auto& member : members) {
        std::int32_t value = 0, maximum = 0;
        if (member->GetDefinition()->GetProgressWeight() > 0 &&
            member->GetProgress(value, maximum) && maximum > 0) {
            const double ratio = static_cast<double>(value) / maximum;
            if (ratio > best) {
                current = value;
                total = maximum;
                best = ratio;
            }
        }
    }
    return true;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::SimpleRequirementSet
// XP2 pending 0x2336710
c6::requirements::SimpleRequirementSet::~SimpleRequirementSet() {
    throw "TODO: reconstruct 0x2336710";
}
// XP2 pending 0x23372b0
const std::__1::string & c6::requirements::SimpleRequirementSet::ToString() const {
    throw "TODO: reconstruct 0x23372b0";
}
// XP2 pending 0x23374e0
void c6::requirements::SimpleRequirementSet::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x23374e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAll
// XP2 pending 0x244d4a0
c6::requirements::TestAll::TestAll() {
    throw "TODO: reconstruct 0x244d4a0";
}
// XP2 pending 0x2430aa0
c6::requirements::TestAll::~TestAll() {
    throw "TODO: reconstruct 0x2430aa0";
}
// XP2 pending 0x23376c0
const char * c6::requirements::TestAll::GetTypeName() {
    throw "TODO: reconstruct 0x23376c0";
}
// XP2 pending 0x23376d0
void c6::requirements::TestAll::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23376d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAny
// XP2 pending 0x244dab0
c6::requirements::TestAny::TestAny() {
    throw "TODO: reconstruct 0x244dab0";
}
// XP2 pending 0x2430ac0
c6::requirements::TestAny::~TestAny() {
    throw "TODO: reconstruct 0x2430ac0";
}
// XP2 pending 0x23379f0
const char * c6::requirements::TestAny::GetTypeName() {
    throw "TODO: reconstruct 0x23379f0";
}
// XP2 pending 0x2337a00
void c6::requirements::TestAny::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2337a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::ConstRequirement
// XP2 pending 0x2430ba0
c6::requirements::ConstRequirement::~ConstRequirement() {
    throw "TODO: reconstruct 0x2430ba0";
}
// XP2 pending 0x2436f40
c6::requirements::ConstRequirement::~ConstRequirement() {
    throw "TODO: reconstruct 0x2436f40";
}
// XP2 pending 0x233a7c0
const std::__1::string & c6::requirements::ConstRequirement::ToString() const {
    throw "TODO: reconstruct 0x233a7c0";
}
// XP2 pending 0x233a9e0
void c6::requirements::ConstRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x233a9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::SimpleRequirement
// XP2 pending 0x233abb0
c6::requirements::SimpleRequirement::~SimpleRequirement() {
    throw "TODO: reconstruct 0x233abb0";
}
// XP2 pending 0x233ae30
const std::__1::string & c6::requirements::SimpleRequirement::ToString() const {
    throw "TODO: reconstruct 0x233ae30";
}
// XP2 pending 0x233b050
void c6::requirements::SimpleRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x233b050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleRequirementDefinition
// XP2 pending 0x233b5c0
c6::requirements::Definition::Definition(GameEffects::RequirementId && id, GameEffects::RequirementTypeId typeId, int impact, int likeliness, int progressweight, bool inverse, bool persistent, bool reverse, bool triggered, GameEffects::ArgumentList && arguments) {
    throw "TODO: reconstruct 0x233b5c0";
}
// XP2 pending 0x2430c80
c6::requirements::Definition::~Definition() {
    throw "TODO: reconstruct 0x2430c80";
}
// XP2 pending 0x2430cb0
c6::requirements::Definition::~Definition() {
    throw "TODO: reconstruct 0x2430cb0";
}
// XP2 pending 0x233b690
const GameEffects::ArgumentList & c6::requirements::Definition::GetArguments() const {
    throw "TODO: reconstruct 0x233b690";
}
// XP2 pending 0x233b6a0
GameEffects::ArgumentList & c6::requirements::Definition::EditArguments() {
    throw "TODO: reconstruct 0x233b6a0";
}
// XP2 pending 0x233b6b0
int c6::requirements::Definition::GetImpact() const {
    throw "TODO: reconstruct 0x233b6b0";
}
// XP2 pending 0x233b6c0
int c6::requirements::Definition::GetLikeliness() const {
    throw "TODO: reconstruct 0x233b6c0";
}
// XP2 pending 0x233b700
bool c6::requirements::Definition::IsReverse() const {
    throw "TODO: reconstruct 0x233b700";
}
// XP2 pending 0x233b720
bool c6::requirements::Definition::Matches(GameEffects::IRequirementDefinition * other) const {
    throw "TODO: reconstruct 0x233b720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleRequirementSetDefinition
// XP2 pending 0x233b870
c6::requirements::SetDefinition::SetDefinition(GameEffects::RequirementSetId && id, GameEffects::RequirementSetTypeId typeId, std::__1::vector<std::__1::basic_string<char>, GameEffects::Memory::Allocator<std::__1::basic_string<char> > > && requirements) {
    throw "TODO: reconstruct 0x233b870";
}
// XP2 pending 0x2430cd0
c6::requirements::SetDefinition::~SetDefinition() {
    throw "TODO: reconstruct 0x2430cd0";
}
// XP2 pending 0x2430d00
c6::requirements::SetDefinition::~SetDefinition() {
    throw "TODO: reconstruct 0x2430d00";
}
#endif // XP2 scaffold

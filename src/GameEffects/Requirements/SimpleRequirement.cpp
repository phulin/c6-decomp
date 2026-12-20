#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include <sstream>

#include <limits>

namespace GameEffects {

SimpleRequirementDefinition::SimpleRequirementDefinition(
    std::int32_t weight, bool inverse, bool persistent, bool triggered)
    : progress_weight(weight), inverse(inverse), persistent(persistent), triggered(triggered) {}

SimpleRequirementDefinition::SimpleRequirementDefinition(std::string name, std::uint32_t type)
    : id(std::move(name)), type(type) {}

// Linux XP2 RVA 0x233b690
const GameEffects::ArgumentList& SimpleRequirementDefinition::GetArguments() const { return arguments; }

// Linux XP2 RVA 0x233b6a0
GameEffects::ArgumentList& SimpleRequirementDefinition::EditArguments() { return arguments; }

// Linux XP2 RVA 0x233b6b0
std::int32_t SimpleRequirementDefinition::GetImpact() const { return impact; }

// Linux XP2 RVA 0x233b6c0
std::int32_t SimpleRequirementDefinition::GetLikeliness() const { return likeliness; }

// Linux XP2 RVA 0x233b700
bool SimpleRequirementDefinition::IsReverse() const { return reverse; }

SimpleRequirementSetDefinition::SimpleRequirementSetDefinition(
    std::vector<std::string> members, std::string name, std::uint32_t type)
    : id(std::move(name)), type(type), members(std::move(members)) {}

// Linux XP2 RVA 0x233b5c0
SimpleRequirementDefinition SimpleRequirementDefinition::Create(std::string&& name, std::uint32_t type, std::int32_t impact,
                              std::int32_t likeliness, std::int32_t weight, bool inverse,
                              bool persistent, bool reverse, bool triggered, Simulation::Modifiers::ModifierArguments&& args) {
    // Both rvalue parameters are copied by the native constructor.
    SimpleRequirementDefinition definition(name, type);
    definition.arguments.assign(args.begin(), args.end());
    definition.impact = impact;
    definition.likeliness = likeliness;
    definition.progress_weight = weight;
    definition.inverse = inverse;
    definition.persistent = persistent;
    definition.reverse = reverse;
    definition.triggered = triggered;
    return definition;
}

// Linux XP2 RVA 0x233b870
SimpleRequirementSetDefinition SimpleRequirementSetDefinition::Create(std::string&& name, std::uint32_t type, std::vector<std::string>&& members) {
    return {std::move(members), std::move(name), type};
}

} // namespace GameEffects

namespace Simulation::Requirements {

ModifierObject::ModifierObject(std::int32_t id) : instance_id(id) {}

// Synthetic requirement objects have no native display strings.
std::string ModifierObject::GetName() const { return {}; }
std::string ModifierObject::GetTypeName() const { return {}; }
bool ModifierObject::operator<(const GameEffects::IModifierObject& rhs) const {
    if (rhs.GetTypeId() != GetTypeId()) return rhs.GetTypeId() < GetTypeId();
    return GetInstanceId() < rhs.GetInstanceId();
}

Simulation::Modifiers::ObjectTypeId ModifierObject::GetTypeId() const { return {}; }

GameEffects::IModifierObjectInterface* ModifierObject::QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId&, bool) {
    return nullptr;
}

int ModifierObject::GetInstanceId() const { return instance_id; }

namespace {

bool Matches(const Object& candidate, const Object& object) {
    return candidate && candidate->GetInstanceId() == object->GetInstanceId();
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

void Prune(GameEffects::RequirementSets::SimpleRequirementSet& set, std::vector<Leaf>& removed) {
    for (const auto& member : removed) {
        set.RemoveRequirement(member);
    }
    while (!removed.empty()) {
        removed.pop_back();
    }
}

} // namespace

}

namespace GameEffects {

// Linux XP2 RVA 0x233b6d0
std::int32_t SimpleRequirementDefinition::GetProgressWeight() const { return progress_weight; }

// Linux XP2 RVA 0x233b6e0
bool SimpleRequirementDefinition::IsInverse() const { return inverse; }

// Linux XP2 RVA 0x233b6f0
bool SimpleRequirementDefinition::IsPersistent() const { return persistent; }

// Linux XP2 RVA 0x233b710
bool SimpleRequirementDefinition::IsTriggered() const { return triggered; }

} // namespace GameEffects

namespace GameEffects::Requirements {

GameEffects::RequirementState ConstRequirement::Test() { return GetState(); }

// Linux XP2 RVA 0x233a400
ConstRequirement::ConstRequirement() = default;

// Linux XP2 RVA 0x233a4c0
bool ConstRequirement::Initialize(const GameEffects::RequirementParameters& params) {
    parameters_ = {params.Definition, params.Context, params.Subject};
    return OnInitialize(params);
}

bool ConstRequirement::OnInitialize(const RequirementParameters&) {
    return OnInitialize(parameters_);
}

bool ConstRequirement::Initialize(const Simulation::Requirements::Parameters& parameters) {
    parameters_ = parameters;
    return OnInitialize(parameters);
}

// Linux XP2 RVA 0x2338cd0
void ConstRequirement::SetState(GameEffects::RequirementState result) {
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
const GameEffects::IRequirement::DefinitionRef& ConstRequirement::GetDefinition() const {
    return parameters_.definition;
}

// Linux XP2 RVA 0x233a5f0
const Simulation::Requirements::Object& ConstRequirement::GetContext() const { return parameters_.context; }

// Linux XP2 RVA 0x233a600
const Simulation::Requirements::Object& ConstRequirement::GetSubject() const { return parameters_.subject; }

// Linux XP2 RVA 0x233a610
GameEffects::RequirementState ConstRequirement::GetState() { return state_; }

// Linux XP2 RVA 0x233a620
void ConstRequirement::ForceState(GameEffects::RequirementState state) { state_ = state; }

// Linux XP2 RVA 0x233a630
bool ConstRequirement::IsMet() const { return state_ == GameEffects::RequirementState::Met || state_ == GameEffects::RequirementState::AlwaysMet; }

// Linux XP2 RVA 0x233a670
void ConstRequirement::Activate() {}

// Linux XP2 RVA 0x233a680
void ConstRequirement::Deactivate() {}

// Linux XP2 RVA 0x233a690
bool ConstRequirement::IsActive() const { return false; }

// Linux XP2 RVA 0x233a6a0
bool ConstRequirement::IsEphemeral() const { return false; }

// Linux XP2 RVA 0x233a6b0
GameEffects::IRequirement::OnStateChangedEvent& ConstRequirement::GetOnStateChanged() { return changed_; }

// Linux XP2 RVA 0x233a6c0
std::vector<Simulation::Requirements::Leaf> ConstRequirement::GetInnerRequirements() const { return {}; }

// Linux XP2 RVA 0x233a6d0
std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> ConstRequirement::GetInnerRequirementSets() const {
    return {};
}

// Linux XP2 RVA 0x233a6e0
bool ConstRequirement::References(const Object& object) const {
    if (!object) {
        return false;
    }
    if (Simulation::Requirements::Matches(parameters_.context, object) || Simulation::Requirements::Matches(parameters_.subject, object)) {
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
GameEffects::RequirementState ConstRequirement::Inverse(GameEffects::RequirementState state) {
    switch (state) {
    case GameEffects::RequirementState::NotMet: return GameEffects::RequirementState::Met;
    case GameEffects::RequirementState::AlwaysMet: return GameEffects::RequirementState::NeverMet;
    case GameEffects::RequirementState::NeverMet: return GameEffects::RequirementState::AlwaysMet;
    default: return GameEffects::RequirementState::NotMet;
    }
}

// Linux XP2 RVA 0x233aa10
bool ConstRequirement::OnInitialize(const Simulation::Requirements::Parameters&) { return true; }

// Linux XP2 RVA 0x233aae0
SimpleRequirement::SimpleRequirement() = default;

// Linux XP2 RVA 0x233abe0
bool SimpleRequirement::Initialize(const GameEffects::RequirementParameters& params) {
    parameters_ = {params.Definition, params.Context, params.Subject};
    return OnInitialize(params) && FinishInitialize();
}

// Linux XP2 RVA 0x233b140
bool SimpleRequirement::OnInitialize(const RequirementParameters&) {
    return OnInitialize(parameters_);
}

// Linux XP2 RVA 0x233abb0
// Linux XP2 RVA 0x23f8ad0
SimpleRequirement::~SimpleRequirement() { Deactivate(); }

// Linux XP2 RVA 0x233abc0
std::int32_t SimpleRequirement::GetInstanceId() const { return id_; }

// Linux XP2 RVA 0x233abd0
void SimpleRequirement::SetInstanceId(std::int32_t id) { id_ = id; }

bool SimpleRequirement::Initialize(const Simulation::Requirements::Parameters& parameters) {
    parameters_ = parameters;
    return OnInitialize(parameters) && FinishInitialize();
}

bool SimpleRequirement::FinishInitialize() {
    Activate();
    if (parameters_.definition->IsTriggered()) {
        ForceState(GameEffects::RequirementState::NotMet);
    } else {
        SetState(false);
    }
    return true;
}

bool SimpleRequirement::OnInitialize(const Simulation::Requirements::Parameters&) { return true; }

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
void SimpleRequirement::ForceState(GameEffects::RequirementState state) { state_ = state; }

// Linux XP2 RVA 0x233ad40
void SimpleRequirement::SetState(bool notify) {
    if (active_) {
        SetState(Test(), notify);
    }
}

// Linux XP2 RVA 0x233b060
void SimpleRequirement::SetState(GameEffects::RequirementState result, bool notify) {
    if (!active_) {
        return;
    }
    const auto old = state_;
    state_ = parameters_.definition->IsInverse() ? Inverse(result) : result;
    if (parameters_.definition->IsTriggered() && state_ == GameEffects::RequirementState::Met) {
        state_ = GameEffects::RequirementState::MetOnce;
    }
    if (notify && (state_ != old || state_ == GameEffects::RequirementState::MetOnce)) {
        const auto keep_alive = weak_from_this().lock();
        changed_.Emit(this, old, state_);
    }
}

// Linux XP2 RVA 0x233b120
GameEffects::RequirementState SimpleRequirement::Inverse(GameEffects::RequirementState state) {
    switch (state) {
    case GameEffects::RequirementState::NotMet: return GameEffects::RequirementState::Met;
    case GameEffects::RequirementState::AlwaysMet: return GameEffects::RequirementState::NeverMet;
    case GameEffects::RequirementState::NeverMet: return GameEffects::RequirementState::AlwaysMet;
    default: return GameEffects::RequirementState::NotMet;
    }
}

// Linux XP2 RVA 0x233ad80
const GameEffects::IRequirement::DefinitionRef& SimpleRequirement::GetDefinition() const {
    return parameters_.definition;
}

// Linux XP2 RVA 0x233ad90
const Simulation::Requirements::Object& SimpleRequirement::GetContext() const { return parameters_.context; }

// Linux XP2 RVA 0x2339b70
const Simulation::Requirements::Object& SimpleRequirement::GetSubject() const { return parameters_.subject; }

// Linux XP2 RVA 0x233ada0
GameEffects::RequirementState SimpleRequirement::GetState() { return state_; }

// Linux XP2 RVA 0x233adb0
bool SimpleRequirement::IsMet() const { return state_ == GameEffects::RequirementState::Met || state_ == GameEffects::RequirementState::AlwaysMet; }

// Linux XP2 RVA 0x233adc0
bool SimpleRequirement::GetProgress(std::int32_t& current, std::int32_t& total) const {
    total = 1;
    current = IsMet();
    return true;
}

// Linux XP2 RVA 0x233ae00
GameEffects::IRequirement::OnStateChangedEvent& SimpleRequirement::GetOnStateChanged() { return changed_; }

// Linux XP2 RVA 0x233ae10
std::vector<Simulation::Requirements::Leaf> SimpleRequirement::GetInnerRequirements() const { return {}; }

// Linux XP2 RVA 0x233ae20
std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> SimpleRequirement::GetInnerRequirementSets() const {
    return {};
}

// Linux XP2 RVA 0x23396e0
bool SimpleRequirement::References(const Object& object) const {
    if (!object) {
        return false;
    }
    if (Simulation::Requirements::Matches(parameters_.context, object) || Simulation::Requirements::Matches(parameters_.subject, object)) {
        return true;
    }
    for (const auto& child : GetInnerRequirements()) {
        if (child->References(object)) {
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Requirements

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2336430
SimpleRequirementSet::SimpleRequirementSet() = default;

// Linux XP2 RVA 0x2336710
// Linux XP2 RVA 0x23f88b0
SimpleRequirementSet::~SimpleRequirementSet() { RemoveAllRequirements(); }

// Linux XP2 RVA 0x2336720
bool SimpleRequirementSet::Initialize(const Simulation::Requirements::SetParameters& parameters) {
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
        auto changed = [this](const GameEffects::IRequirement*, GameEffects::RequirementState, GameEffects::RequirementState result) {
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
void SimpleRequirementSet::RemoveRequirement(const Simulation::Requirements::Leaf& member) {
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
void SimpleRequirementSet::SetState(GameEffects::RequirementState state, bool notify) {
    const auto old = std::exchange(state_, state);
    if (old != state_ && notify) {
        const auto keep_alive = weak_from_this().lock();
        changed_.Emit(this, old, state_);
    }
}

// Linux XP2 RVA 0x23374f0
void SimpleRequirementSet::OnStateInvalid() { SetState(Test(), true); }

// Linux XP2 RVA 0x2337510
void SimpleRequirementSet::RequirementChangedState(GameEffects::RequirementState result) {
    const auto old = state_;
    const auto tested = Test();
    if (result == GameEffects::RequirementState::MetOnce && tested != GameEffects::RequirementState::NotMet && tested != GameEffects::RequirementState::NeverMet) {
        const auto keep_alive = weak_from_this().lock();
        SetState(GameEffects::RequirementState::MetOnce, false);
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
const std::shared_ptr<const GameEffects::SimpleRequirementSetDefinition>& SimpleRequirementSet::GetDefinition() const {
    return definition_;
}

// Linux XP2 RVA 0x2337130
const Simulation::Requirements::Object& SimpleRequirementSet::GetContext() const { return context_; }

// Linux XP2 RVA 0x2337140
const Simulation::Requirements::Object& SimpleRequirementSet::GetSubject() const { return subject_; }

// Linux XP2 RVA 0x2337150
std::int32_t SimpleRequirementSet::GetState() { return state_; }

// Linux XP2 RVA 0x2337160
bool SimpleRequirementSet::IsMet() const { return state_ == GameEffects::RequirementState::Met || state_ == GameEffects::RequirementState::AlwaysMet; }

// Linux XP2 RVA 0x2337170
bool SimpleRequirementSet::GetProgress(std::int32_t&, std::int32_t&) const { return false; }

// Linux XP2 RVA 0x2337180
bool SimpleRequirementSet::IsTriggered() const { return state_ == GameEffects::RequirementState::MetOnce; }

// Linux XP2 RVA 0x2337190
void SimpleRequirementSet::ResetTrigger() {
    if (state_ == GameEffects::RequirementState::MetOnce) {
        state_ = GameEffects::RequirementState::Met;
    }
}

// Linux XP2 RVA 0x23371a0
Simulation::Requirements::StateChanged<SimpleRequirementSet>& SimpleRequirementSet::GetOnStateChanged() { return changed_; }

Simulation::Requirements::Unsubscribe SimpleRequirementSet::Subscribe(std::function<void(const Simulation::Requirements::RequirementSet*)> changed) {
    return changed_.Subscribe([fn = std::move(changed)](const auto* set, GameEffects::RequirementState, GameEffects::RequirementState) { fn(set); });
}

// Linux XP2 RVA 0x23371b0
const std::vector<Simulation::Requirements::Leaf>& SimpleRequirementSet::GetRequirements() const { return members_; }

// Linux XP2 RVA 0x23371c0
bool SimpleRequirementSet::Has(Simulation::Requirements::Leaf member) const {
    return std::ranges::any_of(members_,
        // Linux XP2 RVA 0x23f99a0
        [&member](const Simulation::Requirements::Leaf& candidate) { return candidate.get() == member.get(); });
}

// Linux XP2 RVA 0x2337210
bool SimpleRequirementSet::References(const Simulation::Requirements::Object& object) const {
    if (!object) {
        return false;
    }
    if (Simulation::Requirements::Matches(context_, object) || Simulation::Requirements::Matches(subject_, object)) {
        return true;
    }
    return std::ranges::any_of(members_, [&](const auto& child) { return child->References(object); });
}

// Linux XP2 RVA 0x2337850
GameEffects::RequirementState TestAll::Test() {
    const auto& members = GetRequirements();
    GameEffects::RequirementState result = GameEffects::RequirementState::Met;
    bool has_always = false;
    for (const auto& member : members) {
        switch (member->GetState()) {
        case GameEffects::RequirementState::NotMet: result = GameEffects::RequirementState::NotMet; break;
        case GameEffects::RequirementState::AlwaysMet: has_always = true; break;
        case GameEffects::RequirementState::NeverMet:
            RemoveAllRequirements();
            return GameEffects::RequirementState::NeverMet;
        default: break;
        }
    }
    if (has_always) {
        std::vector<Simulation::Requirements::Leaf> removed;
        removed.reserve(members.size());
        for (const auto& member : members) {
            if (member->GetState() == GameEffects::RequirementState::AlwaysMet && !member->GetDefinition()->IsPersistent()) {
                removed.push_back(member);
            }
        }
        Simulation::Requirements::Prune(*this, removed);
        if (members.empty()) {
            return GameEffects::RequirementState::AlwaysMet;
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
            current += factor * Simulation::Requirements::Percentage(value, maximum);
            total += factor * 100;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2337b60
GameEffects::RequirementState TestAny::Test() {
    const auto& members = GetRequirements();
    GameEffects::RequirementState result = GameEffects::RequirementState::NotMet;
    bool has_never = false;
    for (const auto& member : members) {
        switch (member->GetState()) {
        case GameEffects::RequirementState::Met:
        case GameEffects::RequirementState::MetOnce: result = GameEffects::RequirementState::Met; break;
        case GameEffects::RequirementState::NeverMet: has_never = true; break;
        case GameEffects::RequirementState::AlwaysMet:
            RemoveAllRequirements();
            return GameEffects::RequirementState::AlwaysMet;
        default: break;
        }
    }
    if (has_never) {
        std::vector<Simulation::Requirements::Leaf> removed;
        removed.reserve(members.size());
        for (const auto& member : members) {
            if (member->GetState() == GameEffects::RequirementState::NeverMet) {
                removed.push_back(member);
            }
        }
        Simulation::Requirements::Prune(*this, removed);
        if (members.empty()) {
            return GameEffects::RequirementState::NeverMet;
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

// XP2 pending 0x23372b0
const std::string & SimpleRequirementSet::ToString() const {
    /* XP2 assembly
    0x23372b0: push   rbp
    0x23372b1: push   r15
    0x23372b3: push   r14
    0x23372b5: push   r13
    0x23372b7: push   r12
    0x23372b9: push   rbx
    0x23372ba: sub    rsp,0x148
    0x23372c1: mov    rbx,rdi
    0x23372c4: mov    al,BYTE PTR [rbx+0xa0]
    0x23372ca: test   al,0x1
    0x23372cc: jne    23372d5
    0x23372ce: shr    al,1
    0x23372d0: movzx  eax,al
    0x23372d3: jmp    23372dc
    0x23372d5: mov    rax,QWORD PTR [rbx+0xa8]
    0x23372dc: lea    r14,[rbx+0xa0]
    0x23372e3: test   rax,rax
    0x23372e6: jne    2337472
    0x23372ec: lea    r12,[rsp+0xb0]
    0x23372f4: mov    rbp,QWORD PTR [rip+0x17e5fbd]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23372fb: lea    r13,[rbp+0x40]
    0x23372ff: mov    QWORD PTR [rsp+0x40],r13
    0x2337304: lea    r15,[rsp+0x48]
    0x2337309: mov    rax,QWORD PTR [rip+0x17e0f38]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x2337310: lea    rcx,[rax+0x18]
    0x2337314: mov    QWORD PTR [rsp+0x30],rcx
    0x2337319: add    rax,0x40
    0x233731d: mov    QWORD PTR [rsp+0xb0],rax
    0x2337325: mov    QWORD PTR [rsp+0x38],0x0
    0x233732e: mov    rdi,r12
    0x2337331: mov    rsi,r15
    0x2337334: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x2337339: mov    QWORD PTR [rsp+0x138],0x0
    0x2337345: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x233734a: mov    DWORD PTR [rsp+0x140],eax
    0x2337351: lea    rax,[rbp+0x18]
    0x2337355: mov    QWORD PTR [rsp+0x30],rax
    0x233735a: add    rbp,0x68
    0x233735e: mov    QWORD PTR [rsp+0xb0],rbp
    0x2337366: mov    QWORD PTR [rsp+0x40],r13
    0x233736b: mov    rdi,r15
    0x233736e: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x2337373: mov    rax,QWORD PTR [rip+0x17d595e]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233737a: add    rax,0x10
    0x233737e: mov    QWORD PTR [rsp+0x48],rax
    0x2337383: xorps  xmm0,xmm0
    0x2337386: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233738e: movups XMMWORD PTR [rsp+0x88],xmm0
    0x2337396: mov    DWORD PTR [rsp+0xa8],0x18
    0x23373a1: mov    rax,QWORD PTR [rbx]
    0x23373a4: mov    rdi,rbx
    0x23373a7: call   QWORD PTR [rax+0x28]
    0x23373aa: lea    rdi,[rsp+0x40]
    0x23373af: mov    esi,eax
    0x23373b1: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23373b6: lea    rsi,[rip+0xc1a841]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x23373bd: mov    rdi,rax
    0x23373c0: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23373c5: mov    r12,rax
    0x23373c8: mov    rdi,rbx
    0x23373cb: call   1e27760 <GameEffects::RequirementSets::SimpleRequirementSet::GetDefinition() const@plt>
    0x23373d0: mov    rdi,QWORD PTR [rax]
    0x23373d3: mov    rax,QWORD PTR [rdi]
    0x23373d6: call   QWORD PTR [rax+0x10]
    0x23373d9: mov    rdi,r12
    0x23373dc: mov    rsi,rax
    0x23373df: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23373e4: lea    rdi,[rsp+0x10]
    0x23373e9: mov    rsi,r15
    0x23373ec: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23373f1: test   BYTE PTR [r14],0x1
    0x23373f5: jne    2337410
    0x23373f7: lea    rdi,[r14+0x1]
    0x23373fb: mov    BYTE PTR [rsp+0xf],0x0
    0x2337400: lea    rsi,[rsp+0xf]
    0x2337405: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233740a: mov    BYTE PTR [r14],0x0
    0x233740e: jmp    2337431
    0x2337410: mov    rdi,QWORD PTR [rbx+0xb0]
    0x2337417: mov    BYTE PTR [rsp+0xf],0x0
    0x233741c: lea    rsi,[rsp+0xf]
    0x2337421: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2337426: mov    QWORD PTR [rbx+0xa8],0x0
    0x2337431: xor    esi,esi
    0x2337433: mov    rdi,r14
    0x2337436: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233743b: mov    rax,QWORD PTR [rsp+0x20]
    0x2337440: mov    QWORD PTR [r14+0x10],rax
    0x2337444: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x2337449: movups XMMWORD PTR [r14],xmm0
    0x233744d: xorps  xmm0,xmm0
    0x2337450: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2337455: mov    QWORD PTR [rsp+0x20],0x0
    0x233745e: lea    rdi,[rsp+0x10]
    0x2337463: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2337468: lea    rdi,[rsp+0x30]
    0x233746d: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x2337472: mov    rax,r14
    0x2337475: add    rsp,0x148
    0x233747c: pop    rbx
    0x233747d: pop    r12
    0x233747f: pop    r13
    0x2337481: pop    r14
    0x2337483: pop    r15
    0x2337485: pop    rbp
    0x2337486: ret
    0x2337487: mov    rdi,rax
    0x233748a: call   1fcd1f0 <__clang_call_terminate>
    0x233748f: jmp    23374be
    0x2337491: mov    rbx,rax
    0x2337494: mov    rsi,QWORD PTR [rip+0x17d7b9d]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233749b: add    rsi,0x8
    0x233749f: lea    rdi,[rsp+0x30]
    0x23374a4: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23374a9: jmp    23374ae
    0x23374ab: mov    rbx,rax
    0x23374ae: mov    rdi,r12
    0x23374b1: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23374b6: mov    rdi,rbx
    0x23374b9: call   1f76d40 <_Unwind_Resume@plt>
    0x23374be: mov    rbx,rax
    0x23374c1: lea    rdi,[rsp+0x30]
    0x23374c6: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23374cb: mov    rdi,rbx
    0x23374ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23372b0);
}

// XP2 pending 0x23374e0
void SimpleRequirementSet::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23374e0: ret
    */
    ::xp2::unimplemented(0x23374e0);
}

// Linux XP2 RVA 0x23376c0
const char* TestAll::GetTypeName() { return "REQUIREMENTSET_TEST_ALL"; }

// Linux XP2 RVA 0x23376d0
void TestAll::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Test All");
    info.Description("This requirement set is met if *all* of the inner requirements are met.");
}

// Linux XP2 RVA 0x2430aa0
TestAll::~TestAll() = default;

// Linux XP2 RVA 0x244d4a0
TestAll::TestAll() = default;

// Linux XP2 RVA 0x23379f0
const char* TestAny::GetTypeName() { return "REQUIREMENTSET_TEST_ANY"; }

// Linux XP2 RVA 0x2337a00
void TestAny::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Test Any");
    info.Description("This requirement set is met if *any* of the inner requirements are met.");
}

// Linux XP2 RVA 0x2430ac0
TestAny::~TestAny() = default;

// Linux XP2 RVA 0x244dab0
TestAny::TestAny() = default;

} // namespace GameEffects::RequirementSets

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233a7c0
const std::string& ConstRequirement::ToString() const {
    if (text_.empty()) {
        std::ostringstream out;
        out << GetInstanceId() << ":" << ConstRequirement::GetDefinition()->GetId();
        text_ = out.str();
    }
    return text_;
}

// XP2 pending 0x233a9e0
void ConstRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x233a9e0: ret
    */
    ::xp2::unimplemented(0x233a9e0);
}

// Linux XP2 RVA 0x233ae30
const std::string& SimpleRequirement::ToString() const {
    if (text_.empty()) {
        std::ostringstream out;
        out << GetInstanceId() << ":" << SimpleRequirement::GetDefinition()->GetId();
        text_ = out.str();
    }
    return text_;
}

// XP2 pending 0x233b050
void SimpleRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x233b050: ret
    */
    ::xp2::unimplemented(0x233b050);
}

} // namespace GameEffects::Requirements

namespace GameEffects {

// Linux XP2 RVA 0x233b720
bool SimpleRequirementDefinition::Matches(GameEffects::IRequirementDefinition* other) const {
    return other && GetTypeId() == other->GetTypeId() && GetImpact() == other->GetImpact() &&
           GetLikeliness() == other->GetLikeliness() && GetProgressWeight() == other->GetProgressWeight() &&
           IsInverse() == other->IsInverse() && IsPersistent() == other->IsPersistent() &&
           IsReverse() == other->IsReverse() && IsTriggered() == other->IsTriggered() &&
           GetArguments() == other->GetArguments();
}

} // namespace GameEffects

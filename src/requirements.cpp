#include "c6/requirements.hpp"

#include <limits>

namespace c6::requirements {

// Linux XP2 RVA 0x233b5c0
Definition Definition::Create(std::string&& name, std::uint32_t type, std::int32_t impact,
                              std::int32_t likeliness, std::int32_t weight, bool inverse,
                              bool persistent, bool reverse, bool triggered, modifiers::ModifierArguments&& args) {
    // Both rvalue parameters are copied by the native constructor.
    return {weight, inverse, persistent, triggered, name, type, impact, likeliness, reverse, args};
}

// Linux XP2 RVA 0x233b870
SetDefinition SetDefinition::Create(std::string&& name, std::uint32_t type, std::vector<std::string>&& members) {
    return {std::move(members), std::move(name), type};
}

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
    /* XP2 assembly
    0x2336710: ud2
    */
    throw "TODO: reconstruct 0x2336710";
}
// XP2 pending 0x23372b0
const std::__1::string & c6::requirements::SimpleRequirementSet::ToString() const {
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
    throw "TODO: reconstruct 0x23372b0";
}
// XP2 pending 0x23374e0
void c6::requirements::SimpleRequirementSet::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23374e0: ret
    */
    throw "TODO: reconstruct 0x23374e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAll
// XP2 pending 0x244d4a0
c6::requirements::TestAll::TestAll() {
    /* XP2 assembly
    0x244d4a0: push   rbx
    0x244d4a1: mov    rbx,rdi
    0x244d4a4: call   1f41f50 <GameEffects::RequirementSets::SimpleRequirementSet::SimpleRequirementSet()@plt>
    0x244d4a9: mov    rax,QWORD PTR [rip+0x16c3618]        # 3b10ac8 <vtable for GameEffects::RequirementSets::TestAll+0xd8290>
    0x244d4b0: add    rax,0x10
    0x244d4b4: mov    QWORD PTR [rbx],rax
    0x244d4b7: pop    rbx
    0x244d4b8: ret
    */
    throw "TODO: reconstruct 0x244d4a0";
}
// XP2 pending 0x2430aa0
c6::requirements::TestAll::~TestAll() {
    /* XP2 assembly
    0x2430aa0: push   rbx
    0x2430aa1: mov    rbx,rdi
    0x2430aa4: call   1e27930 <GameEffects::RequirementSets::SimpleRequirementSet::~SimpleRequirementSet()@plt>
    0x2430aa9: mov    rdi,rbx
    0x2430aac: pop    rbx
    0x2430aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430aa0";
}
// XP2 pending 0x23376c0
const char * c6::requirements::TestAll::GetTypeName() {
    /* XP2 assembly
    0x23376c0: lea    rax,[rip+0xada43b]        # 2e11b02 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52>
    0x23376c7: ret
    */
    throw "TODO: reconstruct 0x23376c0";
}
// XP2 pending 0x23376d0
void c6::requirements::TestAll::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23376d0: push   rbx
    0x23376d1: mov    rbx,rdi
    0x23376d4: lea    rsi,[rip+0xb5ec3e]        # 2e96319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbe9>
    0x23376db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23376e0: lea    rsi,[rip+0xb5ec3b]        # 2e96322 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbf2>
    0x23376e7: mov    rdi,rbx
    0x23376ea: pop    rbx
    0x23376eb: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23376d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAny
// XP2 pending 0x244dab0
c6::requirements::TestAny::TestAny() {
    /* XP2 assembly
    0x244dab0: push   rbx
    0x244dab1: mov    rbx,rdi
    0x244dab4: call   1f41f50 <GameEffects::RequirementSets::SimpleRequirementSet::SimpleRequirementSet()@plt>
    0x244dab9: mov    rax,QWORD PTR [rip+0x16c0410]        # 3b0ded0 <vtable for GameEffects::RequirementSets::TestAny+0xd55b8>
    0x244dac0: add    rax,0x10
    0x244dac4: mov    QWORD PTR [rbx],rax
    0x244dac7: pop    rbx
    0x244dac8: ret
    */
    throw "TODO: reconstruct 0x244dab0";
}
// XP2 pending 0x2430ac0
c6::requirements::TestAny::~TestAny() {
    /* XP2 assembly
    0x2430ac0: push   rbx
    0x2430ac1: mov    rbx,rdi
    0x2430ac4: call   1e27930 <GameEffects::RequirementSets::SimpleRequirementSet::~SimpleRequirementSet()@plt>
    0x2430ac9: mov    rdi,rbx
    0x2430acc: pop    rbx
    0x2430acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430ac0";
}
// XP2 pending 0x23379f0
const char * c6::requirements::TestAny::GetTypeName() {
    /* XP2 assembly
    0x23379f0: lea    rax,[rip+0xada123]        # 2e11b1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a>
    0x23379f7: ret
    */
    throw "TODO: reconstruct 0x23379f0";
}
// XP2 pending 0x2337a00
void c6::requirements::TestAny::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2337a00: push   rbx
    0x2337a01: mov    rbx,rdi
    0x2337a04: lea    rsi,[rip+0xb5e95f]        # 2e9636a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc3a>
    0x2337a0b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2337a10: lea    rsi,[rip+0xb5e95c]        # 2e96373 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc43>
    0x2337a17: mov    rdi,rbx
    0x2337a1a: pop    rbx
    0x2337a1b: jmp    1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2337a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::ConstRequirement
// XP2 pending 0x2430ba0
c6::requirements::ConstRequirement::~ConstRequirement() {
    /* XP2 assembly
    0x2430ba0: push   rbx
    0x2430ba1: mov    rbx,rdi
    0x2430ba4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2430ba9: mov    rdi,rbx
    0x2430bac: pop    rbx
    0x2430bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430ba0";
}
// XP2 pending 0x2436f40
c6::requirements::ConstRequirement::~ConstRequirement() {
    /* XP2 assembly
    0x2436f40: push   rbx
    0x2436f41: mov    rbx,rdi
    0x2436f44: mov    rax,QWORD PTR [rip+0x16d24d5]        # 3b09420 <vtable for GameEffects::Requirements::ConstRequirement+0xe0ac8>
    0x2436f4b: add    rax,0x10
    0x2436f4f: mov    QWORD PTR [rbx],rax
    0x2436f52: lea    rdi,[rbx+0x70]
    0x2436f56: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2436f5b: lea    rdi,[rbx+0x50]
    0x2436f5f: call   1f8a340 <GameCore::Message::SignalBase::ProtoSignal<void (GameEffects::IRequirement const*, GameEffects::RequirementState, GameEffects::RequirementState), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    0x2436f64: lea    rdi,[rbx+0x40]
    0x2436f68: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436f6d: lea    rdi,[rbx+0x30]
    0x2436f71: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436f76: lea    rdi,[rbx+0x20]
    0x2436f7a: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x2436f7f: mov    rdi,rbx
    0x2436f82: pop    rbx
    0x2436f83: jmp    1f71260 <GameEffects::IRequirement::~IRequirement()@plt>
    */
    throw "TODO: reconstruct 0x2436f40";
}
// XP2 pending 0x233a7c0
const std::__1::string & c6::requirements::ConstRequirement::ToString() const {
    /* XP2 assembly
    0x233a7c0: push   rbp
    0x233a7c1: push   r15
    0x233a7c3: push   r14
    0x233a7c5: push   r13
    0x233a7c7: push   r12
    0x233a7c9: push   rbx
    0x233a7ca: sub    rsp,0x148
    0x233a7d1: mov    rbx,rdi
    0x233a7d4: mov    al,BYTE PTR [rbx+0x70]
    0x233a7d7: test   al,0x1
    0x233a7d9: jne    233a7e2
    0x233a7db: shr    al,1
    0x233a7dd: movzx  eax,al
    0x233a7e0: jmp    233a7e6
    0x233a7e2: mov    rax,QWORD PTR [rbx+0x78]
    0x233a7e6: lea    r14,[rbx+0x70]
    0x233a7ea: test   rax,rax
    0x233a7ed: jne    233a976
    0x233a7f3: lea    r12,[rsp+0xb0]
    0x233a7fb: mov    rbp,QWORD PTR [rip+0x17e2ab6]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x233a802: lea    r13,[rbp+0x40]
    0x233a806: mov    QWORD PTR [rsp+0x40],r13
    0x233a80b: lea    r15,[rsp+0x48]
    0x233a810: mov    rax,QWORD PTR [rip+0x17dda31]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x233a817: lea    rcx,[rax+0x18]
    0x233a81b: mov    QWORD PTR [rsp+0x30],rcx
    0x233a820: add    rax,0x40
    0x233a824: mov    QWORD PTR [rsp+0xb0],rax
    0x233a82c: mov    QWORD PTR [rsp+0x38],0x0
    0x233a835: mov    rdi,r12
    0x233a838: mov    rsi,r15
    0x233a83b: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x233a840: mov    QWORD PTR [rsp+0x138],0x0
    0x233a84c: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x233a851: mov    DWORD PTR [rsp+0x140],eax
    0x233a858: lea    rax,[rbp+0x18]
    0x233a85c: mov    QWORD PTR [rsp+0x30],rax
    0x233a861: add    rbp,0x68
    0x233a865: mov    QWORD PTR [rsp+0xb0],rbp
    0x233a86d: mov    QWORD PTR [rsp+0x40],r13
    0x233a872: mov    rdi,r15
    0x233a875: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x233a87a: mov    rax,QWORD PTR [rip+0x17d2457]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233a881: add    rax,0x10
    0x233a885: mov    QWORD PTR [rsp+0x48],rax
    0x233a88a: xorps  xmm0,xmm0
    0x233a88d: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233a895: movups XMMWORD PTR [rsp+0x88],xmm0
    0x233a89d: mov    DWORD PTR [rsp+0xa8],0x18
    0x233a8a8: mov    rax,QWORD PTR [rbx]
    0x233a8ab: mov    rdi,rbx
    0x233a8ae: call   QWORD PTR [rax+0x18]
    0x233a8b1: lea    rdi,[rsp+0x40]
    0x233a8b6: mov    esi,eax
    0x233a8b8: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x233a8bd: lea    rsi,[rip+0xc1733a]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x233a8c4: mov    rdi,rax
    0x233a8c7: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x233a8cc: mov    r12,rax
    0x233a8cf: mov    rdi,rbx
    0x233a8d2: call   1e101a0 <GameEffects::Requirements::ConstRequirement::GetDefinition() const@plt>
    0x233a8d7: mov    rdi,QWORD PTR [rax]
    0x233a8da: mov    rax,QWORD PTR [rdi]
    0x233a8dd: call   QWORD PTR [rax+0x10]
    0x233a8e0: mov    rdi,r12
    0x233a8e3: mov    rsi,rax
    0x233a8e6: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233a8eb: lea    rdi,[rsp+0x10]
    0x233a8f0: mov    rsi,r15
    0x233a8f3: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x233a8f8: test   BYTE PTR [r14],0x1
    0x233a8fc: jne    233a917
    0x233a8fe: lea    rdi,[r14+0x1]
    0x233a902: mov    BYTE PTR [rsp+0xf],0x0
    0x233a907: lea    rsi,[rsp+0xf]
    0x233a90c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233a911: mov    BYTE PTR [r14],0x0
    0x233a915: jmp    233a935
    0x233a917: mov    rdi,QWORD PTR [rbx+0x80]
    0x233a91e: mov    BYTE PTR [rsp+0xf],0x0
    0x233a923: lea    rsi,[rsp+0xf]
    0x233a928: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233a92d: mov    QWORD PTR [rbx+0x78],0x0
    0x233a935: xor    esi,esi
    0x233a937: mov    rdi,r14
    0x233a93a: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233a93f: mov    rax,QWORD PTR [rsp+0x20]
    0x233a944: mov    QWORD PTR [r14+0x10],rax
    0x233a948: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x233a94d: movups XMMWORD PTR [r14],xmm0
    0x233a951: xorps  xmm0,xmm0
    0x233a954: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233a959: mov    QWORD PTR [rsp+0x20],0x0
    0x233a962: lea    rdi,[rsp+0x10]
    0x233a967: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233a96c: lea    rdi,[rsp+0x30]
    0x233a971: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233a976: mov    rax,r14
    0x233a979: add    rsp,0x148
    0x233a980: pop    rbx
    0x233a981: pop    r12
    0x233a983: pop    r13
    0x233a985: pop    r14
    0x233a987: pop    r15
    0x233a989: pop    rbp
    0x233a98a: ret
    0x233a98b: mov    rdi,rax
    0x233a98e: call   1fcd1f0 <__clang_call_terminate>
    0x233a993: jmp    233a9c2
    0x233a995: mov    rbx,rax
    0x233a998: mov    rsi,QWORD PTR [rip+0x17d4699]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233a99f: add    rsi,0x8
    0x233a9a3: lea    rdi,[rsp+0x30]
    0x233a9a8: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x233a9ad: jmp    233a9b2
    0x233a9af: mov    rbx,rax
    0x233a9b2: mov    rdi,r12
    0x233a9b5: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x233a9ba: mov    rdi,rbx
    0x233a9bd: call   1f76d40 <_Unwind_Resume@plt>
    0x233a9c2: mov    rbx,rax
    0x233a9c5: lea    rdi,[rsp+0x30]
    0x233a9ca: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233a9cf: mov    rdi,rbx
    0x233a9d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233a7c0";
}
// XP2 pending 0x233a9e0
void c6::requirements::ConstRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x233a9e0: ret
    */
    throw "TODO: reconstruct 0x233a9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::SimpleRequirement
// XP2 pending 0x233abb0
c6::requirements::SimpleRequirement::~SimpleRequirement() {
    /* XP2 assembly
    0x233abb0: ud2
    */
    throw "TODO: reconstruct 0x233abb0";
}
// XP2 pending 0x233ae30
const std::__1::string & c6::requirements::SimpleRequirement::ToString() const {
    /* XP2 assembly
    0x233ae30: push   rbp
    0x233ae31: push   r15
    0x233ae33: push   r14
    0x233ae35: push   r13
    0x233ae37: push   r12
    0x233ae39: push   rbx
    0x233ae3a: sub    rsp,0x148
    0x233ae41: mov    rbx,rdi
    0x233ae44: mov    al,BYTE PTR [rbx+0x70]
    0x233ae47: test   al,0x1
    0x233ae49: jne    233ae52
    0x233ae4b: shr    al,1
    0x233ae4d: movzx  eax,al
    0x233ae50: jmp    233ae56
    0x233ae52: mov    rax,QWORD PTR [rbx+0x78]
    0x233ae56: lea    r14,[rbx+0x70]
    0x233ae5a: test   rax,rax
    0x233ae5d: jne    233afe6
    0x233ae63: lea    r12,[rsp+0xb0]
    0x233ae6b: mov    rbp,QWORD PTR [rip+0x17e2446]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x233ae72: lea    r13,[rbp+0x40]
    0x233ae76: mov    QWORD PTR [rsp+0x40],r13
    0x233ae7b: lea    r15,[rsp+0x48]
    0x233ae80: mov    rax,QWORD PTR [rip+0x17dd3c1]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x233ae87: lea    rcx,[rax+0x18]
    0x233ae8b: mov    QWORD PTR [rsp+0x30],rcx
    0x233ae90: add    rax,0x40
    0x233ae94: mov    QWORD PTR [rsp+0xb0],rax
    0x233ae9c: mov    QWORD PTR [rsp+0x38],0x0
    0x233aea5: mov    rdi,r12
    0x233aea8: mov    rsi,r15
    0x233aeab: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x233aeb0: mov    QWORD PTR [rsp+0x138],0x0
    0x233aebc: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x233aec1: mov    DWORD PTR [rsp+0x140],eax
    0x233aec8: lea    rax,[rbp+0x18]
    0x233aecc: mov    QWORD PTR [rsp+0x30],rax
    0x233aed1: add    rbp,0x68
    0x233aed5: mov    QWORD PTR [rsp+0xb0],rbp
    0x233aedd: mov    QWORD PTR [rsp+0x40],r13
    0x233aee2: mov    rdi,r15
    0x233aee5: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x233aeea: mov    rax,QWORD PTR [rip+0x17d1de7]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x233aef1: add    rax,0x10
    0x233aef5: mov    QWORD PTR [rsp+0x48],rax
    0x233aefa: xorps  xmm0,xmm0
    0x233aefd: movups XMMWORD PTR [rsp+0x98],xmm0
    0x233af05: movups XMMWORD PTR [rsp+0x88],xmm0
    0x233af0d: mov    DWORD PTR [rsp+0xa8],0x18
    0x233af18: mov    rax,QWORD PTR [rbx]
    0x233af1b: mov    rdi,rbx
    0x233af1e: call   QWORD PTR [rax+0x18]
    0x233af21: lea    rdi,[rsp+0x40]
    0x233af26: mov    esi,eax
    0x233af28: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x233af2d: lea    rsi,[rip+0xc16cca]        # 2f51bfe <typeinfo name for CoreComponentContainer<GameCore::Game::Component::IInstance>+0x63e>
    0x233af34: mov    rdi,rax
    0x233af37: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x233af3c: mov    r12,rax
    0x233af3f: mov    rdi,rbx
    0x233af42: call   1e229c0 <GameEffects::Requirements::SimpleRequirement::GetDefinition() const@plt>
    0x233af47: mov    rdi,QWORD PTR [rax]
    0x233af4a: mov    rax,QWORD PTR [rdi]
    0x233af4d: call   QWORD PTR [rax+0x10]
    0x233af50: mov    rdi,r12
    0x233af53: mov    rsi,rax
    0x233af56: call   1f2c200 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <char, std::__1::char_traits<char>, std::__1::allocator<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233af5b: lea    rdi,[rsp+0x10]
    0x233af60: mov    rsi,r15
    0x233af63: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x233af68: test   BYTE PTR [r14],0x1
    0x233af6c: jne    233af87
    0x233af6e: lea    rdi,[r14+0x1]
    0x233af72: mov    BYTE PTR [rsp+0xf],0x0
    0x233af77: lea    rsi,[rsp+0xf]
    0x233af7c: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233af81: mov    BYTE PTR [r14],0x0
    0x233af85: jmp    233afa5
    0x233af87: mov    rdi,QWORD PTR [rbx+0x80]
    0x233af8e: mov    BYTE PTR [rsp+0xf],0x0
    0x233af93: lea    rsi,[rsp+0xf]
    0x233af98: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x233af9d: mov    QWORD PTR [rbx+0x78],0x0
    0x233afa5: xor    esi,esi
    0x233afa7: mov    rdi,r14
    0x233afaa: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x233afaf: mov    rax,QWORD PTR [rsp+0x20]
    0x233afb4: mov    QWORD PTR [r14+0x10],rax
    0x233afb8: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x233afbd: movups XMMWORD PTR [r14],xmm0
    0x233afc1: xorps  xmm0,xmm0
    0x233afc4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233afc9: mov    QWORD PTR [rsp+0x20],0x0
    0x233afd2: lea    rdi,[rsp+0x10]
    0x233afd7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233afdc: lea    rdi,[rsp+0x30]
    0x233afe1: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233afe6: mov    rax,r14
    0x233afe9: add    rsp,0x148
    0x233aff0: pop    rbx
    0x233aff1: pop    r12
    0x233aff3: pop    r13
    0x233aff5: pop    r14
    0x233aff7: pop    r15
    0x233aff9: pop    rbp
    0x233affa: ret
    0x233affb: mov    rdi,rax
    0x233affe: call   1fcd1f0 <__clang_call_terminate>
    0x233b003: jmp    233b032
    0x233b005: mov    rbx,rax
    0x233b008: mov    rsi,QWORD PTR [rip+0x17d4029]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x233b00f: add    rsi,0x8
    0x233b013: lea    rdi,[rsp+0x30]
    0x233b018: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x233b01d: jmp    233b022
    0x233b01f: mov    rbx,rax
    0x233b022: mov    rdi,r12
    0x233b025: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x233b02a: mov    rdi,rbx
    0x233b02d: call   1f76d40 <_Unwind_Resume@plt>
    0x233b032: mov    rbx,rax
    0x233b035: lea    rdi,[rsp+0x30]
    0x233b03a: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x233b03f: mov    rdi,rbx
    0x233b042: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x233ae30";
}
// XP2 pending 0x233b050
void c6::requirements::SimpleRequirement::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x233b050: ret
    */
    throw "TODO: reconstruct 0x233b050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleRequirementDefinition
// XP2 pending 0x2430c80
c6::requirements::Definition::~Definition() {
    /* XP2 assembly
    0x2430c80: push   rbx
    0x2430c81: mov    rbx,rdi
    0x2430c84: mov    rax,QWORD PTR [rip+0x16ee115]        # 3b1eda0 <vtable for GameEffects::SimpleRequirementDefinition+0xf6230>
    0x2430c8b: add    rax,0x10
    0x2430c8f: mov    QWORD PTR [rbx],rax
    0x2430c92: lea    rdi,[rbx+0x28]
    0x2430c96: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x2430c9b: lea    rdi,[rbx+0x8]
    0x2430c9f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430ca4: mov    rdi,rbx
    0x2430ca7: pop    rbx
    0x2430ca8: jmp    1f56460 <GameEffects::IRequirementDefinition::~IRequirementDefinition()@plt>
    */
    throw "TODO: reconstruct 0x2430c80";
}
// XP2 pending 0x2430cb0
c6::requirements::Definition::~Definition() {
    /* XP2 assembly
    0x2430cb0: push   rbx
    0x2430cb1: mov    rbx,rdi
    0x2430cb4: call   1ee4f60 <GameEffects::SimpleRequirementDefinition::~SimpleRequirementDefinition()@plt>
    0x2430cb9: mov    rdi,rbx
    0x2430cbc: pop    rbx
    0x2430cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430cb0";
}
// XP2 pending 0x233b720
bool c6::requirements::Definition::Matches(GameEffects::IRequirementDefinition * other) const {
    /* XP2 assembly
    0x233b720: push   rbp
    0x233b721: push   r15
    0x233b723: push   r14
    0x233b725: push   rbx
    0x233b726: push   rax
    0x233b727: mov    rbx,rsi
    0x233b72a: mov    r14,rdi
    0x233b72d: test   rbx,rbx
    0x233b730: je     233b860
    0x233b736: mov    rdi,r14
    0x233b739: call   1f98bd0 <GameEffects::SimpleRequirementDefinition::GetTypeId() const@plt>
    0x233b73e: mov    ebp,eax
    0x233b740: mov    rax,QWORD PTR [rbx]
    0x233b743: mov    rdi,rbx
    0x233b746: call   QWORD PTR [rax+0x18]
    0x233b749: cmp    ebp,eax
    0x233b74b: jne    233b860
    0x233b751: mov    rdi,r14
    0x233b754: call   1f4c9c0 <GameEffects::SimpleRequirementDefinition::GetImpact() const@plt>
    0x233b759: mov    ebp,eax
    0x233b75b: mov    rax,QWORD PTR [rbx]
    0x233b75e: mov    rdi,rbx
    0x233b761: call   QWORD PTR [rax+0x30]
    0x233b764: cmp    ebp,eax
    0x233b766: jne    233b860
    0x233b76c: mov    rdi,r14
    0x233b76f: call   1e0e9d0 <GameEffects::SimpleRequirementDefinition::GetLikeliness() const@plt>
    0x233b774: mov    ebp,eax
    0x233b776: mov    rax,QWORD PTR [rbx]
    0x233b779: mov    rdi,rbx
    0x233b77c: call   QWORD PTR [rax+0x38]
    0x233b77f: cmp    ebp,eax
    0x233b781: jne    233b860
    0x233b787: mov    rdi,r14
    0x233b78a: call   1f42030 <GameEffects::SimpleRequirementDefinition::GetProgressWeight() const@plt>
    0x233b78f: mov    ebp,eax
    0x233b791: mov    rax,QWORD PTR [rbx]
    0x233b794: mov    rdi,rbx
    0x233b797: call   QWORD PTR [rax+0x40]
    0x233b79a: cmp    ebp,eax
    0x233b79c: jne    233b860
    0x233b7a2: mov    rdi,r14
    0x233b7a5: call   1e54170 <GameEffects::SimpleRequirementDefinition::IsInverse() const@plt>
    0x233b7aa: mov    ebp,eax
    0x233b7ac: mov    rax,QWORD PTR [rbx]
    0x233b7af: mov    rdi,rbx
    0x233b7b2: call   QWORD PTR [rax+0x48]
    0x233b7b5: cmp    bpl,al
    0x233b7b8: jne    233b860
    0x233b7be: mov    rdi,r14
    0x233b7c1: call   1eb7b70 <GameEffects::SimpleRequirementDefinition::IsPersistent() const@plt>
    0x233b7c6: mov    ebp,eax
    0x233b7c8: mov    rax,QWORD PTR [rbx]
    0x233b7cb: mov    rdi,rbx
    0x233b7ce: call   QWORD PTR [rax+0x50]
    0x233b7d1: cmp    bpl,al
    0x233b7d4: jne    233b860
    0x233b7da: mov    rdi,r14
    0x233b7dd: call   1ebc8f0 <GameEffects::SimpleRequirementDefinition::IsReverse() const@plt>
    0x233b7e2: mov    ebp,eax
    0x233b7e4: mov    rax,QWORD PTR [rbx]
    0x233b7e7: mov    rdi,rbx
    0x233b7ea: call   QWORD PTR [rax+0x58]
    0x233b7ed: cmp    bpl,al
    0x233b7f0: jne    233b860
    0x233b7f2: mov    rdi,r14
    0x233b7f5: call   1e2a9f0 <GameEffects::SimpleRequirementDefinition::IsTriggered() const@plt>
    0x233b7fa: mov    ebp,eax
    0x233b7fc: mov    rax,QWORD PTR [rbx]
    0x233b7ff: mov    rdi,rbx
    0x233b802: call   QWORD PTR [rax+0x60]
    0x233b805: cmp    bpl,al
    0x233b808: jne    233b860
    0x233b80a: mov    rdi,r14
    0x233b80d: call   1f360f0 <GameEffects::SimpleRequirementDefinition::GetArguments() const@plt>
    0x233b812: mov    r15,rax
    0x233b815: mov    rax,QWORD PTR [rbx]
    0x233b818: mov    rdi,rbx
    0x233b81b: call   QWORD PTR [rax+0x20]
    0x233b81e: mov    rcx,QWORD PTR [r15+0x8]
    0x233b822: sub    rcx,QWORD PTR [r15]
    0x233b825: mov    rdx,QWORD PTR [rax+0x8]
    0x233b829: sub    rdx,QWORD PTR [rax]
    0x233b82c: cmp    rcx,rdx
    0x233b82f: jne    233b860
    0x233b831: mov    r14,QWORD PTR [r15]
    0x233b834: mov    rbp,QWORD PTR [r15+0x8]
    0x233b838: mov    bl,0x1
    0x233b83a: cmp    r14,rbp
    0x233b83d: je     233b862
    0x233b83f: mov    r15,QWORD PTR [rax]
    0x233b842: mov    rdi,r14
    0x233b845: mov    rsi,r15
    0x233b848: call   1e0fe90 <GameEffects::ArgumentDefinition::operator==(GameEffects::ArgumentDefinition const&) const@plt>
    0x233b84d: test   al,al
    0x233b84f: je     233b860
    0x233b851: add    r14,0x78
    0x233b855: add    r15,0x78
    0x233b859: cmp    rbp,r14
    0x233b85c: jne    233b842
    0x233b85e: jmp    233b862
    0x233b860: xor    ebx,ebx
    0x233b862: mov    eax,ebx
    0x233b864: add    rsp,0x8
    0x233b868: pop    rbx
    0x233b869: pop    r14
    0x233b86b: pop    r15
    0x233b86d: pop    rbp
    0x233b86e: ret
    */
    throw "TODO: reconstruct 0x233b720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleRequirementSetDefinition
// XP2 pending 0x2430cd0
c6::requirements::SetDefinition::~SetDefinition() {
    /* XP2 assembly
    0x2430cd0: push   rbx
    0x2430cd1: mov    rbx,rdi
    0x2430cd4: mov    rax,QWORD PTR [rip+0x16e7345]        # 3b18020 <vtable for GameEffects::SimpleRequirementSetDefinition+0xef430>
    0x2430cdb: add    rax,0x10
    0x2430cdf: mov    QWORD PTR [rbx],rax
    0x2430ce2: lea    rdi,[rbx+0x28]
    0x2430ce6: call   1f6aa00 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x2430ceb: lea    rdi,[rbx+0x8]
    0x2430cef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430cf4: mov    rdi,rbx
    0x2430cf7: pop    rbx
    0x2430cf8: jmp    1e8a430 <GameEffects::IRequirementSetDefinition::~IRequirementSetDefinition()@plt>
    */
    throw "TODO: reconstruct 0x2430cd0";
}
// XP2 pending 0x2430d00
c6::requirements::SetDefinition::~SetDefinition() {
    /* XP2 assembly
    0x2430d00: push   rbx
    0x2430d01: mov    rbx,rdi
    0x2430d04: call   1fb1250 <GameEffects::SimpleRequirementSetDefinition::~SimpleRequirementSetDefinition()@plt>
    0x2430d09: mov    rdi,rbx
    0x2430d0c: pop    rbx
    0x2430d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430d00";
}
#endif // XP2 scaffold

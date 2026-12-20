#include "Platform/Math.hpp"
#include "GameAttribute.hpp"

#include "Serialization/Array.hpp"
#include "TrackedAttributes.hpp"
#include "Serialization/Tracked.hpp"

namespace {
// Preserve the statistics stream depth limit across nested stream operators.
struct TrackedDepth {
    explicit TrackedDepth(std::ios_base& stream) : stream(stream) {
        auto& depth = stream.iword(index);
        if (depth > 64) throw std::length_error("excessive tracked history");
        ++depth;
    }
    ~TrackedDepth() { --stream.iword(index); }
    std::ios_base& stream;
    static inline const int index = std::ios_base::xalloc();
};
} // namespace

// Linux XP2 RVA 0x1fe7290
FixedPointT<8> TrackedValue::Value() const {
    auto result = m_Value;
    if (m_MaximumValue.IsValid()) result = Platform::Min(result, m_MaximumValue.Get());
    if (m_MinimumValue.IsValid()) result = Platform::Max(result, m_MinimumValue.Get());
    return result;
}

// Linux XP2 RVA 0x1fe53a0
FixedPointT<8> GameAttribute::Value() const {
    return FixedPointT<8>::FromRaw(
        Simulation::GameAttribute::ApplyModifier(m_Base.Value().raw, m_Modifier.Value().raw));
}

// Linux XP2 RVA 0x2424640
FixedPointT<8> TrackedValue::DeleteSteps(TrackedValueId id, bool recursive) {
    FixedPointT<8> removed{};
    std::erase_if(m_Steps, [&](const TrackedStep& step) {
        if (std::get<2>(step) != id) return false;
        removed += std::get<0>(step).Value();
        return true;
    });
    if (recursive)
        for (auto& step : m_Steps) removed += std::get<0>(step).DeleteSteps(id, true);
    m_Value -= removed;
    return removed;
}

// Linux XP2 RVA 0x2126b20
void TrackedValue::AddStep(FixedPointT<8> value, const char* key) {
    AddStep(TrackedValue(false, value), 0, 0, key);
}

// Linux XP2 RVA 0x289c070
void TrackedValue::AddStep(TrackedValue&& value, const char* key) {
    AddStep(std::move(value), 0, 0, key);
}

// Linux XP2 RVA 0x2128a70
void TrackedValue::AddStep(TrackedValue&& value, TrackedValueId id, TrackedValuePriority priority, const char* key) {
    if (m_IncludeSteps && value.Value() != FixedPointT<8>{0})
        AddStep(std::move(value), id, priority, Localization::Lookup(key));
    else
        m_Value += value.Value();
}

// Linux XP2 RVA 0x2a804d0
void TrackedValue::AddStep(const char* key) {
    AddStep(0, 0, key);
}

// Linux XP2 RVA 0x2a81dc0
void TrackedValue::AddStep(TrackedValueId id, TrackedValuePriority priority, const char* key) {
    if (m_IncludeSteps) AddStep(id, priority, Localization::Lookup(key));
}

// Linux XP2 RVA 0x2128b40
void TrackedValue::AddStep(TrackedValue&& value, unsigned int id, int priority, Localization::String&& label) {
    m_Value += value.Value();
    if (!m_IncludeSteps || !value.Value().raw) return;
    const auto pos = std::lower_bound(m_Steps.begin(), m_Steps.end(), priority, TrackedStepComparer{});
    m_Steps.emplace(pos, value, label, id, priority);
}

// Linux XP2 RVA 0x2a81e30
void TrackedValue::AddStep(unsigned int id, int priority, Localization::String&& label) {
    if (!m_IncludeSteps) return;
    const auto pos = std::lower_bound(m_Steps.begin(), m_Steps.end(), priority, TrackedStepComparer{});
    m_Steps.emplace(pos, TrackedValue(false, {}), label, id, priority);
}

// Linux XP2 RVA 0x2d4e340
std::ostream& operator<<(std::ostream& out, const GameAttribute& value) {
    value.save(out);
    return out;
}

// Linux XP2 RVA 0x2d4e360
std::istream& operator>>(std::istream& in, GameAttribute& value) {
    value.load(in);
    return in;
}

// Linux XP2 RVA 0x2d4e380
std::ostream& operator<<(std::ostream& out, const TrackedValue& value) {
    value.save(out);
    return out;
}

// Linux XP2 RVA 0x2d4e3a0
std::istream& operator>>(std::istream& in, TrackedValue& value) {
    value.load(in);
    return in;
}

// Linux XP2 RVA 0x2d509b0
void GameAttribute::save(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 1u);
    out << m_Base << m_Modifier;
}

// Linux XP2 RVA 0x2d509f0
void GameAttribute::load(std::istream& in) {
    int version;
    Simulation::MessageStream::Read(in, version);
    if (version >= 1) in >> m_Base >> m_Modifier;
}

// Linux XP2 RVA 0x2d50a60
void TrackedValue::save(std::ostream& out) const {
    TrackedDepth depth(out);
    Simulation::MessageStream::WriteTracked(out, m_Value, m_IncludeSteps, m_MinimumValue, m_MaximumValue,
                                     m_Steps.size());
    for (const auto& [value, label, id, priority] : m_Steps) {
        Simulation::MessageStream::Write(out, priority);
        Simulation::MessageStream::Write(out, id);
        Serialization::Write(out, Localization::String(label));
        out << TrackedValue(value);
    }
}

// Linux XP2 RVA 0x2d50c00
void TrackedValue::load(std::istream& in) {
    TrackedDepth depth(in);
    const int count = Simulation::MessageStream::ReadTracked(in, m_Value, m_IncludeSteps, m_MinimumValue, m_MaximumValue);
    m_Steps.reserve(count);
    for (int i = 0; i < count; ++i) {
        Localization::String label;
        TrackedValue value(true, {});
        int priority;
        unsigned int id;
        Simulation::MessageStream::Read(in, priority);
        Simulation::MessageStream::Read(in, id);
        Serialization::Read(in, label);
        in >> value;
        m_Steps.push_back({value, label, id, priority});
    }
}

// Linux XP2 RVA 0x2128a20
TrackedValue::TrackedValue(bool includeSteps, FixedPointT<8> value)
    : m_Value(value), m_IncludeSteps(includeSteps) {}

// Linux XP2 RVA 0x1fe5470
void TrackedValue::SetMinValue(const FixedPointT<8>& value) { m_MinimumValue = value; }

// Linux XP2 RVA 0x1fe5480
void TrackedValue::SetMaxValue(const FixedPointT<8>& value) { m_MaximumValue = value; }

// Linux XP2 RVA 0x289cfe0
bool TrackedValue::IncludeSteps() const { return m_IncludeSteps; }

// Linux XP2 RVA 0x271c0f0
const TrackedValue::TrackedSteps& TrackedValue::Steps() const { return m_Steps; }

// Linux XP2 RVA 0x289c040
void TrackedValue::ReserveSteps(unsigned int count) {
    if (IncludeSteps()) m_Steps.reserve(count);
}

// Linux XP2 RVA 0x289c250
void TrackedValue::ShrinkToFit() { m_Steps.shrink_to_fit(); }

// Linux XP2 RVA 0x2128eb0
bool TrackedValue::TrackedStepComparer::operator()(const TrackedStep& step, const int& priority) const {
    return std::get<3>(step) < priority;
}

// Linux XP2 RVA 0x2126a00
GameAttribute::GameAttribute(bool includeSteps, FixedPointT<8> base, FixedPointT<8> modifier)
    : m_Base(includeSteps, base), m_Modifier(includeSteps, modifier) {}

// Linux XP2 RVA 0x2126a70
TrackedValue& GameAttribute::Base() { return m_Base; }

// Linux XP2 RVA 0x271be90
const TrackedValue& GameAttribute::Base() const { return m_Base; }

// Linux XP2 RVA 0x1fe5460
TrackedValue& GameAttribute::Modifier() { return m_Modifier; }

// Linux XP2 RVA 0x271c0e0
const TrackedValue& GameAttribute::Modifier() const { return m_Modifier; }

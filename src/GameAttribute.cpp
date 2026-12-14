#include "GameAttribute.hpp"

#include "Serialization/Array.hpp"
#include "TrackedAttributes.hpp"
#include "Serialization/Tracked.hpp"

// Linux XP2 RVA 0x1fe7290
FixedPointT<8> TrackedValue::Value() const {
    auto result = m_Value;
    if (m_MaximumValue.IsValid()) result.raw = std::min(result.raw, m_MaximumValue.Get().raw);
    if (m_MinimumValue.IsValid()) result.raw = std::max(result.raw, m_MinimumValue.Get().raw);
    return result;
}

// Linux XP2 RVA 0x1fe53a0
FixedPointT<8> GameAttribute::Value() const {
    return FixedPointT<8>::FromRaw(
        Simulation::GameAttribute::ApplyModifier(m_Base.Value().raw, m_Modifier.Value().raw));
}

// Linux XP2 RVA 0x2128b40
void TrackedValue::AddStep(TrackedValue&& value, unsigned int id, int priority, Localization::String&& label) {
    m_Value.raw = static_cast<int>(static_cast<unsigned>(m_Value.raw) + value.Value().raw);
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

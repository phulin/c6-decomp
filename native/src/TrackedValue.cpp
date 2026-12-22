#include "GameAttribute.hpp"
#include "FixedPointT.inl"
#include "GameCore/Optional.inl"
#include "Localization/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "TrackedValue.inl"
#include "Platform/Math.inl"

#include "ASL/StdLib/Lower_bound.inl"

#include <utility>

// Linux XP2 RVA 0x1fe7290
FixedPointT<8> TrackedValue::Value() const {
    auto result = m_Value;
    if (m_MaximumValue.IsValid()) result = Platform::Min(result, m_MaximumValue.Get());
    if (m_MinimumValue.IsValid()) result = Platform::Max(result, m_MinimumValue.Get());
    return result;
}

// Linux XP2 RVA 0x2424640
FixedPointT<8> TrackedValue::DeleteSteps(TrackedValueId id, bool recursive) {
    FixedPointT<8> removed(0);
    auto dest = m_Steps.begin();
    for (auto it = m_Steps.begin(); it != m_Steps.end(); ++it) {
        if (std::get<2>(*it) == id) {
            removed += std::get<0>(*it).Value();
        } else {
            std::get<0>(*dest) = std::move(std::get<0>(*it));
            std::get<1>(*dest).operator=(std::get<1>(*it));
            std::get<2>(*dest) = std::get<2>(*it);
            std::get<3>(*dest) = std::get<3>(*it);
            ++dest;
        }
    }
    m_Steps.erase(dest, m_Steps.end());
    if (recursive)
        for (auto& step : m_Steps) removed += std::get<0>(step).DeleteSteps(id, recursive);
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
    if (m_IncludeSteps && value.Value() != FixedPointT<8>(0)) {
        const auto pos = ASL::StdLib::Lower_bound::lower_bound(
            m_Steps.begin(), m_Steps.end(), priority, TrackedStepComparer{});
        m_Steps.emplace(pos, value, label, id, priority);
    }
}

// Linux XP2 RVA 0x2a81e30
void TrackedValue::AddStep(unsigned int id, int priority, Localization::String&& label) {
    if (!m_IncludeSteps) return;
    const auto pos = ASL::StdLib::Lower_bound::lower_bound(
        m_Steps.begin(), m_Steps.end(), priority, TrackedStepComparer{});
    m_Steps.emplace(pos, TrackedValue(false, FixedPointT<8>(0)), label, id, priority);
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

// Linux XP2 RVA 0x2d50a60
void TrackedValue::save(Serialization::OStream& saveTo) const {
    saveTo << TrackedValueSerializationVersion;
    saveTo << m_Value;
    saveTo << m_IncludeSteps;

    {
        bool isValid = m_MinimumValue.IsValid();
        saveTo << isValid;
    }
    if (m_MinimumValue.IsValid()) saveTo << m_MinimumValue.Get();

    {
        bool isValid = m_MaximumValue.IsValid();
        saveTo << isValid;
    }
    if (m_MaximumValue.IsValid()) saveTo << m_MaximumValue.Get();

    saveTo << static_cast<int>(m_Steps.size());
    for (const TrackedStep& rStep : m_Steps) {
        {
            TrackedValuePriority priority = std::get<3>(rStep);
            saveTo << priority;
        }
        {
            TrackedValueId id = std::get<2>(rStep);
            saveTo << id;
        }
        {
            Localization::String savedString(std::get<1>(rStep));
            saveTo << savedString;
        }
        {
            TrackedValue savedValue(std::get<0>(rStep));
            saveTo << savedValue;
        }
    }
}

// Linux XP2 RVA 0x2d50c00
void TrackedValue::load(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    Serialization::ReadVersioned(loadFrom, m_Value, iVersion, 1, 0);
    Serialization::ReadVersioned(loadFrom, m_IncludeSteps, iVersion, 1, true);

    bool bValid;
    Serialization::ReadVersioned(loadFrom, bValid, iVersion, 1, false);
    if (bValid) {
        FixedPointT<8> fValue;
        Serialization::ReadVersioned(loadFrom, fValue, iVersion, 1, FixedPointT<8>(0.0f));
        m_MinimumValue.Assign(fValue);
    }

    Serialization::ReadVersioned(loadFrom, bValid, iVersion, 1, false);
    if (bValid) {
        FixedPointT<8> fValue;
        Serialization::ReadVersioned(loadFrom, fValue, iVersion, 1, FixedPointT<8>(0.0f));
        m_MaximumValue.Assign(fValue);
    }

    int iSteps;
    Serialization::ReadVersioned(loadFrom, iSteps, iVersion, 1, 0);
    m_Steps.reserve(iSteps);
    for (int i = 0; i < iSteps; ++i) {
        Localization::String savedString;
        TrackedValue savedValue(true, FixedPointT<8>(0));
        TrackedValuePriority savedPriority;
        TrackedValueId savedID;
        Serialization::ReadVersioned(loadFrom, savedPriority, iVersion, 1, 0);
        Serialization::ReadVersioned(loadFrom, savedID, iVersion, 1, 0);
        Serialization::ReadVersioned(loadFrom, savedString, iVersion, 1, Localization::String());
        Serialization::ReadVersioned(loadFrom, savedValue, iVersion, 1,
                                     TrackedValue(true, FixedPointT<8>(0)));
        TrackedStep savedStep(savedValue, savedString, savedID, savedPriority);
        m_Steps.push_back(std::move(savedStep));
    }
}

// Argument packs used by XP2's localized value breakdowns.
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, const char*&&);
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, const char (&)[17]);
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, int&);
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, const char*&&, int&&);
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, const char*&&, int&&, int&);
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, const char*&&, int&, int&);
template void TrackedValue::AddStep(GameCore::FixedPoint, const char*, const char*&&, int&, int&, int&);
template void TrackedValue::AddStep(GameCore::FixedPoint, unsigned, int, const char*, float&&);
template void TrackedValue::AddStep(GameCore::FixedPoint, unsigned, int, const char*, int&&);

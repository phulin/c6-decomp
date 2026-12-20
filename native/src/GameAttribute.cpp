#include "GameAttribute.hpp"
#include "FixedPointT.inl"
#include "GameCore/Optional.inl"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x1fe53a0
GameCore::FixedPoint GameAttribute::Value() const {
    return m_Base.Value() + m_Base.Value().ScaleByPercentage(m_Modifier.Value(), nullptr);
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

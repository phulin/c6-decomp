#pragma once
#include "GameAttribute.hpp"
#include "FixedPointT.inl"
#include "Serialization/OStream.hpp"
#include "GameAttributeModifier.inl"
#include "GameCore/Optional.inl"
#include "Localization/String.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
inline GameAttribute::GameAttribute(bool includeSteps, FixedPointT<8> base, FixedPointT<8> modifier)
    : m_Base(includeSteps, base), m_Modifier(includeSteps, modifier) {}
inline const TrackedValue& GameAttribute::Base() const { return m_Base; }
inline const TrackedValue& GameAttribute::Modifier() const { return m_Modifier; }
inline void GameAttribute::save(::Serialization::OStream& saveTo) const {
    saveTo << GameAttributeSerializationVersion;
    saveTo << m_Base;
    saveTo << m_Modifier;
}
inline void GameAttribute::load(::Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    ::Serialization::ReadVersioned(loadFrom, m_Base, iVersion, 1, m_Base);
    ::Serialization::ReadVersioned(loadFrom, m_Modifier, iVersion, 1, m_Modifier);
}

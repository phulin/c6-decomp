#include "GameAttributeModifier.inl"
#include "GameAttribute.hpp"
#include "FixedPointT.inl"
#include "GameCore/Optional.inl"
#include "Localization/String.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameAttribute.cpp.h"

// Linux XP2 RVA 0x1fe53a0
GameCore::FixedPoint GameAttribute::Value() const {
    return m_Base.Value() + m_Base.Value().ScaleByPercentage(m_Modifier.Value(), nullptr);
}











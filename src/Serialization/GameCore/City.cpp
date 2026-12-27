#include "GameCore/City/HappinessModifiers.hpp"
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "GameCore/City/TerrainModifiers.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/City.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2890d60
IStream& operator>>(IStream& stream, GameCore::City::HappinessModifiers& value) {
    stream >> value.m_eHappinessType;
    stream >> value.m_eGreatPersonClassType;
    stream >> value.m_eYieldType;
    stream >> value.iYieldAmount;
    stream >> value.iGreatPersonAmount;
    return stream;
}

// Linux XP2 RVA 0x2890db0
OStream& operator<<(OStream& stream, const GameCore::City::TerrainModifiers& value) {
    stream << value.m_eTerrainType;
    stream << value.m_eAdjacentImprovementType;
    stream << value.m_eYieldType;
    stream << value.iYieldAmount;
    return stream;
}

// Linux XP2 RVA 0x2890e00
IStream& operator>>(IStream& stream, GameCore::City::TerrainModifiers& value) {
    stream >> value.m_eTerrainType;
    stream >> value.m_eAdjacentImprovementType;
    stream >> value.m_eYieldType;
    stream >> value.iYieldAmount;
    return stream;
}

// Linux XP2 RVA 0x2890e50
OStream& operator<<(OStream& stream, const GameCore::City::ImprovementValidTerrain& value) {
    stream << value.m_eTerrainType;
    stream << value.m_eImprovementType;
    return stream;
}

// Linux XP2 RVA 0x2890e80
IStream& operator>>(IStream& stream, GameCore::City::ImprovementValidTerrain& value) {
    stream >> value.m_eTerrainType;
    stream >> value.m_eImprovementType;
    return stream;
}

// Linux XP2 RVA 0x2890eb0
OStream& operator<<(OStream& stream, const GameCore::City::TerrainClassYieldImprovementModifiers& value) {
    stream << value.m_eImprovementType;
    stream << value.m_eYieldType;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2890ef0
IStream& operator>>(IStream& stream, GameCore::City::TerrainClassYieldImprovementModifiers& value) {
    stream >> value.m_eImprovementType;
    stream >> value.m_eYieldType;
    stream >> value.m_iAmount;
    return stream;
}

} // namespace Serialization

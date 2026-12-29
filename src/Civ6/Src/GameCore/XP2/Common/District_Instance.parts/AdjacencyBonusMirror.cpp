#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/District/AdjacencyBonusMirror.cpp.h"

namespace Serialization {

static const int CurrentVersion_District_AdjacencyBonusMirror = 15;

// Linux XP2 RVA 0x291cc10
OStream& operator<<(OStream& stream, const GameCore::District::AdjacencyBonusMirror& value) {
    stream << CurrentVersion_District_AdjacencyBonusMirror;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldToMirror), GameCore::Definitions::GetYieldDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldToGrant), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iMirrorCount;
    return stream;
}

// Linux XP2 RVA 0x291cc70
IStream& operator>>(IStream& stream, GameCore::District::AdjacencyBonusMirror& value) {
    int version;
    stream >> version;
    value.m_eYieldToMirror = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    value.m_eYieldToGrant = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    stream >> value.m_iMirrorCount;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/District/AppealYieldChange.cpp.h"

namespace Serialization {

static const int CurrentVersion_District_AppealYieldChange = 15;

// Linux XP2 RVA 0x291ccd0
OStream& operator<<(OStream& stream, const GameCore::District::AppealYieldChange& value) {
    stream << CurrentVersion_District_AppealYieldChange;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYield), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iRequiredAppeal;
    stream << value.m_iYieldChange;
    return stream;
}

// Linux XP2 RVA 0x291cd20
IStream& operator>>(IStream& stream, GameCore::District::AppealYieldChange& value) {
    int version;
    stream >> version;
    value.m_eYield = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    stream >> value.m_iRequiredAppeal;
    stream >> value.m_iYieldChange;
    return stream;
}

} // namespace Serialization

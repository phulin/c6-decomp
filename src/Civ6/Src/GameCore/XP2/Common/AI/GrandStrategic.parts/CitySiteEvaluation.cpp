#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/CitySiteEvaluation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x211e6c0
OStream& operator<<(OStream& stream, const GameCore::AI::CitySiteEvaluation& value) {
    const unsigned int version = 4;
    stream << version;
    EnumToStream(stream, value.Condition);
    stream << value.ThresholdValue;
    stream << value.Value;
    WriteIndexHashArray(stream, value.YieldValues.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.ResourceValues.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.FeatureValues.data(),
                        GameCore::Definitions::GetFeatureDefinitions());
    stream << value.ResourceClassValues;
    stream << value.TooltipString;
    return stream;
}

// Linux XP2 RVA 0x211e790
IStream& operator>>(IStream& stream, GameCore::AI::CitySiteEvaluation& value) {
    unsigned int version;
    stream >> version;
    EnumFromStream(stream, value.Condition);
    if (version <= 2) {
        bool dummy;
        stream >> dummy;
    }
    ReadVersioned(stream, value.ThresholdValue, version, 3, 0);
    stream >> value.Value;
    ReadIndexHashArray(stream, value.YieldValues.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.ResourceValues.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArrayVersioned(stream, value.FeatureValues.data(),
                                GameCore::Definitions::GetFeatureDefinitions(), version, 2, 0);
    ReadVersioned(stream, value.ResourceClassValues, version, 2, value.ResourceClassValues);
    ReadVersioned(stream, value.TooltipString, version, 4, String::Basic());
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/CityPlanner.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x211e990
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlanner& value) {
    const unsigned int version = 2;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_expansionScore;
    stream << value.m_turnsSinceCityFounding;
    return stream;
}

// Linux XP2 RVA 0x211e9f0
IStream& operator>>(IStream& stream, GameCore::AI::CityPlanner& value) {
    unsigned int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player));
    value.Initialize(value.m_player);
    stream >> value.m_expansionScore;
    stream >> value.m_turnsSinceCityFounding;
    if (version <= 1) {
        Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1, 0>> sites;
        stream >> sites;
    }
    return stream;
}

} // namespace Serialization

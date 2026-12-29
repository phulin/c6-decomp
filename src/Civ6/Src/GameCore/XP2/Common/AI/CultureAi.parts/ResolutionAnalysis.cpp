#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/ResolutionAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028950
OStream& operator<<(OStream& stream, const GameCore::AI::ResolutionAnalysis& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_resolution),
                     GameCore::Definitions::GetResolutionDefinitions());
    stream << value.m_value;
    stream << value.m_optionOneValue;
    stream << value.m_optionTwoValue;
    stream << value.m_bestOption;
    return stream;
}

// Linux XP2 RVA 0x20289e0
IStream& operator>>(IStream& stream, GameCore::AI::ResolutionAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_resolution = static_cast<GameCore::ResolutionTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetResolutionDefinitions()));
    stream >> value.m_value;
    ReadVersioned(stream, value.m_optionOneValue, version, 2, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_optionTwoValue, version, 2, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_bestOption, version, 2, 0);
    value.Initialize(value.m_resolution, value.m_player);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/RockBandAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028be0
IStream& operator>>(IStream& stream, GameCore::AI::RockBandAnalysis& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_player;
    stream >> value.m_baseValue;
    stream >> value.m_location;
    value.m_district = static_cast<GameCore::DistrictTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    value.m_improvement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    stream >> value.m_nationalPark;
    return stream;
}

// Linux XP2 RVA 0x2028b50
OStream& operator<<(OStream& stream, const GameCore::AI::RockBandAnalysis& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_player;
    stream << value.m_baseValue;
    stream << value.m_location;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_district),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_improvement),
                     GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_nationalPark;
    return stream;
}

} // namespace Serialization

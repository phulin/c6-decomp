#include "FixedPointT.inl"
#include "GameCore/InvalidID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/GovernorAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2115780
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorAnalysis& value) {
    const int version = 4;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : static_cast<GameCore::PlayerTypes>(-1));
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_governor),
                     GameCore::Definitions::GetGovernorDefinitions());
    stream << value.m_cityIds;
    stream << value.m_values;
    return stream;
}

// Linux XP2 RVA 0x2115810
IStream& operator>>(IStream& stream, GameCore::AI::GovernorAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    ReadVersioned(stream, player, version, 2, GameCore::PlayerTypes(-1));
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    if (version <= 2) {
        unsigned int cityId;
        ReadVersioned(stream, cityId, version, 2, GameCore::INVALID_ID);
    }
    value.m_governor = static_cast<GameCore::GovernorTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernorDefinitions(), version, 2, -1));
    if (version <= 2) {
        GameCore::FixedPoint score;
        ReadVersioned(stream, score, version, 2, GameCore::FixedPoint(0));
    }
    if (version <= 3) {
        Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0>> cityIds;
        ReadVersioned(stream, cityIds, version, 3, cityIds);
    }
    ReadVersioned(stream, value.m_cityIds, version, 4, value.m_cityIds);
    ReadVersioned(stream, value.m_values, version, 3, value.m_values);
    return stream;
}

} // namespace Serialization

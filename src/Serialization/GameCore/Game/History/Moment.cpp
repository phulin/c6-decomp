#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/History/Moment.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_History_Moment = 8;

// Linux XP2 RVA 0x29df6f0
OStream& operator<<(OStream& stream, const GameCore::Game::History::Moment& value) {
    stream << CurrentVersion_Game_History_Moment;
    EnumToStream(stream, value.m_eTypeHash);
    stream << value.m_iTurn;
    stream << value.m_kActionPlot;
    stream << value.m_eActingPlayerID;
    stream << value.m_iID;
    stream << value.m_bHasEverBeenCommemorated;
    stream << value.m_eGameEra;
    stream << value.m_vExtraData;
    stream << value.m_kCityName;
    stream << value.m_kUnitCitizenName;
    stream << value.m_kOtherCityName;
    stream << value.m_iEraScore;
    return stream;
}

// Linux XP2 RVA 0x29df7b0
IStream& operator>>(IStream& stream, GameCore::Game::History::Moment& value) {
    int iVersion;
    stream >> iVersion;
    GameCore::EraTypes eOldActingPlayerEra = static_cast<GameCore::EraTypes>(-1);
    GameCore::PlayerTypes eOldTargetPlayer = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::EraTypes eOldTargetPlayerEra = static_cast<GameCore::EraTypes>(-1);
    EnumFromStream(stream, value.m_eTypeHash);
    stream >> value.m_iTurn;
    stream >> value.m_kActionPlot;
    stream >> value.m_eActingPlayerID;

    if (iVersion <= 3) {
        stream >> eOldActingPlayerEra;
        stream >> eOldTargetPlayer;
        stream >> eOldTargetPlayerEra;
    }

    ReadVersioned(stream, value.m_iID, iVersion, 2, -1);
    ReadVersioned(stream, value.m_bHasEverBeenCommemorated, iVersion, 5, false);
    ReadVersioned(stream, value.m_eGameEra, iVersion, 3,
                  static_cast<GameCore::EraTypes>(-1));
    ReadVersioned(stream, value.m_vExtraData, iVersion, 4, value.m_vExtraData);
    ReadVersioned(stream, value.m_kCityName, iVersion, 6, value.m_kCityName);
    ReadVersioned(stream, value.m_kUnitCitizenName, iVersion, 6,
                  value.m_kUnitCitizenName);
    ReadVersioned(stream, value.m_kOtherCityName, iVersion, 7,
                  value.m_kOtherCityName);
    ReadVersioned(stream, value.m_iEraScore, iVersion, 8, 0);

    if (eOldActingPlayerEra != static_cast<GameCore::EraTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                           static_cast<int>(eOldActingPlayerEra));
    if (eOldTargetPlayer != static_cast<GameCore::PlayerTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                           static_cast<int>(eOldTargetPlayer));
    if (eOldTargetPlayerEra != static_cast<GameCore::EraTypes>(-1))
        value.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER_ERA,
                           static_cast<int>(eOldTargetPlayerEra));

    if (iVersion <= 7) {
        const GameCore::Definition::Moment* const pkMomentInfo =
            GameCore::Definitions::GetMomentDefinitions().Find(
                static_cast<unsigned int>(value.m_eTypeHash));
        if (pkMomentInfo && pkMomentInfo->GetEraScore().IsValid())
            value.m_iEraScore = pkMomentInfo->GetEraScore().Get();
    }
    return stream;
}

} // namespace Serialization

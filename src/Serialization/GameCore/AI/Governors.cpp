#include "FAutoVariableCopy.inl"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Governors.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2115ba0
OStream& operator<<(OStream& stream, const GameCore::AI::Governors& value) {
    const int version = 3;
    stream << version;
    stream << (value.m_player.IsNULL() ? GameCore::PlayerTypes(-1) : value.m_player->GetID());
    stream << value.m_doneOffTurn;
    stream << value.m_governorAnalyzers;
    stream << value.m_governorPromotionAnalyzers;
    return stream;
}

// Linux XP2 RVA 0x2115c40
IStream& operator>>(IStream& stream, GameCore::AI::Governors& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = GameCore::PlayerTypes(-1);
    stream >> player;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    value.InitArchive();
    value.InitializeLists();
    ReadVersioned(stream, value.m_doneOffTurn, version, 3, false);
    stream >> value.m_governorAnalyzers;
    value.m_governorPromotionAnalyzers.edit().Reset();
    ReadVersioned(stream, value.m_governorPromotionAnalyzers, version, 2,
                  value.m_governorPromotionAnalyzers);
    return stream;
}

} // namespace Serialization

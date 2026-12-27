#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/GovernorPromotionAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21159c0
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorPromotionAnalysis& value) {
    const int version = 2;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : static_cast<GameCore::PlayerTypes>(-1));
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_promotion),
                     GameCore::Definitions::GetGovernorPromotionDefinitions());
    stream << value.m_forGovernors;
    stream << value.m_value;
    return stream;
}

// Linux XP2 RVA 0x2115a50
IStream& operator>>(IStream& stream, GameCore::AI::GovernorPromotionAnalysis& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    }
    const auto promotion = static_cast<GameCore::GovernorPromotionTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetGovernorPromotionDefinitions()));
    value.m_promotion = promotion;
    ReadVersioned(stream, value.m_forGovernors, version, 2, value.m_forGovernors);
    if (version <= 1) {
        GameCore::GovernorTypes governor;
        stream >> governor;
        const auto& definitions = GameCore::Definitions::GetGovernorDefinitions();
        const auto& governors = GameCore::Player::Governors::Get(player);
        for (const auto* definition : definitions) {
            if (governors.CanEverEarnPromotion(
                    static_cast<GameCore::GovernorTypes>(definition->GetCollectionIndex()), promotion)) {
                value.m_forGovernors.push_back(
                    static_cast<GameCore::GovernorTypes>(definition->GetCollectionIndex()));
            }
        }
    }
    stream >> value.m_value;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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

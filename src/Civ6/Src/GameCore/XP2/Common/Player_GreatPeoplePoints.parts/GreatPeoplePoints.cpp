#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Player/GreatPeoplePoints.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_GreatPeoplePoints = 13;

// Linux XP2 RVA 0x2b10b30
OStream& operator<<(OStream& stream, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    stream << CurrentVersion_Player_GreatPeoplePoints;
    stream << value.m_eYield;
    stream << value.m_eGreatPersonClass;
    stream << value.m_eResource;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10b90
IStream& operator>>(IStream& stream, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_eResource;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b10bf0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPersonEarnedBoost& value) {
    stream << CurrentVersion_Player_GreatPeoplePoints;
    stream << value.m_eGreatPersonClass;
    stream << value.m_bTechBoost;
    stream << value.m_bOtherPlayers;
    return stream;
}

// Linux XP2 RVA 0x2b10cb0
OStream& operator<<(OStream& stream, const GameCore::Player::GreatPeoplePoints& value) {
    stream << CurrentVersion_Player_GreatPeoplePoints;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : GameCore::PlayerTypes::NO_PLAYER;
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    WriteIndexHashArray(stream, value.m_axPointsTotal.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axPointsEarnedThisTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axBonusPointsPerTurn.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_iFreeGreatPersonPoints;
    stream << value.m_iPointsRefundPercent;
    stream << value.m_bNoPatronageFaith;
    stream << value.m_bNoPatronageGold;
    WriteIndexHashArray(stream, value.m_aiPatronageDiscountPercent.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_aiBonusPointsPerTurnPercent.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldModifierPerEarnedGreatPerson.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_aYieldChangePerEarnedGreatPersonClass;
    stream << value.m_aGreatPersonBoostList;
    stream << value.m_aGreatPersonClassNoPoints;
    return stream;
}

// Linux XP2 RVA 0x2b10e80
IStream& operator>>(IStream& stream, GameCore::Player::GreatPeoplePoints& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream<GameCore::PlayerTypes>(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));

    if (version <= 2) {
        eastl::vector<int> oldPoints;
        oldPoints.resize(GameCore::Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
        ReadIndexHashArray(stream, oldPoints.begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
        if (oldPoints.size() == value.m_axPointsTotal.get().size()) {
            for (int i = 0; i < static_cast<int>(oldPoints.size()); ++i) {
                value.m_axPointsTotal.edit()[i] = oldPoints[i];
            }
        }
    } else {
        ReadIndexHashArray(stream, value.m_axPointsTotal.edit().begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
    }

    ReadIndexHashArrayVersioned(stream, value.m_axPointsEarnedThisTurn.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 8, FixedPointT<8>(0));
    ReadIndexHashArray(stream, value.m_axBonusPointsPerTurn.edit().begin(),
                       GameCore::Definitions::GetGreatPersonClassDefinitions());
    ReadVersioned(stream, value.m_iFreeGreatPersonPoints.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iPointsRefundPercent.edit(), version, 4, 0);
    ReadVersioned(stream, value.m_bNoPatronageFaith, version, 9, false);
    ReadVersioned(stream, value.m_bNoPatronageGold, version, 9, false);
    ReadIndexHashArrayVersioned(stream, value.m_aiPatronageDiscountPercent.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBonusPointsPerTurnPercent.edit().begin(),
                                GameCore::Definitions::GetGreatPersonClassDefinitions(),
                                version, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldModifierPerEarnedGreatPerson.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadVersioned(stream, value.m_aYieldChangePerEarnedGreatPersonClass.edit(), version, 13,
                  value.m_aYieldChangePerEarnedGreatPersonClass.edit());
    if (version >= 10) stream >> value.m_aGreatPersonBoostList;
    ReadVersioned(stream, value.m_aGreatPersonClassNoPoints.edit(), version, 12,
                  value.m_aGreatPersonClassNoPoints);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include "au/Serialization/GameCore/Game/DiplomaticRelations.cpp.h"

// Linux XP2 RVA 0x2986e10
// Linux XP2 RVA 0x2986fe0
// Linux XP2 RVA 0x29871b0
template<class T>
void RemapSymmetricDeal(const T& from, uint fromSize, T& to, uint) {
    const auto& players = GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs();
    const uint toCount = to.size();
    const uint fromCount = from.size();
    for (uint i = 0; i < fromSize / 2; ++i) {
        for (uint j = i + 1; j < fromSize; ++j) {
            const int a = int(players[i]);
            const int b = int(players[j]);
            const auto& relationship = from[fromCount - ((j * (j + 1)) >> 1) + i];
            const int high = a < b ? b : a;
            const int low = a < b ? a : b;
            to[toCount - ((high * (high + 1)) >> 1) + low] = relationship;
        }
    }
}

namespace Serialization {

static const int CurrentVersion_Game_DiplomaticRelations = 16;

// Linux XP2 RVA 0x29807b0
OStream& operator<<(OStream& stream, const GameCore::Game::DiplomaticRelations& value) {
    stream << CurrentVersion_Game_DiplomaticRelations;
    stream << value.m_maxNumPlayers;
    stream << value.m_hasMet;
    stream << value.m_hasDeclaredFriendship;
    stream << value.m_isPermanentlyAllied;
    stream << value.m_isInDefensivePact;
    stream << value.m_researchAgreementTech;
    stream << value.m_atWar;
    stream << value.m_warInitiator;
    stream << value.m_jointWarTarget;
    stream << value.m_alliesShareVis;
    stream << value.m_TypeofAlliance;
    stream << value.m_SharesSuzerain;
    stream << value.m_AmountOfAlliance;
    stream << value.m_numGrievances;
    stream << value.m_grievanceHolder;
    stream << value.m_TensionScore;
    stream << value.m_GrievanceLog;
    return stream;
}

// Linux XP2 RVA 0x29808e0
IStream& operator>>(IStream& stream, GameCore::Game::DiplomaticRelations& value) {
    value.Reset();
    int version;
    stream >> version;

    using BoolRelationships = ::Types::Vector<
        GameCore::Game::DiplomaticRelationship<bool>,
        ::Types::LinearAlloc::Default<1, 0> >;
    using WarRelationships = ::Types::Vector<
        GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>,
        ::Types::LinearAlloc::Default<1, 0> >;
    using PlayerRelationships = ::Types::Vector<
        GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>,
        ::Types::LinearAlloc::Default<1, 0> >;

    if (version == 1) {
        int maxNumPlayers;
        stream >> maxNumPlayers;

        BoolRelationships hasMet;
        stream >> hasMet;
        RemapSymmetricDeal(hasMet, maxNumPlayers, value.m_hasMet.edit(), 0x40);

        BoolRelationships hasDeclaredFriendship;
        stream >> hasDeclaredFriendship;
        RemapSymmetricDeal(hasDeclaredFriendship, maxNumPlayers,
                           value.m_hasDeclaredFriendship.edit(), 0x40);

        BoolRelationships fakeLoader;
        BoolRelationships isAllied;
        stream >> isAllied;
        RemapSymmetricDeal(isAllied, maxNumPlayers, fakeLoader, 0x40);

        WarRelationships atWar;
        stream >> atWar;
        RemapSymmetricDeal(atWar, maxNumPlayers, value.m_atWar.edit(), 0x40);

        PlayerRelationships warInitiator;
        stream >> warInitiator;
        RemapSymmetricDeal(warInitiator, maxNumPlayers, value.m_warInitiator.edit(), 0x40);
        return stream;
    }

    stream >> value.m_maxNumPlayers;
    stream >> value.m_hasMet;
    stream >> value.m_hasDeclaredFriendship;
    if (version <= 8) {
        ::Types::Vector<GameCore::Game::DiplomaticRelationship<bool>,
                        ::Types::LinearAlloc::Default<1, 0> > fakeLoader;
        stream >> fakeLoader;
    }
    ReadVersioned(stream, value.m_isPermanentlyAllied, version, 7,
                  value.m_isPermanentlyAllied);
    ReadVersioned(stream, value.m_isInDefensivePact, version, 3,
                  value.m_isInDefensivePact);
    ReadVersioned(stream, value.m_researchAgreementTech, version, 4,
                  value.m_researchAgreementTech);
    stream >> value.m_atWar;
    stream >> value.m_warInitiator;

    if (version == 5) {
        int symmetricDealCount =
            (value.m_maxNumPlayers.get() - 1) * value.m_maxNumPlayers.get() >> 1;
        GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> noPlayer;
        noPlayer.Value = GameCore::PlayerTypes::NO_PLAYER;
        noPlayer.GameTurn = -1;
        value.m_jointWarTarget.edit().assign(symmetricDealCount, noPlayer);

        PlayerRelationships aJointWarPartnerArray;
        stream >> aJointWarPartnerArray;

        int COUNT = (value.m_maxNumPlayers.get() - 1) * value.m_maxNumPlayers.get() >> 1;
        auto MakeIndex = [COUNT](int i, int j) {
            int larger = (i > j) ? i : j;
            int smaller = (i > j) ? j : i;
            return smaller - (larger * (larger + 1) >> 1) + COUNT;
        };
        for (int i = 0; i < value.m_maxNumPlayers.get(); ++i) {
            for (int j = i + 1; j < value.m_maxNumPlayers.get(); ++j) {
                int oldIndex = MakeIndex(i, j);
                GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> oldPartner =
                    aJointWarPartnerArray[oldIndex];
                if (oldPartner.Value != GameCore::PlayerTypes::NO_PLAYER) {
                    if (value.GetWarType(static_cast<GameCore::PlayerTypes>(i), oldPartner.Value) ==
                        GameCore::WarTypes::JOINT_WAR) {
                        value.SetJointWarTarget(static_cast<GameCore::PlayerTypes>(j), oldPartner.Value,
                                                static_cast<GameCore::PlayerTypes>(i));
                    } else {
                        value.SetJointWarTarget(static_cast<GameCore::PlayerTypes>(i), oldPartner.Value,
                                                static_cast<GameCore::PlayerTypes>(j));
                    }
                }
            }
        }
    } else if (version >= 6) {
        stream >> value.m_jointWarTarget;
    }

    ReadVersioned(stream, value.m_alliesShareVis, version, 12, value.m_alliesShareVis);
    ReadVersioned(stream, value.m_TypeofAlliance, version, 8, value.m_TypeofAlliance);
    ReadVersioned(stream, value.m_SharesSuzerain, version, 10, value.m_SharesSuzerain);
    ReadVersioned(stream, value.m_AmountOfAlliance, version, 11, value.m_AmountOfAlliance);
    ReadVersioned(stream, value.m_numGrievances, version, 13, value.m_numGrievances);
    ReadVersioned(stream, value.m_grievanceHolder, version, 14, value.m_grievanceHolder);
    ReadVersioned(stream, value.m_TensionScore, version, 13, value.m_TensionScore);
    ReadVersioned(stream, value.m_GrievanceLog, version, 15, value.m_GrievanceLog);
    return stream;
}

} // namespace Serialization

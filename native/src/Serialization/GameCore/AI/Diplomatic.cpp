#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticPreference.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "String/BasicT.inl"
#include "Types/VectorSize.inl"

namespace Serialization {

// Linux XP2 RVA 0x205b820
OStream& operator<<(OStream& stream, const GameCore::AI::Diplomatic& value) {
    const unsigned int version = 18;
    stream << version;
    stream << value.m_pPlayer->GetID();
    stream << value.m_minForceToNotice;
    stream << value.m_minTroublingForce;
    stream << value.m_diplomaticScores;
    stream << value.m_baseDiploScores;
    stream << value.m_visibleScores;
    stream << value.m_diplomaticStates;
    stream << value.m_diploActionEvaluator;
    stream << value.m_numMajorsMet;
    stream << value.m_playerThreats;
    stream << value.m_playerMajorThreats;
    stream << value.m_playerTrusts;
    stream << value.m_managedContracts;
    stream << value.m_bestPotentialFriend;
    stream << value.m_partnerActionPreference.get().size();
    for (unsigned int i = 0; i < value.m_partnerActionPreference.get().size(); ++i) {
        stream << value.m_partnerActionPreference.get()[i];
    }
    stream << value.m_partnerActionWorth.get().size();
    for (unsigned int i = 0; i < value.m_partnerActionWorth.get().size(); ++i) {
        stream << value.m_partnerActionWorth.get()[i];
    }
    stream << value.m_closedPartnerAction.get().size();
    for (unsigned int i = 0; i < value.m_closedPartnerAction.get().size(); ++i) {
        stream << value.m_closedPartnerAction.get()[i];
    }
    stream << value.m_requestedItems;
    stream << value.m_excludedItems;
    stream << value.m_favorTradedThisTurn;
    stream << value.m_doneOffTurn;
    return stream;
}

// Linux XP2 RVA 0x205ba90
IStream& operator>>(IStream& stream, GameCore::AI::Diplomatic& value) {
    unsigned int version;
    stream >> version;
    int owner;
    stream >> owner;
    value.m_pPlayer = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    value.InitializeLists(value.m_pPlayer);
    stream >> value.m_minForceToNotice;
    stream >> value.m_minTroublingForce;
    stream >> value.m_diplomaticScores;
    stream >> value.m_baseDiploScores;
    stream >> value.m_visibleScores;
    stream >> value.m_diplomaticStates;
    if (version <= 4) {
        Types::Vector<int, Types::LinearAlloc::Default<1, 0>> dummyVar(
            GameCore::Definitions::GetDiplomaticStateTransitionDefinitions().GetCount());
        ReadVersioned(stream, dummyVar, version, 2,
                      decltype(dummyVar)(GameCore::Definitions::GetDiplomaticStateTransitionDefinitions().GetCount(), 0));
    }
    stream >> value.m_diploActionEvaluator;
    ReadVersioned(stream, value.m_numMajorsMet, version, 12, 1);
    ReadVersioned(stream, value.m_playerThreats, version, 9, value.m_playerThreats);
    value.m_playerThreats.edit().resize(64, GameCore::FixedPoint(0));
    value.m_playerMajorThreats.edit().resize(64, false);
    ReadVersioned(stream, value.m_playerMajorThreats, version, 13, value.m_playerMajorThreats);
    ReadVersioned(stream, value.m_playerTrusts, version, 10, value.m_playerTrusts);
    value.m_playerTrusts.edit().resize(64, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_managedContracts.edit(), version, 3, value.m_managedContracts.edit());
    stream >> value.m_bestPotentialFriend;
    unsigned int partnerActionSize = 64;
    ReadVersioned(stream, partnerActionSize, version, 7, partnerActionSize);
    value.m_partnerActionPreference.edit().resize(partnerActionSize);
    for (unsigned int i = 0; i < partnerActionSize; ++i) {
        value.m_partnerActionPreference.edit()[i].Reset(0);
        ReadVersioned(stream, value.m_partnerActionPreference.edit()[i], version, 15,
                      value.m_partnerActionPreference.edit()[i]);
        if (version <= 13) {
            using GameCore::AI::DiplomaticPreference;
            Types::Vector<DiplomaticPreference, Types::LinearAlloc::Default<1, 0>> tempVector(
                GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
            ReadIndexHashArrayVersioned(stream, tempVector.data(),
                                        GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 7,
                                        DiplomaticPreference::NEUTRAL);
            value.m_partnerActionPreference.edit()[i].Reset(0);
            for (unsigned int j = 0; j < GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount(); ++j) {
                int preference;
                if (tempVector[j] == DiplomaticPreference::FAVORED) {
                    preference = 1;
                } else if (tempVector[j] == DiplomaticPreference::DISFAVORED) {
                    preference = -1;
                } else {
                    continue;
                }
                value.m_partnerActionPreference.edit()[i][j] = preference;
            }
        }
        if (version == 14) {
            Types::Vector<int, Types::LinearAlloc::Default<1, 0>> tempVector(
                GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
            ReadVersioned(stream, tempVector, version, 14, tempVector);
            const unsigned int numActions = GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount();
            for (unsigned int j = 0; j < tempVector.size(); ++j) {
                if (j < numActions) {
                    value.m_partnerActionPreference.edit()[i][j] = tempVector[j];
                }
            }
        }
    }
    partnerActionSize = 64;
    ReadVersioned(stream, partnerActionSize, version, 16, partnerActionSize);
    value.m_partnerActionWorth.edit().resize(partnerActionSize);
    for (unsigned int i = 0; i < partnerActionSize; ++i) {
        value.m_partnerActionWorth.edit()[i].Reset(GameCore::FixedPoint(0));
        ReadVersioned(stream, value.m_partnerActionWorth.edit()[i], version, 16, value.m_partnerActionWorth.edit()[i]);
    }
    partnerActionSize = 64;
    ReadVersioned(stream, partnerActionSize, version, 18, partnerActionSize);
    value.m_closedPartnerAction.edit().resize(partnerActionSize);
    for (unsigned int i = 0; i < partnerActionSize; ++i) {
        value.m_closedPartnerAction.edit()[i].Reset(false);
        ReadVersioned(stream, value.m_closedPartnerAction.edit()[i], version, 18, value.m_closedPartnerAction.edit()[i]);
    }
    if (version < 6) {
        Types::Vector<String::Basic, Types::LinearAlloc::Default<1, 0>> unusedMessages;
        unusedMessages.resize(64);
        ReadVersioned(stream, unusedMessages, version, 4, decltype(unusedMessages)(64));
    }
    ReadVersioned(stream, value.m_requestedItems, version, 11, value.m_requestedItems);
    ReadVersioned(stream, value.m_excludedItems, version, 18, value.m_excludedItems);
    ReadVersioned(stream, value.m_favorTradedThisTurn, version, 17, 0);
    ReadVersioned(stream, value.m_doneOffTurn, version, 8, false);
    for (auto& state : value.m_diplomaticStates.edit()) {
        state.InitializeSignals(&value);
    }
    value.InitArchive();
    return stream;
}

} // namespace Serialization

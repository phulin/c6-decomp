#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "au/Serialization/GameCore/AI/Diplomatic.cpp.h"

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
                if (tempVector[j] == DiplomaticPreference::FAVORED)
                    value.m_partnerActionPreference.edit()[i][j] = 1;
                else if (tempVector[j] == DiplomaticPreference::DISFAVORED)
                    value.m_partnerActionPreference.edit()[i][j] = -1;
            }
        } else if (version == 14) {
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

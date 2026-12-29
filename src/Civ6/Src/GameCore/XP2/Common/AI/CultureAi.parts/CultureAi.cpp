#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/CultureAi.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028c60
OStream& operator<<(OStream& stream, const GameCore::AI::CultureAi& value) {
    const unsigned int version = 15;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_managedContracts;
    stream << value.m_boostManager;
    stream << value.m_doneOffTurn;
    WriteIndexHashArray(stream, value.m_congressPseudoYieldPreferences.get().data(),
                        GameCore::Definitions::GetPseudoYieldDefinitions());
    WriteIndexHashArray(stream, value.m_pseudoYieldPreferences.get().data(),
                        GameCore::Definitions::GetPseudoYieldDefinitions());
    WriteIndexHashArray(stream, value.m_bestSlotPolicyValues.get().data(),
                        GameCore::Definitions::GetGovernmentSlotDefinitions());
    WriteIndexHashArray(stream, value.m_civicAnalyzers.get().data(),
                        GameCore::Definitions::GetCivicDefinitions());
    WriteIndexHashArray(stream, value.m_policyAnalyzers.get().data(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, value.m_resolutionAnalyzers.get().data(),
                        GameCore::Definitions::GetResolutionDefinitions());
    WriteIndexHashArray(stream, value.m_govtValues.get().data(),
                        GameCore::Definitions::GetGovernmentDefinitions());
    stream << value.m_rockbandAnalyzers;
    stream << value.m_greatWorkManager;
    stream << value.m_nationalParkSpots;
    stream << value.m_numNaturalists;
    stream << value.m_mustChangePolicies;
    return stream;
}

// Linux XP2 RVA 0x2028e20
IStream& operator>>(IStream& stream, GameCore::AI::CultureAi& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    stream >> value.m_managedContracts;
    stream >> value.m_boostManager;
    ReadVersioned(stream, value.m_doneOffTurn, version, 4, false);
    value.InitArchive();
    value.InitializeLists();
    ReadIndexHashArrayVersioned(stream, value.m_congressPseudoYieldPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 15,
                                GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_pseudoYieldPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 3,
                                GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_bestSlotPolicyValues.edit().data(),
                                GameCore::Definitions::GetGovernmentSlotDefinitions(), version, 9,
                                GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_civicAnalyzers.edit().data(),
                                GameCore::Definitions::GetCivicDefinitions(), version, 2,
                                GameCore::AI::CivicAnalysis());
    if (version >= 5) {
        ReadIndexHashArrayVersioned(stream, value.m_policyAnalyzers.edit().data(),
                                    GameCore::Definitions::GetPolicyDefinitions(), version, 5,
                                    GameCore::AI::PolicyAnalysis());
    }
    if (version < 10) {
        Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1, 0>> temp;
        ReadVersioned(stream, temp, version, 6, temp);
    }
    if (version >= 13) {
        ReadIndexHashArrayVersioned(stream, value.m_resolutionAnalyzers.edit().data(),
                                    GameCore::Definitions::GetResolutionDefinitions(), version, 13,
                                    GameCore::AI::ResolutionAnalysis());
    }
    ReadIndexHashArrayVersioned(stream, value.m_govtValues.edit().data(),
                                GameCore::Definitions::GetGovernmentDefinitions(), version, 12,
                                GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_rockbandAnalyzers, version, 14, value.m_rockbandAnalyzers);
    value.m_greatWorkManager.edit().Initialize(value.m_player.edit());
    ReadVersioned(stream, value.m_greatWorkManager, version, 11, value.m_greatWorkManager);
    ReadVersioned(stream, value.m_nationalParkSpots, version, 7, value.m_nationalParkSpots);
    ReadVersioned(stream, value.m_numNaturalists, version, 7, value.m_numNaturalists);
    ReadVersioned(stream, value.m_mustChangePolicies, version, 8, false);
    value.m_threadedCivicAnalyzer.ResetTurn();
    value.m_threadedPolicyAnalyzer.ResetTurn();
    value.m_threadedResolutionAnalyzer.ResetTurn();
    value.m_threadedRockbandAnalyzer.ResetTurn();
    return stream;
}

} // namespace Serialization

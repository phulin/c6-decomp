#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/Religious.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2171a40
OStream& operator<<(OStream& stream, const GameCore::AI::Religious& value) {
    const int version = 6;
    stream << version;
    stream << value.m_isInitialized;
    if (value.m_isInitialized.get()) {
        stream << value.m_player->GetID();
        WriteIndexToHash(stream, static_cast<unsigned int>(value.m_favoredReligion.get()),
                         GameCore::Definitions::GetReligionDefinitions());
        stream << value.m_isReligionComplete;
        WriteIndexHashArray(stream, value.m_beliefAnalyzers.get().data(),
                            GameCore::Definitions::GetBeliefDefinitions());
        stream << value.m_managedContracts;
        stream << value.m_religiousUnitContract;
        stream << value.m_onlyConvertOwnCities;
        stream << value.m_conversionInfo;
        WriteIndexHashArray(stream, value.m_yieldPriorityBoost.get().data(),
                            GameCore::Definitions::GetYieldDefinitions());
    }
    return stream;
}

// Linux XP2 RVA 0x2171b50
IStream& operator>>(IStream& stream, GameCore::AI::Religious& value) {
    int version;
    stream >> version;
    stream >> value.m_isInitialized;
    if (value.m_isInitialized.get()) {
        unsigned int playerId;
        stream >> playerId;
        value.m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(playerId));
        value.Initialize(value.m_player);
        value.m_favoredReligion = static_cast<GameCore::ReligionTypes>(
            ReadHashToIndex(stream, GameCore::Definitions::GetReligionDefinitions()));
        stream >> value.m_isReligionComplete;
        ReadIndexHashArrayVersioned(stream, value.m_beliefAnalyzers.edit().data(),
                                    GameCore::Definitions::GetBeliefDefinitions(), version, 3,
                                    GameCore::AI::BeliefAnalysis());
        if (version <= 2) {
            stream >> value.m_beliefAnalyzers;
        }
        value.InitializeBeliefAnalyzers();
        stream >> value.m_managedContracts;
        ReadVersioned(stream, value.m_religiousUnitContract, version, 4, value.m_religiousUnitContract);
        ReadVersioned(stream, value.m_onlyConvertOwnCities, version, 2, false);
        ReadVersioned(stream, value.m_conversionInfo, version, 5, value.m_conversionInfo);
        ReadIndexHashArrayVersioned(stream, value.m_yieldPriorityBoost.edit().data(),
                                    GameCore::Definitions::GetYieldDefinitions(), version, 6, GameCore::FixedPoint(0));
    }
    return stream;
}

} // namespace Serialization

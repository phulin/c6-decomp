#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/ElementArray.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/Military.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21453f0
OStream& operator<<(OStream& stream, const GameCore::AI::Military& value) {
    const unsigned int version = 14;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_regionalCombatStrength;
    stream << value.m_regionalEnemyStrength;
    stream << value.m_regionalOtherStrength;
    stream << value.m_onWarFooting;
    stream << value.m_turnsCitiesTaken;
    stream << value.m_desiredNumExplorers;
    stream << value.m_desiredNumNavalExplorers;
    stream << value.m_currentExplorers;
    stream << value.m_currentNavalExplorers;
    stream << value.m_allowUnitConstruction;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_mostDesiredTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    stream << value.m_prepareForWarWith;
    stream << value.m_playerRivals;
    if (value.m_allowedOperationTypes.get().size()) {
        WriteIndexHashArray(stream, value.m_allowedOperationTypes.get().data(),
                            GameCore::Definitions::GetAiOperationTypeDefinitions());
        WriteIndexHashArray(stream, value.m_perWarOperationTypes.get().data(),
                            GameCore::Definitions::GetAiOperationTypeDefinitions());
        WriteIndexHashArray(stream, value.m_currentOperationTypes.get().data(),
                            GameCore::Definitions::GetAiOperationTypeDefinitions());
    }
    stream << value.m_activeOperations;
    WriteArray(stream, value.m_regionalMilitaryStrength.get().data(), 64);
    WriteIndexHashArray(stream, value.m_modifiedUnitPreferences.get().data(),
                        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    WriteIndexHashArray(stream, value.m_pseudoYieldPreferences.get().data(),
                        GameCore::Definitions::GetPseudoYieldDefinitions());
    stream << value.m_civDefense;
    stream << value.m_levyMilitaryCost;
    stream << value.m_levyMilitaryValue;
    return stream;
}

// Linux XP2 RVA 0x2145620
IStream& operator>>(IStream& stream, GameCore::AI::Military& value) {
    unsigned int version;
    stream >> version;
    int owner;
    stream >> owner;
    value.m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    value.InitializeLists(value.m_player);
    stream >> value.m_regionalCombatStrength;
    stream >> value.m_regionalEnemyStrength;
    stream >> value.m_regionalOtherStrength;
    ReadVersioned(stream, value.m_onWarFooting, version, 13, false);
    ReadVersioned(stream, value.m_turnsCitiesTaken, version, 13, value.m_turnsCitiesTaken);
    stream >> value.m_desiredNumExplorers;
    ReadVersioned(stream, value.m_desiredNumNavalExplorers, version, 6, 1);
    stream >> value.m_currentExplorers;
    stream >> value.m_currentNavalExplorers;
    ReadVersioned(stream, value.m_allowUnitConstruction, version, 7, true);
    value.m_mostDesiredTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    stream >> value.m_prepareForWarWith;
    ReadVersioned(stream, value.m_playerRivals, version, 11, value.m_playerRivals);
    if (value.m_allowedOperationTypes.get().size()) {
        Types::Vector<int, Types::LinearAlloc::Default<1, 0>> dummyOpVector;
        dummyOpVector.assign(GameCore::Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
        ReadIndexHashArray(stream, dummyOpVector.data(), GameCore::Definitions::GetAiOperationTypeDefinitions());
        ReadIndexHashArrayVersioned(stream, dummyOpVector.data(),
                                    GameCore::Definitions::GetAiOperationTypeDefinitions(), version, 8, 0);
        ReadIndexHashArray(stream, value.m_currentOperationTypes.edit().data(),
                           GameCore::Definitions::GetAiOperationTypeDefinitions());
    }
    if (version < 5) {
        GameCore::AI::Operation::Operation dummyVector[5];
        if (version < 3) {
            ReadArray(stream, dummyVector, 5);
        } else {
            int count;
            stream >> count;
            for (int i = 0; i < count; ++i) {
                stream >> dummyVector[i];
            }
        }
    }
    ReadVersioned(stream, value.m_activeOperations, version, 5, value.m_activeOperations);
    value.m_regionalMilitaryStrength.edit().assign(64, 0);
    ReadArray(stream, value.m_regionalMilitaryStrength.edit().data(), 64);
    ReadIndexHashArrayVersioned(stream, value.m_modifiedUnitPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 2, GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_pseudoYieldPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 4, GameCore::FixedPoint(0));
    if (version >= 10 && version < 12) {
        GameCore::IndexList<GameCore::FixedPoint,
                            GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>,
                            &GameCore::Definitions::GetAiScoutUseDefinitions, void> dummyList;
        stream >> dummyList;
    }
    if (version < 9) {
        GameCore::AI::Operation::Operation dummyOp;
        stream >> dummyOp;
    }
    stream >> value.m_civDefense;
    ReadVersioned(stream, value.m_levyMilitaryCost, version, 14, value.m_levyMilitaryCost);
    ReadVersioned(stream, value.m_levyMilitaryValue, version, 14, value.m_levyMilitaryValue);
    value.InitArchive();
    return stream;
}

} // namespace Serialization

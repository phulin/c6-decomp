#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
namespace GameCore::Definition {
inline void Improvement_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Improvement_XP2::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
}
namespace GameCore::Definition {
inline bool Improvement_XP2::IsAllowImpassableMovement() const {
    return m_AllowImpassableMovement;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsAllowImpassableMovement(bool allowImpassableMovement) {
    m_AllowImpassableMovement = allowImpassableMovement;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsBuildOnAdjacentPlot(bool buildOnAdjacentPlot) {
    m_BuildOnAdjacentPlot = buildOnAdjacentPlot;
}
}
namespace GameCore::Definition {
inline bool Improvement_XP2::IsDisasterResistant() const {
    return m_DisasterResistant;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsDisasterResistant(bool disasterResistant) {
    m_DisasterResistant = disasterResistant;
}
}
namespace GameCore::Definition {
inline uint32 Improvement_XP2::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline bool Improvement_XP2::IsPreventsDrought() const {
    return m_PreventsDrought;
}
}
namespace GameCore::Definition {
inline void Improvement_XP2::SetIsPreventsDrought(bool preventsDrought) {
    m_PreventsDrought = preventsDrought;
}
}

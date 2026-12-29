#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2c9a940
OStream& operator<<(OStream& stream, const GameCore::Quests::QuestData& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eState);
    stream << value.m_eClient;
    stream << value.m_eActor;
    stream << value.m_eType;
    stream << value.m_iID;
    stream << value.m_iTurnStarted;
    stream << value.m_iTurnCompleted;
    return stream;
}

// Linux XP2 RVA 0x2c9a9c0
IStream& operator>>(IStream& stream, GameCore::Quests::QuestData& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_eState);
    stream >> value.m_eClient;
    stream >> value.m_eActor;
    stream >> value.m_eType;
    stream >> value.m_iID;
    stream >> value.m_iTurnStarted;
    stream >> value.m_iTurnCompleted;
    if (version < 2) {
        stream >> value.m_iPrimaryParameter;
        stream >> value.m_iSecondaryParameter;
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa60
QuestData::QuestData()
    : m_eState(QuestStates::INACTIVE), m_eClient(PlayerTypes::NO_PLAYER),
      m_eActor(PlayerTypes::NO_PLAYER), m_eType(QuestTypes::NO_QUEST), m_iID(-1),
      m_iTurnStarted(-1), m_iTurnCompleted(-1), m_iPrimaryParameter(-1), m_iSecondaryParameter(-1) {}

} // namespace GameCore::Quests

// Linux XP2 RVA 0x2c9ab10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Quests::QuestData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa80
AutoVariableString QuestData::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eState = %i, m_eClient = %i, m_eActor = %i, m_eType = %i, m_iID = %i, m_iTurnStarted = %i, m_iTurnCompleted = %i, m_iPrimaryParameter = %i, m_iSecondaryParameter = %i",
        m_eState, m_eClient, m_eActor, m_eType, m_iID, m_iTurnStarted, m_iTurnCompleted,
        m_iPrimaryParameter, m_iSecondaryParameter);
    return text;
}

} // namespace GameCore::Quests

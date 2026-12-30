#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include <algorithm>

// XP2 sees both operations before clear(), so the destructor needs no unwind path.
// (conversion instantiation removed)
template void ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0>>::Destroy(GameCore::AI::Move*, unsigned);

namespace GameCore::AI {

// Linux XP2 RVA 0x215a640
MoveList::~MoveList() { m_moves.clear(); }

// Linux XP2 RVA 0x215a750
void MoveList::Update() {
    m_moves.clear();
    m_moves.resize(m_baseMoves.size());
    for (unsigned i = 0; i < m_baseMoves.size(); ++i) {
        if (m_baseMoves[i] < 0) continue;
        m_moves[i].m_priority = m_baseMoves[i];
        m_moves[i].m_move = static_cast<MoveType>(i);
    }
    std::stable_sort(begin(), end());
}

// Linux XP2 RVA 0x215a670
void MoveList::Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
    switch (listType) {
    case MoveListType::TACTICAL_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetTacticsMoveHandler().ExecuteLeaderQuery(
            m_baseMoves, leaderName, civ, difficulty);
        break;
    case MoveListType::HOMELAND_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetHomelandMoveHandler().ExecuteLeaderQuery(
            m_baseMoves, leaderName, civ, difficulty);
        break;
    }
}

// Linux XP2 RVA 0x215a6f0
void MoveList::Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
    switch (listType) {
    case MoveListType::TACTICAL_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetTacticsMoveHandler().ExecuteAgendaQuery(
            m_baseMoves, agenda, difficulty);
        break;
    case MoveListType::HOMELAND_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetHomelandMoveHandler().ExecuteAgendaQuery(
            m_baseMoves, agenda, difficulty);
        break;
    }
}

// Linux XP2 RVA 0x215a530
AutoVariableString MoveList::toString() const {
    AutoVariableString text;
    text.reserve(m_baseMoves.size() * 2 + 12);
    text = AutoVariableString("Moves: ");
    for (const auto & move : m_baseMoves) {
        text << move;
        text += ":";
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x215a4e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::MoveList & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
MoveList::MoveList() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x215a380
OStream& operator<<(OStream& stream, const GameCore::AI::Move& value) {
    uint version = 2;
    stream << version;
    if (version == 1)
        EnumToStream(stream, value.m_move);
    else
        WriteIndexToHash(stream, static_cast<uint>(value.m_move), GameCore::Definitions::GetAllowedMoveDefinitions());
    stream << value.m_priority;
    return stream;
}

// Linux XP2 RVA 0x215a3f0
IStream& operator>>(IStream& stream, GameCore::AI::Move& value) {
    uint version;
    stream >> version;
    if (version == 1)
        EnumFromStream(stream, value.m_move);
    else
        value.m_move = static_cast<GameCore::AI::MoveType>(
            ReadHashToIndex(stream, GameCore::Definitions::GetAllowedMoveDefinitions()));
    stream >> value.m_priority;
    return stream;
}

// Linux XP2 RVA 0x215a450
OStream& operator<<(OStream& stream, const GameCore::AI::MoveList& value) {
    stream << 1u;
    stream << value.m_baseMoves;
    stream << value.m_moves;
    return stream;
}

// Linux XP2 RVA 0x215a4a0
IStream& operator>>(IStream& stream, GameCore::AI::MoveList& value) {
    uint version;
    stream >> version;
    stream >> value.m_baseMoves;
    stream >> value.m_moves;
    return stream;
}

} // namespace Serialization

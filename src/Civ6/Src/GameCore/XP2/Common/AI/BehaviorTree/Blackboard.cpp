#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.inl"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include <EASTL/algorithm.h>
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c42c0
bool StringTable::GetIndex(uint hash, DataTypes type, uint& index) {
    auto* entry = eastl::find_if(m_indexTable.begin(), m_indexTable.end(),
                                 [&hash](const DataEntry& row) { return row.LabelHash == hash; });
    if (entry == m_indexTable.end()) {
        m_indexTable.push_back(DataEntry(hash));
        return false;
    }
    const int stored = entry->Indices[static_cast<int>(type)];
    if (stored == DataEntry::UNINITIALIZED_INDEX) return false;
    index = stored;
    return true;
}

// Linux XP2 RVA 0x26c43b0
void StringTable::SetIndex(uint hash, DataTypes type, uint index) {
    auto* entry = eastl::find_if(m_indexTable.begin(), m_indexTable.end(),
                                 [&hash](const DataEntry& row) { return row.LabelHash == hash; });
    if (entry == m_indexTable.end()) return;
    auto& stored = entry->Indices[static_cast<int>(type)];
    if (stored == DataEntry::UNINITIALIZED_INDEX) stored = static_cast<int>(index);
}

// Linux XP2 RVA 0x26c3840
void StringTable::Write(::Serialization::OStream& stream) const {
    uint version = 1;
    stream << version;
    stream << m_indexTable;
}

} // namespace GameCore::AI::BehaviorTree

namespace Serialization {

template<class T>
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BlackboardData<T>& entry) {
    GameCore::AI::BehaviorTree::BlackboardData<T>::Serialize(stream, entry);
    return stream;
}

template<class T>
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BlackboardVector<T>& entries) {
    GameCore::AI::BehaviorTree::BlackboardVector<T>::Serialize(stream, entries);
    return stream;
}

template<class T>
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BlackboardData<T>& entry) {
    GameCore::AI::BehaviorTree::BlackboardData<T>::Deserialize(stream, entry);
    return stream;
}

template<class T>
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BlackboardVector<T>& entries) {
    GameCore::AI::BehaviorTree::BlackboardVector<T>::Deserialize(stream, entries);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c5190
Blackboard::JobHolder::JobHolder() : Jobs(nullptr) {}

// Linux XP2 RVA 0x26c4460
Blackboard::Blackboard() : m_jobIndex(1) {
    m_indexer[0] = &m_unitsData;
    m_indexer[1] = &m_techsData;
    m_indexer[2] = &m_buildingData;
    m_indexer[3] = &m_intData;
    m_indexer[4] = &m_boolData;
    m_indexer[5] = &m_plotData;
    m_indexer[6] = &m_stringData;
    m_indexer[7] = &m_improvementsData;
    m_indexer[8] = &m_idData;
    m_indexer[9] = &m_fixedPointData;
    m_indexer[10] = &m_districtsData;
    m_indexer[11] = &m_civicsData;
}

// Linux XP2 RVA 0x26c4740
void Blackboard::Initialize() {
    m_unitsData.reserve(20);
    m_techsData.reserve(20);
    m_buildingData.reserve(20);
    m_intData.reserve(20);
    m_boolData.reserve(20);
    m_plotData.reserve(20);
    m_stringData.reserve(20);
    m_improvementsData.reserve(20);
    m_idData.reserve(20);
    m_fixedPointData.reserve(20);
    m_districtsData.reserve(20);
    m_civicsData.reserve(20);
}

// Linux XP2 RVA 0x26c4810
void Blackboard::Clear() {
    m_unitsData.clear();
    m_techsData.clear();
    m_buildingData.clear();
    m_intData.clear();
    m_boolData.clear();
    m_plotData.clear();
    m_stringData.clear();
    m_improvementsData.clear();
    m_idData.clear();
    m_fixedPointData.clear();
    m_districtsData.clear();
    m_civicsData.clear();
    m_dataStringTable.Clear();
    m_jobs.clear();
}

// Linux XP2 RVA 0x26c48c0
void Blackboard::CleanJobs() {
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (auto job = m_jobs.begin(); job != m_jobs.end(); ++job) {
        if (job->Turn < turn)
            job = m_jobs.erase(job) - 1;
    }
}

// Linux XP2 RVA 0x26c38f0
void Blackboard::Write(Serialization::OStream& stream) const {
    stream << 3u;
    stream << m_dataStringTable;
    stream << m_unitsData;
    stream << m_techsData;
    stream << m_buildingData;
    stream << m_intData;
    stream << m_boolData;
    stream << m_plotData;
    stream << m_stringData;
    stream << m_improvementsData;
    stream << m_idData;
    stream << m_fixedPointData;
    stream << m_districtsData;
    stream << m_civicsData;
    stream << m_jobIndex;
}

// Linux XP2 RVA 0x26c3a00
void Blackboard::Read(Serialization::IStream& stream) {
    uint version;
    stream >> version;
    stream >> m_dataStringTable;
    if (version <= 2) {
        ::Types::Vector<UnitPriorityList, ::Types::LinearAlloc::Default<1, 0>> uplTemp;
        stream >> uplTemp;
        for (UnitPriorityList& data : uplTemp)
            m_unitsData.emplace() = data;

        ::Types::Vector<TechPriorityList, ::Types::LinearAlloc::Default<1, 0>> tplTemp;
        stream >> tplTemp;
        for (TechPriorityList& data : tplTemp)
            m_techsData.emplace() = data;

        ::Types::Vector<BuildingPriorityList, ::Types::LinearAlloc::Default<1, 0>> bplTemp;
        stream >> bplTemp;
        for (BuildingPriorityList& data : bplTemp)
            m_buildingData.emplace() = data;

        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> iTemp;
        stream >> iTemp;
        for (int& data : iTemp)
            m_intData.emplace() = data;

        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> bTemp;
        stream >> bTemp;
        for (bool& data : bTemp)
            m_boolData.emplace() = data;

        ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0>> pcTemp;
        stream >> pcTemp;
        for (GameCore::PlotCoord& data : pcTemp)
            m_plotData.emplace() = data;

        ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>> sbTemp;
        stream >> sbTemp;
        for (String::Basic& data : sbTemp)
            m_stringData.emplace() = data;

        ::Types::Vector<ImprovementPriorityList, ::Types::LinearAlloc::Default<1, 0>> iplTemp;
        stream >> iplTemp;
        for (ImprovementPriorityList& data : iplTemp)
            m_improvementsData.emplace() = data;

        ::Types::Vector<IdPriorityList, ::Types::LinearAlloc::Default<1, 0>> idplTemp;
        stream >> idplTemp;
        for (IdPriorityList& data : idplTemp)
            m_idData.emplace() = data;

        ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>> fpTemp;
        Serialization::ReadVersioned(stream, fpTemp, version, 2, fpTemp);
        for (FixedPointT<8>& data : fpTemp)
            m_fixedPointData.emplace() = data;

        if (version < 2) {
            ::Types::Vector<float, ::Types::LinearAlloc::Default<1, 0>> tempData;
            stream >> tempData;
            for (float& data : tempData)
                m_fixedPointData.emplace() = data;
        }

        ::Types::Vector<DistrictPriorityList, ::Types::LinearAlloc::Default<1, 0>> dplTemp;
        stream >> dplTemp;
        for (DistrictPriorityList& data : dplTemp)
            m_districtsData.emplace() = data;

        ::Types::Vector<CivicPriorityList, ::Types::LinearAlloc::Default<1, 0>> cplTemp;
        stream >> cplTemp;
        for (CivicPriorityList& data : cplTemp)
            m_civicsData.emplace() = data;
    } else {
        stream >> m_unitsData;
        stream >> m_techsData;
        stream >> m_buildingData;
        stream >> m_intData;
        stream >> m_boolData;
        stream >> m_plotData;
        stream >> m_stringData;
        stream >> m_improvementsData;
        stream >> m_idData;
        stream >> m_fixedPointData;
        stream >> m_districtsData;
        stream >> m_civicsData;
    }
    stream >> m_jobIndex;
}

} // namespace GameCore::AI::BehaviorTree

// Linux XP2 RVA 0x26c4220
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::Blackboard & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::BehaviorTree {
Blackboard::~Blackboard() = default;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c3700
void DataEntry::Write(::Serialization::OStream& stream) const {
    const uint version = 1;
    stream << version;
    stream << LabelHash;
    stream << DataTypes::NUM_TREE_DATA_TYPES;
    for (int i = 0; i < static_cast<int>(DataTypes::NUM_TREE_DATA_TYPES); ++i)
        stream << Indices[i];
}

// Linux XP2 RVA 0x26c3790
void DataEntry::Read(::Serialization::IStream& stream) {
    uint version;
    int numTypes;
    stream >> version;
    stream >> LabelHash;
    stream >> numTypes;
    for (int i = 0; i < numTypes; ++i) {
        if (i <= 11) {
            stream >> Indices[i];
        } else {
            int dummy;
            stream >> dummy;
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {

// Linux XP2 RVA 0x26c36e0
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::BehaviorTree::DataEntry & value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3770
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::BehaviorTree::DataEntry & value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3820
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::StringTable& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3880
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::StringTable& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26c38d0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c39e0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c38a0
void StringTable::Read(::Serialization::IStream& stream) {
    uint version;
    stream >> version;
    stream >> m_indexTable;
}

// Linux XP2 RVA 0x26c4270
AutoVariableString Blackboard::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}

// Linux XP2 RVA 0x26c43a0
void StringTable::Clear() { m_indexTable.clear(); }

// Linux XP2 RVA 0x26c4920
int Blackboard::AddJobs(::Platform::Job* jobs) {
    JobHolder entry;
    entry.JobNumber = m_jobIndex++;
    entry.Turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    entry.Jobs = jobs;
    m_jobs.push_back(entry);
    return entry.JobNumber;
}

// Linux XP2 RVA 0x26c4990
::Platform::Job * Blackboard::GetJobs(int jobNumber) {
    for (const auto& entry : m_jobs)
        if (entry.JobNumber == jobNumber) return entry.Jobs;
    return nullptr;
}

} // namespace GameCore::AI::BehaviorTree

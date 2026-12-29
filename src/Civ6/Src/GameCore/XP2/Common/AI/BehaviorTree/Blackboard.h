#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::BehaviorTree {

enum class DataTypes : int { UNIT_LIST = 0, TECH_LIST = 1, BUILDING_LIST = 2, INT_DATA = 3, BOOL_DATA = 4, MAP_POINT_DATA = 5, STRING_DATA = 6, IMPROVEMENT_LIST = 7, ID_LIST = 8, FIXED_POINT_DATA = 9, DISTRICT_LIST = 10, CIVICS_LIST = 11, NUM_TREE_DATA_TYPES = 12, };

} // namespace GameCore::AI::BehaviorTree

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct DataEntry {
    static const int UNINITIALIZED_INDEX = -1;
    uint LabelHash;
    int Indices[12];
    // XP2 declaration 0x26c6bd0
    DataEntry();
    DataEntry(const ::String::Basic &);
    // XP2 declaration 0x26c4b00
    DataEntry(uint stringHash);
    // XP2 declaration 0x26c3790
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26c3700
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree { struct DataEntry; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree { class StringTable; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BehaviorTree::StringTable &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BehaviorTree::StringTable &);
}

namespace GameCore::AI::BehaviorTree {

class StringTable {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BehaviorTree::StringTable &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BehaviorTree::StringTable &);
    using DataList = ::Types::Vector<GameCore::AI::BehaviorTree::DataEntry, ::Types::LinearAlloc::Default<1, 0> >;
    static ::String::Basic s_error;
    GameCore::AI::BehaviorTree::StringTable::DataList m_indexTable;
public:
    // XP2 declaration 0x26c42b0
    StringTable() = default;
    // XP2 declaration 0x26c42c0
    bool GetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int & index);
    // XP2 declaration 0x26c43b0
    void SetIndex(uint stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int index);
    // XP2 declaration 0x26c43a0
    void Clear();
private:
    // XP2 declaration 0x26c38a0
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26c3840
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::BehaviorTree

class AutoVariableString;
namespace GameCore { struct PlotCoord; }
namespace Platform { class Job; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BehaviorTree::Blackboard &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BehaviorTree::Blackboard &);
}

namespace GameCore::AI::BehaviorTree {

class Blackboard {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BehaviorTree::Blackboard &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BehaviorTree::Blackboard &);
public:
    struct JobHolder;
    struct JobHolder {
        int Turn;
        int JobNumber;
        ::Platform::Job * Jobs;
        // XP2 declaration 0x26c5190
        JobHolder();
        // XP2 declaration 0x26c48b0
        ~JobHolder();
    };
private:
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > m_unitsData;
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > > m_techsData;
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > m_buildingData;
    GameCore::AI::BehaviorTree::BlackboardVector<int> m_intData;
    GameCore::AI::BehaviorTree::BlackboardVector<bool> m_boolData;
    GameCore::AI::BehaviorTree::BlackboardVector<GameCore::PlotCoord> m_plotData;
    GameCore::AI::BehaviorTree::BlackboardVector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_stringData;
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > m_improvementsData;
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > m_idData;
    GameCore::AI::BehaviorTree::BlackboardVector<FixedPointT<8> > m_fixedPointData;
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > m_districtsData;
    GameCore::AI::BehaviorTree::BlackboardVector<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, ::Types::LinearAlloc::Default<1, 0> > > m_civicsData;
    void * m_indexer[12];
    int m_jobIndex;
    ::Types::Vector<GameCore::AI::BehaviorTree::Blackboard::JobHolder, ::Types::LinearAlloc::Default<1, 0> > m_jobs;
    GameCore::AI::BehaviorTree::StringTable m_dataStringTable;
public:
    // XP2 declaration 0x26c4460
    Blackboard();
    // XP2 declaration 0x26c46a0
    ~Blackboard();
    // XP2 declaration 0x26c4740
    void Initialize();
    // XP2 declaration 0x26c4810
    void Clear();
    // XP2 declaration 0x26c48c0
    void CleanJobs();
    // XP2 declaration 0x26c4920
    int AddJobs(::Platform::Job * jobs);
    // XP2 declaration 0x26c4990
    ::Platform::Job * GetJobs(int jobNumber);
    // XP2 declaration 0x26c4270
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x26c3a00
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26c38f0
    void Write(::Serialization::OStream & stream) const;
public:
    // XP2 declaration 0x26e22c0
    // XP2 declaration 0x26e23a0
    // XP2 declaration 0x26e2480
    // XP2 declaration 0x26e2560
    // XP2 declaration 0x26e2640
    // XP2 declaration 0x26e2720
    // XP2 declaration 0x26e2800
    // XP2 declaration 0x26e28e0
    // XP2 declaration 0x26e29c0
    // XP2 declaration 0x26e2aa0
    // XP2 declaration 0x26e2b80
    // XP2 declaration 0x26e2c60
    // XP2 declaration 0x26ef550
    // XP2 declaration 0x26ef560
    // XP2 declaration 0x26ef570
    // XP2 declaration 0x26ef580
    // XP2 declaration 0x26ef590
    // XP2 declaration 0x26ef5a0
    // XP2 declaration 0x26ef5b0
    // XP2 declaration 0x26ef5c0
    // XP2 declaration 0x26ef5d0
    // XP2 declaration 0x26ef5e0
    // XP2 declaration 0x26ef5f0
    // XP2 declaration 0x26ef600
    // XP2 declaration 0x26ef610
    // XP2 declaration 0x26ef620
    template<class MethodT0>
    GameCore::AI::BehaviorTree::BlackboardVector<MethodT0> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE);
    // XP2 declaration 0x26e22d0
    // XP2 declaration 0x26e23b0
    // XP2 declaration 0x26e2490
    // XP2 declaration 0x26e2570
    // XP2 declaration 0x26e2650
    // XP2 declaration 0x26e2730
    // XP2 declaration 0x26e2810
    // XP2 declaration 0x26e28f0
    // XP2 declaration 0x26e29d0
    // XP2 declaration 0x26e2ab0
    // XP2 declaration 0x26e2b90
    // XP2 declaration 0x26e2c70
    template<class MethodT0>
    const GameCore::AI::BehaviorTree::BlackboardVector<MethodT0> * GetList(GameCore::AI::BehaviorTree::DataTypes TYPE) const;
    // XP2 declaration 0x26e2da0
    // XP2 declaration 0x26e2ea0
    // XP2 declaration 0x26e2fa0
    // XP2 declaration 0x26e30a0
    // XP2 declaration 0x26e3170
    // XP2 declaration 0x26e3250
    // XP2 declaration 0x26e3320
    // XP2 declaration 0x26e33f0
    // XP2 declaration 0x26e34f0
    // XP2 declaration 0x26e35f0
    // XP2 declaration 0x26e36f0
    // XP2 declaration 0x26e37f0
    template<class MethodT0, DataTypes MethodT1>
    uint Get(const ::String::Basic & tag, const MethodT0 * defaultValue);
};

inline DataEntry::DataEntry(uint hash) : LabelHash(hash) {
    for (int& index : Indices) index = UNINITIALIZED_INDEX;
}
}
namespace GameCore::AI::BehaviorTree {
inline DataEntry::DataEntry()
    : LabelHash(UINT32_MAX),
      Indices{UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX,
              UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX,
              UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX, UNINITIALIZED_INDEX} {}
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 template SharedData.Reinit
template<class T>
void SharedData<T>::Reinit(Blackboard& board) {
    m_storage = m_dataType == -1 ? nullptr : board.GetList<T>(static_cast<DataTypes>(m_dataType));
}

// Linux XP2 template Blackboard.GetList
template<class T>
BlackboardVector<T>* Blackboard::GetList(DataTypes type) {
    return static_cast<BlackboardVector<T>*>(m_indexer[static_cast<int>(type)]);
}

// Linux XP2 template Blackboard.GetListConst
template<class T>
const BlackboardVector<T>* Blackboard::GetList(DataTypes type) const {
    return static_cast<const BlackboardVector<T>*>(m_indexer[static_cast<int>(type)]);
}

// Linux XP2 template Blackboard.Get
template<class T, DataTypes Type>
uint Blackboard::Get(const String::Basic& tag, const T* defaultValue) {
    const auto hash = tag.Hash();
    auto* list = static_cast<BlackboardVector<T>*>(m_indexer[static_cast<int>(Type)]);
    uint index;
    if (tag.GetLength() > 0 && m_dataStringTable.GetIndex(hash, Type, index)) {
        if (defaultValue) {
            T* val = &(*list)[index];
            *val = *defaultValue;
        }
        return index;
    }
    uint newIndex;
    if (defaultValue) newIndex = list->emplace(*defaultValue);
    else newIndex = list->emplace(T{});
    if (tag.GetLength() > 0) m_dataStringTable.SetIndex(hash, Type, newIndex);
    return newIndex;
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26c5190
inline Blackboard::JobHolder::JobHolder() : Jobs(nullptr) {}

} // namespace GameCore::AI::BehaviorTree

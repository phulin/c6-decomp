#pragma once

#include "GameCore/AI/BehaviorTree/BlackboardVector.hpp"
#include "GameCore/AI/BehaviorTree/StringTable.hpp"

#include <optional>
#include <tuple>

namespace GameCore::AI::BehaviorTree {

// Const handles address the same slots. The unsigned scalar view shares INT_DATA.
template<class T>
using StoredValue = std::conditional_t<std::is_same_v<std::remove_const_t<T>, unsigned>,
                                       int, std::remove_const_t<T>>;

class Blackboard {
public:
    struct JobHolder {
        // Linux XP2 RVA 0x26c5190
        JobHolder() : Jobs(nullptr) {}
        ~JobHolder();

        int Turn;
        int JobNumber;
        Platform::Job* Jobs;
    };

    using Catalogs = std::array<DefinitionHashes, dataTypeCount>;

    Blackboard();
    // Linux XP2 RVA 0x26c46a0
    ~Blackboard() = default;

    // Native assignment copies the indexer pointers verbatim. Keep the source alive.
    // Linux XP2 RVA 0x26e71f0
    Blackboard& operator=(const Blackboard&) = default;

    void Initialize();
    void Clear();
    void CleanJobs(int currentTurn);
    int AddJobs(Platform::Job* jobs, int currentTurn);
    Platform::Job* GetJobs(int jobNumber);
    std::string toString() const;
    void Read(std::istream& in, const Catalogs& catalogs);
    void Write(std::ostream& out, const Catalogs& catalogs) const;

    // Linux XP2 template Blackboard.GetList
    template<class T>
    BlackboardVector<StoredValue<T>>* GetList(DataTypes type) {
        return static_cast<BlackboardVector<StoredValue<T>>*>(m_indexer[static_cast<int>(type)]);
    }

    // Linux XP2 template Blackboard.GetListConst
    template<class T>
    const BlackboardVector<StoredValue<T>>* GetList(DataTypes type) const {
        return static_cast<const BlackboardVector<StoredValue<T>>*>(m_indexer[static_cast<int>(type)]);
    }

    // The imported string library supplies the hash. An empty tag has no key.
    // Linux XP2 template Blackboard.Get
    template<class T, DataTypes Type>
    unsigned Get(std::optional<unsigned> tagHash, const T* defaultValue = nullptr) {
        auto* list = GetList<T>(Type);
        unsigned index;
        if (tagHash && m_dataStringTable.GetIndex(*tagHash, Type, index)) {
            if (defaultValue) (*list)[index] = *defaultValue;
            return index;
        }
        index = defaultValue ? list->emplace(*defaultValue)
                             : list->emplace(BlackboardData<T>::defaultValue());
        if (tagHash) m_dataStringTable.SetIndex(*tagHash, Type, index);
        return index;
    }

private:
    template<class Self>
    static auto lists(Self& board) {
        return std::tie(board.m_unitsData, board.m_techsData, board.m_buildingData,
                        board.m_intData, board.m_boolData, board.m_plotData,
                        board.m_stringData, board.m_improvementsData, board.m_idData,
                        board.m_fixedPointData, board.m_districtsData, board.m_civicsData);
    }

    BlackboardVector<PriorityList<UnitTypes>> m_unitsData;
    BlackboardVector<PriorityList<TechTypes>> m_techsData;
    BlackboardVector<PriorityList<BuildingTypes>> m_buildingData;
    BlackboardVector<int> m_intData;
    BlackboardVector<bool> m_boolData;
    BlackboardVector<Simulation::PlotCoord> m_plotData;
    BlackboardVector<std::string> m_stringData;
    BlackboardVector<PriorityList<ImprovementTypes>> m_improvementsData;
    BlackboardVector<PriorityList<unsigned>> m_idData;
    BlackboardVector<FixedPointT<8>> m_fixedPointData;
    BlackboardVector<PriorityList<DistrictTypes>> m_districtsData;
    BlackboardVector<PriorityList<CivicTypes>> m_civicsData;
    void* m_indexer[dataTypeCount];
    int m_jobIndex;
    std::vector<JobHolder> m_jobs;
    StringTable m_dataStringTable;
};

} // namespace GameCore::AI::BehaviorTree

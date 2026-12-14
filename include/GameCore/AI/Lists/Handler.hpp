#pragma once

#include "Database/Interfaces.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Lists/Factory.hpp"
#include "String/Basic.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <functional>
#include <memory>
#include <utility>

namespace GameCore::AI::Lists {

// Implicit destruction releases the default value, functions and queries in reverse order.
// Linux XP2 RVA 0x21014a0 0x2101690 0x2101540 0x21015f0 0x2101740 0x2101350 0x21017f0 0x2101400
template<class T>
class Handler {
public:
    // The bool list requires addressable elements for m_modValueFcn.
    using LIST = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    using LISTFUNC = std::function<LIST&(Player::Instance&)>;

    // Linux XP2 RVA 0x21011c0 0x2100f10 0x2101090 0x2101040 0x2100de0 0x2101220 0x2100d90 0x2100d40
    Handler() = default;

    // XP2 declaration 0x2102a20
    // XP2 declaration 0x2102bf0
    // XP2 declaration 0x2102da0
    // XP2 declaration 0x2102f50
    // XP2 declaration 0x2102850
    // XP2 declaration 0x2102170
    // XP2 declaration 0x2102340
    // XP2 declaration 0x21024f0
    // XP2 declaration 0x2101c40
    // XP2 declaration 0x2101e10
    // XP2 declaration 0x2101fc0
    // XP2 declaration 0x21026a0
    // XP2 declaration 0x2103800
    // XP2 declaration 0x21039b0
    // XP2 declaration 0x2103b60
    template<class Repository>
    void Initialize(const char* itemTable, const char* itemColumn, const T&& defaultVal,
                    const Repository& repository, LISTFUNC&& list);
    // XP2 declaration 0x2103100
    template<class Repository>
    void Initialize(const char* itemTable, const char* itemColumn, const char* systemName,
                    const T&& defaultVal, const Repository& repository, LISTFUNC&& list);

    // Linux XP2 RVA 0x20f9450 0x20f9620
    template<class Count, class Index, class InitializeList, class ModifyValue>
    void Initialize(const char* itemTable, const char* itemColumn, const char* systemName,
                    const T&& defaultVal, Count&& count, Index&& index, InitializeList&& initializeList,
                    ModifyValue&& modifyValue, LISTFUNC list) {
        m_leaderQuery = Factory::MakeLeaderQuery(itemTable, itemColumn, systemName);
        m_civilizationQuery = Factory::MakeCivilizationQuery(itemTable, itemColumn, systemName);
        m_agendaQuery = Factory::MakeAgendaQuery(itemTable, itemColumn, systemName);
        m_listQuery = Factory::MakeListQuery(itemTable, itemColumn, systemName);
        m_defaultValue = defaultVal;
        m_countFcn = std::forward<Count>(count);
        m_indexFcn = std::forward<Index>(index);
        m_listInitializationFcn = std::forward<InitializeList>(initializeList);
        m_modValueFcn = std::forward<ModifyValue>(modifyValue);
        m_listRetrievalFcn = list;
    }

    // Linux XP2 RVA 0x2103ea0 0x2103e00 0x2103db0 0x2103e50 0x2103d10 0x2103d60
    void Uninitialize() {
        m_leaderQuery.reset();
        m_civilizationQuery.reset();
        m_agendaQuery.reset();
    }

    // XP2 declaration 0x2127350
    // XP2 declaration 0x1fcc660
    // XP2 declaration 0x2126830
    // XP2 declaration 0x206ee80
    // XP2 declaration 0x26e5fe0
    // XP2 declaration 0x1fe4530
    // XP2 declaration 0x203b170
    // XP2 declaration 0x203b2e0
    void ExecuteAgendaQuery(LIST& list, AgendaTypes agenda, HandicapTypes handicap);
    void ExecuteLeaderQuery(LIST& list, const char* leaderName, CivilizationTypes civ, HandicapTypes handicap);
    // XP2 declaration 0x21dd620
    // XP2 declaration 0x21dd7b0
    // XP2 declaration 0x21ddae0
    // XP2 declaration 0x21dd940
    // XP2 declaration 0x21ddc70
    void AddListDirectly(const char* listName, Player::Instance& player, HandicapTypes handicap, bool removeValue);

private:
    friend struct HandlerTest;
    friend struct GameCore::AI::GlobalAi;

    // Linux XP2 RVA 0x21139f0 0x21124a0
    static int GetIndexRow(Database::IDatabaseQuery1* query) { return query->GetInt(0); }

    // Linux XP2 RVA 0x2113d00
    static int GetRow(Database::IDatabaseQuery1* query) { return query->GetInt(5); }

    std::unique_ptr<Database::IDatabaseQuery1> m_leaderQuery;
    std::unique_ptr<Database::IDatabaseQuery1> m_civilizationQuery;
    std::unique_ptr<Database::IDatabaseQuery1> m_agendaQuery;
    std::unique_ptr<Database::IDatabaseQuery1> m_listQuery;
    std::function<int()> m_countFcn;
    std::function<int(int)> m_indexFcn;
    std::function<void(LIST&)> m_listInitializationFcn;
    std::function<T(Database::IDatabaseQuery1*)> m_primaryValueFcn;
    std::function<void(Database::IDatabaseQuery1*, T&, bool)> m_modValueFcn;
    LISTFUNC m_listRetrievalFcn;
    T m_defaultValue;
};

} // namespace GameCore::AI::Lists

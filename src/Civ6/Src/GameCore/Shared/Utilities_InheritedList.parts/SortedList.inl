#pragma once

#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include <memory>

namespace GameCore::Utilities {

// XP2 has separate recursive entry points for loading and modifying lists.
// Linux XP2 RVA 0x2165f30
template<class List, class Reader>
int LoadSortedList(List& list, const char* listName) {
    const int curSize = static_cast<int>(list.capacity());
    auto* connection = Context::Globals::GetGameplayDatabase();
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    const char* listSizeQueryString = Reader::GetListSizeQuery();
    Query listSizeQuery(connection->Query(listSizeQueryString, -1));
    if (listSizeQuery) {
        listSizeQuery->BindText(1, listName, -1);
        listSizeQuery->Step();
        const int listSize = listSizeQuery->GetInt(0);
        list.reserve(curSize + listSize);
    }

    const char* baseListQueryString = Reader::GetBaseListQuery();
    Query baseListQuery(connection->Query(baseListQueryString, -1));
    if (baseListQuery) {
        baseListQuery->BindText(1, listName, -1);
        baseListQuery->Step();
        if (const char* baseList = baseListQuery->GetText(0)) LoadSortedList<List, Reader>(list, baseList);
    }

    if (static_cast<int>(list.capacity()) == 0) return 0;

    const char* valuesQueryString = Reader::GetValueQuery();
    Query valueQuery(connection->Query(valuesQueryString, -1));
    if (valueQuery) {
        valueQuery->BindText(1, listName, -1);
        while (valueQuery->Step()) Reader::Apply(valueQuery.get(), list);
    }
    return static_cast<int>(list.size());
}

// Linux XP2 RVA 0x2166120
template<class List, class Reader>
int ModifySortedList(List& list, const char* listName) {
    const int curSize = static_cast<int>(list.capacity());
    auto* connection = Context::Globals::GetGameplayDatabase();
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    const char* listSizeQueryString = Reader::GetListSizeQuery();
    Query listSizeQuery(connection->Query(listSizeQueryString, -1));
    if (listSizeQuery) {
        listSizeQuery->BindText(1, listName, -1);
        listSizeQuery->Step();
        const int listSize = listSizeQuery->GetInt(0);
        list.reserve(curSize + listSize);
    }

    const char* baseListQueryString = Reader::GetBaseListQuery();
    Query baseListQuery(connection->Query(baseListQueryString, -1));
    if (baseListQuery) {
        baseListQuery->BindText(1, listName, -1);
        baseListQuery->Step();
        if (const char* baseList = baseListQuery->GetText(0)) ModifySortedList<List, Reader>(list, baseList);
    }

    if (static_cast<int>(list.capacity()) == 0) return 0;

    const char* valuesQueryString = Reader::GetValueQuery();
    Query valueQuery(connection->Query(valuesQueryString, -1));
    if (valueQuery) {
        valueQuery->BindText(1, listName, -1);
        while (valueQuery->Step()) Reader::Apply(valueQuery.get(), list);
    }
    return static_cast<int>(list.size());
}

} // namespace GameCore::Utilities

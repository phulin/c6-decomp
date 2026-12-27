#include "GameCore/AI/Operation/OperationsListReader.inl"
#include "Types/VectorCapacity.inl"
#include "GameCore/Utilities/SortedList.inl"
#include "GameCore/AI/Operation/Operation.hpp"
#include "au/GameCore/AI/Operation/OperationsListReader.cpp.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215d1a0
int Operation::InitializeDefinitionList(const char * listName, OperationDefList & list) {
    list.clear();
    const int count = Utilities::LoadSortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
}

// Linux XP2 RVA 0x215d580
int Operation::ModifyDefinitionList(const char * listName, OperationDefList & list) {
    const int count = Utilities::ModifySortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
}

} // namespace GameCore::AI::Operation

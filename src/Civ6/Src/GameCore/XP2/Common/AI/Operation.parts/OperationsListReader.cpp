#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationsListReader.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_InheritedList.parts/SortedList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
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

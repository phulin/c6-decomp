#pragma once

#include "GameCore/Utilities.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Utilities {

template<class List, class Reader>
int LoadSortedList(List& list, const char* listName);

template<class List, class Reader>
int ModifySortedList(List& list, const char* listName);

using OperationList = ::Types::Vector<GameCore::AI::Operation::OperationDef, ::Types::LinearAlloc::Default<1, 0>>;

template<> int LoadSortedList<OperationList, GameCore::AI::Operation::OperationsListReader>(OperationList& list, const char* listName);

template<> int ModifySortedList<OperationList, GameCore::AI::Operation::OperationsListReader>(OperationList& list, const char* listName);

unsigned int MakeHash(const char16_t* pszString);
unsigned int MakeHash(const wchar_t * pszString);
unsigned int MakeChecksum(const void * pvData, unsigned int uiSize);
float Range(float fNum, float fLow, float fHigh);
int ClampToPositveInt(int64_t iNum);
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor);
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, unsigned int uiParamType, unsigned int uiParamTypeAlias);
unsigned int GetAlias(unsigned int uiParamType);
} // namespace GameCore::Utilities

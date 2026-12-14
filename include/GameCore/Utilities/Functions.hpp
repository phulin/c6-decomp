#pragma once

#include "GameCore/Utilities/MakeHash.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Utilities {

template<class List, class Reader>
int LoadSortedList(List& list, const char* listName);

template<class List, class Reader>
int ModifySortedList(List& list, const char* listName);

using OperationList = ::Types::Vector<GameCore::AI::Operation::OperationDef, ::Types::LinearAlloc::Default<1, 0>>;

// XP2 declaration 0x2165f30
template<> int LoadSortedList<OperationList, GameCore::AI::Operation::OperationsListReader>(OperationList& list, const char* listName);

// XP2 declaration 0x2166120
template<> int ModifySortedList<OperationList, GameCore::AI::Operation::OperationsListReader>(OperationList& list, const char* listName);

// XP2 declaration 0x2d577e0
unsigned int MakeHash(const char16_t* pszString);
// XP2 declaration 0x2d57800
unsigned int MakeHash(const wchar_t * pszString);
// XP2 declaration 0x2d57860
unsigned int MakeChecksum(const void * pvData, unsigned int uiSize);
// XP2 declaration 0x2d578d0
float Range(float fNum, float fLow, float fHigh);
// XP2 declaration 0x2d57910
int ClampToPositveInt(int64_t iNum);
int ScaleByPercentageInvertedClamped(int iNum, int iDivisor);
// XP2 declaration 0x2d57b40
const ::Data::TypedVariant * FindVariant(const ::Data::TypedVariantKeyedContainer & kParameters, unsigned int uiParamType, unsigned int uiParamTypeAlias);
// XP2 declaration 0x2d57c60
void RegisterAlias(unsigned int uiParamType, unsigned int uiParamAlias);
// XP2 declaration 0x2d57d30
unsigned int GetAlias(unsigned int uiParamType);
} // namespace GameCore::Utilities

#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/GameSummary/Repository.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Shared/GameSummaryRepository.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 3
#include "auto/GameCore/GameSummary/Instance.inl"
#include "auto/GameCore/GameSummary/InternedString.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif

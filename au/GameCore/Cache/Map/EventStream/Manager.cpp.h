#if AU < 3
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#endif
#if AU < 2
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Map/EventStream/PlotPropertiesEntry.inl"
#include "auto/GameCore/Map/Plot/Reflection/CityAttributes1.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Map/IInstance.inl"
#endif

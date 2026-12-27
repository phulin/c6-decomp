#if AU < 3
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/DroughtID.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/AI/CityBuild.inl"
#include "auto/GameCore/DroughtID.inl"
#include "auto/GameCore/Player/CityID.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/StormID.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif

#if AU < 3
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Definition/Boost.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Utilities/Queue.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Definition/Boost.inl"
#include "auto/GameCore/Definition/BoostCollectionBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Player/Techs.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif

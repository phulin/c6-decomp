#if AU < 3
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#endif
#if AU < 2
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitAiInfoCollection.inl"
#include "GameCore/IndexSerializer/Functions.inl"
#include "GameCore/Types/Functions.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 3
#include "auto/GameCore/Definitions/Functions.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif

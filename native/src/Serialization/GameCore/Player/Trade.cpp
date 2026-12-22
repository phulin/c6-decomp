#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

using TradeYields = GameCore::IndexList<FixedPointT<8>,
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
    &GameCore::Definitions::GetYieldDefinitions, void>;

// Linux XP2 RVA 0x2b980f0
template IStream& ReadVersioned(IStream&, eastl::vector<bool>&, int, int&&, const eastl::vector<bool>&);

// Linux XP2 RVA 0x2b98240
template IStream& ReadVersioned(IStream&, TradeYields&, int, int&&, TradeYields&&);

} // namespace Serialization

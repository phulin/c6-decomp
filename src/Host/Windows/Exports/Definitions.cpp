#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"

namespace GameCore::Definition {

template<class T>
DefinitionCollectionWithTypeIndex<T>::DefinitionCollectionWithTypeIndex(const DefinitionCollectionWithTypeIndex&) = default;
template DefinitionCollectionWithTypeIndex<UnitAbility>::DefinitionCollectionWithTypeIndex(
    const DefinitionCollectionWithTypeIndex<UnitAbility>&);

} // namespace GameCore::Definition

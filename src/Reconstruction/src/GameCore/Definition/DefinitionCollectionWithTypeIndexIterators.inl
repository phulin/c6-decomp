#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

// Linux XP2 template DefinitionCollectionWithTypeIndex.begin
template<class T>
auto DefinitionCollectionWithTypeIndex<T>::begin() -> iterator {
    return m_Definitions.begin();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::begin() const -> const_iterator {
    return m_Definitions.begin();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::cbegin() const -> const_iterator {
    return m_Definitions.cbegin();
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.end
template<class T>
auto DefinitionCollectionWithTypeIndex<T>::end() -> iterator {
    return m_Definitions.end();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::end() const -> const_iterator {
    return m_Definitions.end();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::cend() const -> const_iterator {
    return m_Definitions.cend();
}

} // namespace GameCore::Definition

#pragma once

#include "Libraries.hpp"

namespace Types {

template<class T>
class ForwardIterator : public std::iterator<std::forward_iterator_tag, T, long, T*, T&> {
};

} // namespace Types

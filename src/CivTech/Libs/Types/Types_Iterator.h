#pragma once

#include <cstdint>
#include <iterator>

namespace Types {

template<class T>
class ForwardIterator : public std::iterator<std::forward_iterator_tag, T, std::int64_t, T*, T&> {
};

} // namespace Types

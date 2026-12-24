#pragma once

namespace fastdelegate::detail {

// Linux XP2 RVA 0x2c67370
template<class To, class From>
To implicit_cast(From value) {
    return value;
}

} // namespace fastdelegate::detail

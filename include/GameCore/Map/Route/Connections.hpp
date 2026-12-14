#pragma once

#include <cstdint>

namespace GameCore::Map::Route {

class Connections {
public:
    Connections();
    explicit Connections(std::uint64_t);
    [[nodiscard]] std::int32_t GetHighBits() const;
    [[nodiscard]] std::int32_t GetLowBits() const;
    void SetConnection(std::int32_t from, std::int32_t to);
    void SetBits(std::uint64_t bits);

private:
    std::uint64_t bits_;
};

} // namespace GameCore::Map::Route

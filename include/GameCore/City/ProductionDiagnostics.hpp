#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace Simulation {

// Failure vectors retain localization keys and arguments (definition
// indices for names) without invoking presentation services.
struct ProductionDiagnostic {
    std::string key;
    std::vector<std::int32_t> arguments{};
    std::optional<std::string> utf8{};
    bool operator==(const ProductionDiagnostic&) const = default;
};

struct ProductionDiagnostics {
    static constexpr std::uint32_t failure = 0x87150719;
    static constexpr std::uint32_t description = 0xa3540d8d, removed_feature = 0x947248c1;
    static constexpr std::uint32_t corps = 0x3652555a, army = 0x5b6ee26b;
    static constexpr std::uint32_t invalid_location = 0x42fe8848;
    static constexpr std::uint32_t warning = 0x65b91e04, mountains = 0x2c755c3a;
    static constexpr std::uint32_t potential_sites = 0xb66e0de5, valid_sites = 0x7341ab55;
    using Plots = std::vector<std::uint32_t>;
    using Messages = std::vector<ProductionDiagnostic>;
    std::map<std::uint32_t, std::variant<Messages, bool, Plots, std::int32_t>> values{};
    // Supply localization to materialize the same string payload as the native vector.
    std::function<std::string(const ProductionDiagnostic&)> to_utf8{};
    void AddString(std::uint32_t key, ProductionDiagnostic);
};

} // namespace Simulation

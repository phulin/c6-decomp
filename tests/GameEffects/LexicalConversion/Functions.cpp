#include "GameEffects/LexicalConversion/Functions.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

} // namespace

int main() {
    try {
        std::string out = "previous";
        check(GameEffects::LexicalConversion::Convert(0, out) && out == "0", "int zero");
        check(GameEffects::LexicalConversion::Convert(42, out) && out == "42", "int positive");
        check(GameEffects::LexicalConversion::Convert(-17, out) && out == "-17", "int negative");
        check(GameEffects::LexicalConversion::Convert(std::numeric_limits<int>::min(), out) &&
                  out == std::to_string(std::numeric_limits<int>::min()),
              "int min");
        check(GameEffects::LexicalConversion::Convert(std::numeric_limits<int>::max(), out) &&
                  out == std::to_string(std::numeric_limits<int>::max()),
              "int max");

        out = "stale";
        check(GameEffects::LexicalConversion::Convert(0.0f, out) && out == std::to_string(0.0f),
              "float zero");
        check(GameEffects::LexicalConversion::Convert(1.5f, out) && out == std::to_string(1.5f),
              "float positive");
        check(GameEffects::LexicalConversion::Convert(-2.25f, out) && out == std::to_string(-2.25f),
              "float negative");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

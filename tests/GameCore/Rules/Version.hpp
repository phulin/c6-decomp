#pragma once

#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/Stream.hpp"

#include <sstream>
#include <stdexcept>

namespace Simulation::Test {

template<class Rule>
void CheckRuleVersion(Rule& rule, const unsigned int& version) {
    GameCore::AI::ValueManager definitions{};
    std::istringstream bytes("abcdXYZ\x80!");
    Serialization::IStream input{bytes, definitions, {}};
    if (version) throw std::runtime_error("new rule version");
    rule.Read(input);
    if (version != 0x64636261u || bytes.tellg() != 4)
        throw std::runtime_error("first rule version");
    rule.Read(input);
    rule.InitializePostLoad();
    if (version != 0x805a5958u || bytes.tellg() != 8 || bytes.peek() != '!')
        throw std::runtime_error("second rule version");

    std::ostringstream buffer;
    buffer << "abc";
    buffer.seekp(1);
    Serialization::OStream output{buffer, definitions, {}};
    rule.Write(output);
    if (version != 0x805a5958u || buffer.tellp() != 1 || buffer.str() != "abc")
        throw std::runtime_error("rule write");
}

} // namespace Simulation::Test

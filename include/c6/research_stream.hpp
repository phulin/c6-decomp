#pragma once

#include "c6/research.hpp"

#include <iosfwd>

namespace c6::research::stream {

[[nodiscard]] TechId HashToIndex(const GameTechs&, std::uint32_t hash);
[[nodiscard]] std::uint32_t IndexToHash(const GameTechs&, TechId);
void WriteIndexToHash(std::ostream&, const GameTechs&, TechId);
std::ostream& WriteTechnology(std::ostream&, const GameTechs&, TechId);
std::istream& ReadTechnology(std::istream&, const GameTechs&, TechId&);
std::ostream& WriteNode(std::ostream&, const GameTechs&, const TechNode&);
std::istream& ReadNode(std::istream&, const GameTechs&, TechNode&);
std::ostream& WriteNodes(std::ostream&, const GameTechs&);
std::istream& ReadNodes(std::istream&, GameTechs&);
std::ostream& WriteTechs(std::ostream&, const GameTechs&);
std::istream& ReadTechs(std::istream&, GameTechs&);

} // namespace c6::research::stream

#pragma once

#include "GameCore/Player/Techs.hpp"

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

std::ostream& WriteTechQueue(std::ostream&, const GameTechs&, std::span<const TechId>);
std::istream& ReadTechQueue(std::istream&, const GameTechs&, std::vector<TechId>&);
bool WriteTechFlags(std::ostream&, const GameTechs&, const std::vector<bool>&);
bool ReadTechFlags(std::istream&, const GameTechs&, std::vector<bool>&);
bool WriteTechProgress(std::ostream&, const GameTechs&, const std::vector<std::int32_t>&);
bool ReadTechProgress(std::istream&, const GameTechs&, std::vector<std::int32_t>&);
std::istream& ReadTreeManagement(std::istream&, std::int32_t&);
std::ostream& WritePlayerTechs(std::ostream&, const GameTechs&, const PlayerTechs&);
std::istream& ReadPlayerTechs(std::istream&, const GameTechs&, PlayerTechs&);

} // namespace c6::research::stream

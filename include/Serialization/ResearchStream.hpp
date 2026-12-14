#pragma once

#include "GameCore/Player/Techs.hpp"

#include <iosfwd>

namespace Simulation::Research::Stream {

[[nodiscard]] TechId HashToIndex(const GameCore::Game::Techs&, std::uint32_t hash);
[[nodiscard]] std::uint32_t IndexToHash(const GameCore::Game::Techs&, TechId);
void WriteIndexToHash(std::ostream&, const GameCore::Game::Techs&, TechId);
std::ostream& WriteTechnology(std::ostream&, const GameCore::Game::Techs&, TechId);
std::istream& ReadTechnology(std::istream&, const GameCore::Game::Techs&, TechId&);
std::ostream& WriteNode(std::ostream&, const GameCore::Game::Techs&, const GameCore::Game::TechNode&);
std::istream& ReadNode(std::istream&, const GameCore::Game::Techs&, GameCore::Game::TechNode&);
std::ostream& WriteNodes(std::ostream&, const GameCore::Game::Techs&);
std::istream& ReadNodes(std::istream&, GameCore::Game::Techs&);
std::ostream& WriteTechs(std::ostream&, const GameCore::Game::Techs&);
std::istream& ReadTechs(std::istream&, GameCore::Game::Techs&);

std::ostream& WriteTechQueue(std::ostream&, const GameCore::Game::Techs&, std::span<const TechId>);
std::istream& ReadTechQueue(std::istream&, const GameCore::Game::Techs&, std::vector<TechId>&);
bool WriteTechFlags(std::ostream&, const GameCore::Game::Techs&, const std::vector<bool>&);
bool ReadTechFlags(std::istream&, const GameCore::Game::Techs&, std::vector<bool>&);
bool WriteTechProgress(std::ostream&, const GameCore::Game::Techs&, const std::vector<std::int32_t>&);
bool ReadTechProgress(std::istream&, const GameCore::Game::Techs&, std::vector<std::int32_t>&);
std::istream& ReadTreeManagement(std::istream&, std::int32_t&);
std::ostream& WritePlayerTechs(std::ostream&, const GameCore::Game::Techs&, const GameCore::Player::Techs&);
std::istream& ReadPlayerTechs(std::istream&, const GameCore::Game::Techs&, GameCore::Player::Techs&);

} // namespace Simulation::Research::Stream

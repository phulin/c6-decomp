#include "Serialization/Enum.inl"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/UnitCommandTypes.hpp"
#include "GameCore/UnitOperationDirective.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace Serialization {

template void EnumFromStream(IStream&, GameCore::PlayerTypes&);
template void EnumToStream(OStream&, const GameCore::PlayerTypes&);
template void EnumToStream(OStream&, const GameCore::Rules::EspionageResultTypes&);
template void EnumFromStream(IStream&, GameCore::Rules::EspionageResultTypes&);
template void EnumFromStream(IStream&, GameCore::Diplomacy::Deal::Item::Types&);
template void EnumToStream(OStream&, const GameCore::Diplomacy::Deal::Item::Types&);
template void EnumToStream(OStream&, const GameCore::City::Operations::Request::InsertMode&);
template void EnumFromStream(IStream&, GameCore::City::Operations::Request::InsertMode&);
template void EnumToStream(OStream&, const GameCore::Messages::CivicsCommand::CivicsCommandType&);
template void EnumFromStream(IStream&, GameCore::Messages::CivicsCommand::CivicsCommandType&);
template void EnumToStream(OStream&, const GameCore::Diplomacy::Deal::ProposalAction&);
template void EnumFromStream(IStream&, GameCore::Diplomacy::Deal::ProposalAction&);
template void EnumToStream(OStream&, const GameCore::Player::Operations::Types::TypeHash&);
template void EnumToStream(OStream&, const GameCore::Player::Operations::Request::InsertMode&);
template void EnumFromStream(IStream&, GameCore::Player::Operations::Types::TypeHash&);
template void EnumFromStream(IStream&, GameCore::Player::Operations::Request::InsertMode&);
template void EnumToStream(OStream&, const GameCore::Events::TurnRequest::RequestSubTypes&);
template void EnumFromStream(IStream&, GameCore::Events::TurnRequest::RequestSubTypes&);
template void EnumToStream(OStream&, const GameCore::UnitCommandTypes&);
template void EnumFromStream(IStream&, GameCore::UnitCommandTypes&);
template void EnumToStream(OStream&, const GameCore::UnitOperationTypes&);
template void EnumToStream(OStream&, const GameCore::UnitOperationDirective&);
template void EnumFromStream(IStream&, GameCore::UnitOperationTypes&);
template void EnumFromStream(IStream&, GameCore::UnitOperationDirective&);
template void EnumToStream(OStream&, const GameCore::Unit::Operations::InsertMode&);
template void EnumFromStream(IStream&, GameCore::Unit::Operations::InsertMode&);

} // namespace Serialization

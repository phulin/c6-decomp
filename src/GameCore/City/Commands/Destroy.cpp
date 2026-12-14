#include "GameCore/City/Commands/Destroy.hpp"
#include "c6/city_transfer/city_transfer.hpp"

namespace GameCore::City::Commands {
namespace {
using Disposition = c6::city_transfer::Destroy;

Disposition::Request Decision(const c6::CityCommand& command) {
    const auto* directive = std::get_if<std::int32_t>(&command.parameters);
    return {command.type, directive ? std::optional(*directive) : std::nullopt};
}
} // namespace

// Linux XP2 RVA 0x2819af0
void Destroy::Register(Manager& manager) {
    manager.Register(Create());
}

// Linux XP2 RVA 0x2819b20
std::unique_ptr<Destroy> Destroy::Create() {
    return std::make_unique<Destroy>();
}

// Linux XP2 RVA 0x2819b60
Destroy::Destroy() { hash = c6::CityCommand::destroy; }

// Linux XP2 RVA 0x281a550
Destroy::~Destroy() = default;

std::shared_ptr<BaseHandler::Payload> Destroy::NewParameters() const {
    return ClassParameters::MakeParameters();
}

bool Destroy::UpdatesBlocking(const c6::CityCommandManager&) const {
    return Disposition::UpdatesEndTurnBlockingState();
}

bool Destroy::CanStart(const c6::CityCommandManager& manager, const c6::CityCommand& request,
                       bool, c6::CityCommandResults*) const {
    const auto* ctx = manager.context;
    return ctx && Disposition::BaseCanStart(&ctx->world.state(ctx->city).activation, Decision(request));
}

bool Destroy::Start(const c6::CityCommandManager& manager, const c6::CityCommand& request) const {
    const auto* ctx = manager.context;
    if (!ctx) return false;
    Disposition{ctx->world, request.type}.BaseStart(ctx->city, Decision(request), ctx);
    return true;
}

namespace XP1 {

// Linux XP2 RVA 0x281ff30
std::unique_ptr<Destroy> Destroy::Create() {
    return std::make_unique<Destroy>();
}

// Linux XP2 RVA 0x281ffa0
Destroy::Destroy() = default;

// Linux XP2 RVA 0x2820640
Destroy::~Destroy() = default;

bool Destroy::CanStart(const c6::CityCommandManager& manager, const c6::CityCommand& request,
                       bool, c6::CityCommandResults*) const {
    const auto* ctx = manager.context;
    return ctx && Disposition{ctx->world, request.type}.CanStart(
        &ctx->world.state(ctx->city).activation, Decision(request));
}

bool Destroy::Start(const c6::CityCommandManager& manager, const c6::CityCommand& request) const {
    const auto* ctx = manager.context;
    if (!ctx) return false;
    Disposition{ctx->world, request.type}.Start(ctx->city, Decision(request), ctx);
    return true;
}

} // namespace XP1
} // namespace GameCore::City::Commands

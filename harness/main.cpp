#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "Data/TypedVariantMap.hpp"

int main() {
    auto* context = new GameCore::XP2::Context::Instance;
    context->Initialize();
    context->InitializeDatabase(nullptr);
    context->StartupGame();
    Data::TypedVariantMap configuration;
    context->InitializeNewGame(&configuration, nullptr);
    context->GetGame()->Update();
}

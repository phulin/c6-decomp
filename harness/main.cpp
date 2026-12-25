#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "Data/TypedVariantMap.hpp"

namespace Platform {
class JobManager {
public:
    static void Initialize(unsigned threads);
};
} // namespace Platform

int main() {
    // One thread keeps the order of jobs the same in every run.
    Platform::JobManager::Initialize(1);
    auto* context = new GameCore::XP2::Context::Instance;
    context->Initialize();
    context->InitializeDatabase(nullptr);
    context->StartupGame();
    Data::TypedVariantMap configuration;
    context->InitializeNewGame(&configuration, nullptr);
    context->GetGame()->Update();
}

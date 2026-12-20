#pragma once

namespace Data { class TypedVariantMap; }
namespace Localization { class String; }

namespace GameCore::Reporting {

void AddMessage(Data::TypedVariantMap& map, const Localization::String& message);

} // namespace GameCore::Reporting

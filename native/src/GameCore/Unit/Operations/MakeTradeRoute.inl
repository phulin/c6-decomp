namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da1040
inline Types::TypeHash MakeTradeRoute::GetOperationHash() {
    return Types::TypeHash::MAKE_TRADE_ROUTE;
}

// Linux XP2 RVA 0x2da1090
inline ResourceTypes MakeTradeRoute::ClassParameters::GetResource() const {
    return eResource;
}

} // namespace GameCore::Unit::Operations

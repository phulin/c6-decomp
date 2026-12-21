namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa6e0
inline Types::TypeHash Repair::GetOperationHash() {
    return Types::TypeHash::REPAIR;
}

// Linux XP2 RVA 0x2daa710
inline Repair::ClassParameters::ClassParameters() : eImprovementType(ImprovementTypes::NO_IMPROVEMENT) {}

} // namespace GameCore::Unit::Operations

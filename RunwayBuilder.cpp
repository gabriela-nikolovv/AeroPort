#include "RunwayBuilder.h"

RunwayBuilder& RunwayBuilder::setId(int runwayId) {
    id = runwayId;
    return *this;
}

RunwayBuilder& RunwayBuilder::setLength(double runwayLength) {
    length = runwayLength;
    return *this;
}

RunwayBuilder& RunwayBuilder::withIls() {
    ils = true;
    return *this;
}

RunwayBuilder& RunwayBuilder::withVipTerminal() {
    vipTerminal = true;
    return *this;
}

RunwayBuilder& RunwayBuilder::withHeavyDuty() {
    heavyDuty = true;
    return *this;
}

std::unique_ptr<Runway> RunwayBuilder::build() const {
    return std::make_unique<Runway>(id, length, ils, vipTerminal, heavyDuty);
}

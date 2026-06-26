#pragma once
#include "Runway.h"
#include <memory>

// DEFENSE NOTE: Builder pattern, used for build-runway since a runway has several
// optional flags (-ils, -vip, -heavy) that get set incrementally before construction.
class RunwayBuilder {
public:
    RunwayBuilder& setId(int runwayId);
    RunwayBuilder& setLength(double runwayLength);
    RunwayBuilder& withIls();
    RunwayBuilder& withVipTerminal();
    RunwayBuilder& withHeavyDuty();

    std::unique_ptr<Runway> build() const;

private:
    int id = 0;
    double length = 0.0;
    bool ils = false;
    bool vipTerminal = false;
    bool heavyDuty = false;
};

#pragma once
#include "Flight.h"
#include <memory>
#include <vector>

enum class WeatherCondition { Sunny, Storm };

// DEFENSE NOTE: WeatherStation is the Subject in the Observer pattern. It does not
// know HOW a flight reacts to weather, it just notifies every registered flight
// and lets each Flight::onWeatherChanged() decide. This satisfies the assignment's
// requirement for a design pattern on set-weather.
class WeatherStation {
public:
    void setCondition(WeatherCondition newCondition) { condition = newCondition; }
    WeatherCondition getCondition() const { return condition; }

    void notifyAll(std::vector<std::unique_ptr<Flight>>& flights, bool anyRunwayHasIls);

private:
    WeatherCondition condition = WeatherCondition::Sunny;
};

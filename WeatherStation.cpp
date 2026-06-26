#include "WeatherStation.h"

void WeatherStation::notifyAll(std::vector<std::unique_ptr<Flight>>& flights, bool anyRunwayHasIls) {
    bool stormWithNoIls = (condition == WeatherCondition::Storm) && !anyRunwayHasIls;
    for (auto& flight : flights) {
        flight->onWeatherChanged(stormWithNoIls);
    }
}

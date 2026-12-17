#include <chrono>
#include <iostream>
#include <string>
#include <thread>

struct Address {
    std::string country, city, street;
    double latitude, longitude;
};

enum class TrafficLightsState { Red, Yellow, Green };

class TrafficLight {
public:
    explicit TrafficLight(Address location) : address(location) {}

    static TrafficLightsState stateAt(long long seconds) {
        const auto phase = (seconds % 60 + 60) % 60;
        if (phase < 25) return TrafficLightsState::Red;
        if (phase < 30) return TrafficLightsState::Yellow;
        if (phase < 55) return TrafficLightsState::Green;
        return TrafficLightsState::Yellow;
    }

    TrafficLightsState GetCurrentState() const {
        const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        return stateAt(seconds);
    }

    void GetInfo() const {
        std::cout << "Страна: " << address.country << '\n'
                  << "Город: " << address.city << '\n'
                  << "Улица: " << address.street << '\n'
                  << "Широта: " << address.latitude << '\n'
                  << "Долгота: " << address.longitude << '\n'
                  << "Текущий цвет: ";
        switch (GetCurrentState()) {
            case TrafficLightsState::Red: std::cout << "КРАСНЫЙ"; break;
            case TrafficLightsState::Yellow: std::cout << "ЖЁЛТЫЙ"; break;
            case TrafficLightsState::Green: std::cout << "ЗЕЛЁНЫЙ"; break;
        }
        std::cout << "\n\n" << std::flush;
    }
private:
    Address address;
};

int selfTest() {
    using S = TrafficLightsState;
    const struct { long long second; S expected; } cases[] = {
        {0,S::Red},{24,S::Red},{25,S::Yellow},{29,S::Yellow},
        {30,S::Green},{54,S::Green},{55,S::Yellow},{59,S::Yellow},
        {60,S::Red},{-1,S::Yellow},{85,S::Yellow},{90,S::Green}
    };
    for (const auto& test : cases) {
        if (TrafficLight::stateAt(test.second) != test.expected) {
            std::cerr << "FAIL at " << test.second << '\n';
            return 1;
        }
    }
    std::cout << "12 tests passed\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") return selfTest();
    const TrafficLight light({"Россия", "Москва", "Тверская улица", 55.7642, 37.6055});
    if (argc > 1 && std::string(argv[1]) == "--once") {
        light.GetInfo();
        return 0;
    }
    for (;;) {
        light.GetInfo();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

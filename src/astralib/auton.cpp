#include "astralib/api.hpp"

astralib::Auton::Auton() {
  Name = "";
  auton_call = nullptr;
}
astralib::Auton::Auton(std::string name, std::function<void()> callback) {
  Name = name;
  auton_call = callback;
}